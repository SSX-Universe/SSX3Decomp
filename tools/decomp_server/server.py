#!/usr/bin/env python3
"""Decompilation task server: hands out functions to decompile, collects submissions for review.

Run from the repo root (WSL), standard library only:
    python3 tools/decomp_server/server.py init        build/refresh the task queue from src/
    python3 tools/decomp_server/server.py serve       start the HTTP server (default 127.0.0.1:8765)
    python3 tools/decomp_server/server.py stats       print queue counts
    python3 tools/decomp_server/server.py sync        same as init: mark tasks done whose function now has C++
    python3 tools/decomp_server/server.py reopen ID [note]   put a task (stuck, skipped, done...) back in the queue
    python3 tools/decomp_server/server.py note ID text       add a note to a task's history

Agents talk to it through scripts/agent_client.py; the reviewer uses scripts/review_queue.py.
State is kept in tools/decomp_server/state.db (git-ignored).

API (JSON):
    GET  /api/next?agent=NAME[&task=ID][&prefer=partials]   claim the next open task (fresh ones first; partials
         first for &prefer=partials or agents in DECOMP_PARTIAL_AGENTS), or task ID (open or stuck), or re-get your current one
    GET  /api/task/ID                         task details
    GET  /api/tasks?state=open&limit=N        tasks in queue order (read-only); add &agent=NAME, e.g. state=claimed;
                                              state=all, &symbol=, &symbol_like=, &unit=, &address=, &offset= to page
    POST /api/task/ID/submit                  {agent, branch, commit, matched, percent, notes,
                                               base_commit, bundle_b64, patch}   body at most 5 MB
    POST /api/task/ID/release                 {agent, notes, stuck}   give a task back
    GET  /api/submissions?state=pending       submissions waiting for review
    GET  /api/submission/ID                   one submission, with base_commit and patch
    GET  /api/submission/ID/bundle            the raw git bundle of the submitted commit
    POST /api/submission/ID/decision          {decision: accepted|rejected, notes}
    POST /api/splits                          {agent, unit, start, end, mode, evidence, task}   propose a file split
    GET  /api/splits?state=pending            split proposals (pending, accepted, rejected)
    POST /api/split/ID/decision               {decision: accepted|rejected, notes}
    GET  /api/stats                           counts
    GET  /api/guide                           AGENTS.md, workflow and style guide text
"""
import base64, json, os, re, sqlite3, sys, threading, time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import parse_qs, urlparse

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
DB = os.path.join(os.path.dirname(os.path.abspath(__file__)), "state.db")
LEASE_SECONDS = int(os.environ.get("DECOMP_LEASE_SECONDS", str(4 * 3600)))
MAX_INSTRUCTIONS = int(os.environ.get("DECOMP_MAX_INSTRUCTIONS", "200"))
LOCK = threading.Lock()

SCHEMA = """
CREATE TABLE IF NOT EXISTS tasks (
    id INTEGER PRIMARY KEY,
    unit TEXT NOT NULL,
    symbol TEXT NOT NULL UNIQUE,
    address TEXT,
    instructions INTEGER,
    named INTEGER,
    priority INTEGER,
    state TEXT NOT NULL DEFAULT 'open',   -- open, claimed, submitted, done, stuck, skipped
    agent TEXT,
    claimed_at REAL,
    attempts INTEGER NOT NULL DEFAULT 0,
    notes TEXT NOT NULL DEFAULT '[]'      -- JSON list of {time, who, text}
);
CREATE TABLE IF NOT EXISTS submissions (
    id INTEGER PRIMARY KEY,
    task_id INTEGER NOT NULL,
    agent TEXT,
    branch TEXT,
    commit_sha TEXT,
    matched INTEGER,
    percent REAL,
    notes TEXT,
    created REAL,
    state TEXT NOT NULL DEFAULT 'pending',  -- pending, accepted, rejected
    review_notes TEXT,
    reviewed REAL,
    symbol TEXT,                            -- the function's name at submission (agents may rename it)
    base_commit TEXT,                       -- parent of commit_sha in the agent's worktree
    bundle_b64 TEXT,                        -- base64 `git bundle` of base_commit..commit_sha
    patch TEXT                              -- `git format-patch` of the commit, fallback if the base is missing
);
CREATE TABLE IF NOT EXISTS splits (
    id INTEGER PRIMARY KEY,
    agent TEXT,
    unit TEXT NOT NULL,                     -- the real file, e.g. input/ps2pad (no .cpp)
    start TEXT NOT NULL,                    -- first vram address, 0x...
    end_addr TEXT NOT NULL,                 -- end vram address (exclusive)
    mode TEXT NOT NULL,                     -- new, append, prepend (scripts/merge_unknown.py), or other
    evidence TEXT NOT NULL,
    task_id INTEGER,                        -- the task the agent was on, if any
    created REAL,
    state TEXT NOT NULL DEFAULT 'pending',  -- pending, accepted, rejected
    review_notes TEXT,
    reviewed REAL
);
"""
SPLIT_MODES = ("new", "append", "prepend", "other")
HEX = re.compile(r"^0x[0-9A-Fa-f]{1,8}$")
UNIT = re.compile(r"^[A-Za-z0-9_]+(/[A-Za-z0-9_]+)*$")
MAX_BODY = int(os.environ.get("DECOMP_MAX_BODY", str(5 * 1024 * 1024)))
# Columns of a submission returned as JSON: everything except the (large) bundle.
SUB_COLS = ("s.id, s.task_id, s.agent, s.branch, s.commit_sha, s.matched, s.percent, s.notes, s.created, s.state, "
            "s.review_notes, s.reviewed, s.base_commit, (s.bundle_b64 IS NOT NULL) AS has_bundle")


def db():
    conn = sqlite3.connect(DB)
    conn.row_factory = sqlite3.Row
    conn.executescript(SCHEMA)
    cols = [r[1] for r in conn.execute("PRAGMA table_info(submissions)")]
    for col in ("symbol", "base_commit", "bundle_b64", "patch"):
        if col not in cols:
            conn.execute(f"ALTER TABLE submissions ADD COLUMN {col} TEXT")
    return conn


def add_note(conn, task_id, who, text):
    if not text:
        return
    row = conn.execute("SELECT notes FROM tasks WHERE id=?", (task_id,)).fetchone()
    notes = json.loads(row["notes"]) if row else []
    notes.append({"time": time.strftime("%Y-%m-%d %H:%M"), "who": who, "text": text})
    conn.execute("UPDATE tasks SET notes=? WHERE id=?", (json.dumps(notes), task_id))


# ---------------------------------------------------------------- task queue

def problematic_symbols():
    path = os.path.join(ROOT, "docs", "problematic_functions.md")
    if not os.path.exists(path):
        return set()
    return set(re.findall(r"\|\s*[\w/]+\s*\|\s*`([^`]+)`", open(path, encoding="utf-8").read()))


def asm_code_addresses(path):
    """Addresses of a stub's instructions: only the lines after its glabel. A function whose asm file starts with
    a jump table (.rodata) would otherwise take the table's address and count its entries as instructions."""
    insn = re.compile(r"\s*/\* [0-9A-F]+ ([0-9A-F]+) [0-9A-F]{8} \*/")
    out, in_code = [], False
    for line in open(path, encoding="utf-8", errors="replace"):
        if line.startswith("glabel "):
            in_code = True
        elif line.startswith(".section") and in_code and ".text" not in line:
            in_code = False
        elif in_code:
            mm = insn.match(line)
            if mm:
                out.append(mm.group(1))
    return out


def scan_candidates():
    """Every INCLUDE_ASM stub in src/ with no C++ yet, with its size and address. Stubs in src/inline/ count too:
    their bodies go in the header (src/inline/README.md), and matched_symbols() filters the ones that match."""
    out = []
    insn = re.compile(r"\s*/\* [0-9A-F]+ ([0-9A-F]+) [0-9A-F]{8} \*/")
    for dirpath, _, files in os.walk(os.path.join(ROOT, "src")):
        for fn in files:
            if not fn.endswith((".cpp", ".c")):
                continue
            path = os.path.join(dirpath, fn)
            unit = os.path.splitext(os.path.relpath(path, os.path.join(ROOT, "src")))[0].replace(os.sep, "/")
            text = open(path, encoding="utf-8", errors="replace").read()
            for m in re.finditer(r'INCLUDE_ASM(?:_FILE)?\("([^"]+)",\s*(?:([\w$]+),\s*)?([^)\s]+)\);[ \t]*\n?(#ifdef SKIP_ASM)?', text):
                folder, file, name, done = m.groups()
                if done:
                    continue
                # INCLUDE_ASM_FILE names its asm file separately (a symbol too long for a file name)
                s = os.path.join(ROOT, "asm", "nonmatchings", folder, (file or name) + ".s")
                if not os.path.exists(s):
                    continue
                addrs = asm_code_addresses(s)
                out.append((unit, name, addrs[0] if addrs else None, len(addrs)))
    return out


def matched_symbols():
    """Functions scripts/matching_report.py found Matching (including header-inline bodies with a bare stub)."""
    path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "matched_symbols.txt")
    if not os.path.exists(path):
        return set()
    return {line.split()[1] for line in open(path, encoding="utf-8") if len(line.split()) == 2}


def init_queue():
    skip = problematic_symbols()
    matched = matched_symbols()
    conn = db()
    added = updated = 0
    present = set()
    for unit, name, address, count in scan_candidates():
        if name in matched:
            continue        # matches already (a header-inline body behind a bare stub)
        present.add(name)
        named = 0 if name.startswith("func_") else 1
        # Named and small first; very large functions are queued but last.
        priority = (0 if named else 100000) + count + (200000 if count > MAX_INSTRUCTIONS else 0)
        row = conn.execute("SELECT id, state FROM tasks WHERE symbol=?", (name,)).fetchone()
        if row is None and address:
            # A renamed function (func_XXXXXXXX -> its real name) keeps its task, state and history.
            row = conn.execute("SELECT id, state FROM tasks WHERE address=? AND unit=?", (address, unit)).fetchone()
            if row is not None:
                add_note(conn, row["id"], "server", f"renamed to {name}")
                conn.execute("UPDATE tasks SET symbol=? WHERE id=?", (name, row["id"]))
        if row is None:
            state = "skipped" if name in skip else "open"
            conn.execute("INSERT INTO tasks (unit, symbol, address, instructions, named, priority, state) "
                         "VALUES (?,?,?,?,?,?,?)", (unit, name, address, count, named, priority, state))
            added += 1
        else:
            conn.execute("UPDATE tasks SET unit=?, address=?, instructions=?, named=?, priority=? WHERE id=?",
                         (unit, address, count, named, priority, row["id"]))
            if row["state"] == "done" and matched:      # (no matched list yet: can't tell header-inline matches)
                # still a bare stub and not matching (a rename moved the task onto it, or it was closed by
                # mistake): not started, so it goes back in the queue
                conn.execute("UPDATE tasks SET state='open', agent=NULL WHERE id=?", (row["id"],))
                add_note(conn, row["id"], "manager", "reopened: still a bare INCLUDE_ASM stub on main, not matching")
            updated += 1
    # Functions that now have C++ (merged, or done by hand) are finished, unless they are still partial
    # (scripts/matching_report.py writes partial_symbols.txt): those stay open, and done ones are reopened,
    # so an improved version can be claimed and submitted.
    partials, partial_addr, partial_size, partial_unit = set(), {}, {}, {}
    ppath = os.path.join(os.path.dirname(os.path.abspath(__file__)), "partial_symbols.txt")
    insn = re.compile(r"\s*/\* [0-9A-F]+ ([0-9A-F]+) [0-9A-F]{8} \*/")
    if os.path.exists(ppath):
        for line in open(ppath, encoding="utf-8"):
            parts = line.split()
            if len(parts) != 2:
                continue
            unit, sym = parts
            partials.add(sym)
            partial_unit[sym] = unit
            spath = os.path.join(ROOT, "asm", "nonmatchings", unit, sym + ".s")
            if os.path.exists(spath):
                addrs = asm_code_addresses(spath)
                if addrs:
                    partial_addr[addrs[0]] = (unit, sym)   # tasks renamed since keep their address
                    partial_size[sym] = len(addrs)
    reopened = noted = 0
    for row in conn.execute("SELECT id, unit, symbol, state, address, notes FROM tasks").fetchall():
        hit = partial_addr.get((row["address"] or "").upper())
        if row["symbol"] in partials or hit:
            if hit and row["symbol"] != hit[1]:
                other = conn.execute("SELECT id FROM tasks WHERE symbol=?", (hit[1],)).fetchone()
                if other and other["id"] != row["id"]:
                    continue        # a task with the current name exists: that one is reopened instead
                conn.execute("UPDATE tasks SET unit=?, symbol=? WHERE id=?", (hit[0], hit[1], row["id"]))
            cur_unit = partial_unit.get(row["symbol"])
            if cur_unit and cur_unit != row["unit"]:
                conn.execute("UPDATE tasks SET unit=? WHERE id=?", (cur_unit, row["id"]))   # placed since
            if row["state"] == "done":
                conn.execute("UPDATE tasks SET state='open' WHERE id=?", (row["id"],))
                add_note(conn, row["id"], "manager", "partial on main: open for an improved version "
                         "(see docs/problematic_functions.md)")
                reopened += 1
            elif "partial on main" not in (row["notes"] or ""):
                # a partial whose task never closed (merged under another lead task): mark it the same way, so
                # the queue doesn't offer it as a fresh function
                add_note(conn, row["id"], "manager", "partial on main: open for an improved version "
                         "(see docs/problematic_functions.md)")
                noted += 1
        elif row["state"] in ("open", "claimed", "stuck") and row["symbol"] not in present:
            conn.execute("UPDATE tasks SET state='done' WHERE id=?", (row["id"],))
    # A partial that never had a task (decompiled by hand, or placed after the queue was built) gets one.
    for addr, (unit, sym) in partial_addr.items():
        if conn.execute("SELECT 1 FROM tasks WHERE symbol=? OR address=?", (sym, addr)).fetchone():
            continue
        count = partial_size[sym]
        named = 0 if sym.startswith("func_") else 1
        priority = (0 if named else 100000) + count + (200000 if count > MAX_INSTRUCTIONS else 0)
        cur = conn.execute("INSERT INTO tasks (unit, symbol, address, instructions, named, priority, state) "
                           "VALUES (?,?,?,?,?,?,'open')", (unit, sym, addr, count, named, priority))
        add_note(conn, cur.lastrowid, "manager", "partial on main: open for an improved version "
                 "(see docs/problematic_functions.md)")
        reopened += 1
    if reopened:
        print(f"reopened {reopened} task(s) of partial functions")
    if noted:
        print(f"marked {noted} open task(s) as partials already on main")
    conn.commit()
    print(f"queue: {added} added, {updated} refreshed")
    stats(conn)


# Agents that work on partials: /api/next gives them partial tasks first (everyone else gets fresh ones first).
PARTIAL_AGENTS = set(filter(None, os.environ.get("DECOMP_PARTIAL_AGENTS", "").split(",")))
_partial_cache = [0.0, set()]


def load_partial_symbols():
    """Symbols that are partial on main (partial_symbols.txt, written by scripts/matching_report.py), cached."""
    path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "partial_symbols.txt")
    try:
        mtime = os.path.getmtime(path)
    except OSError:
        return set()
    if mtime != _partial_cache[0]:
        syms = set()
        for line in open(path, encoding="utf-8"):
            parts = line.split()
            if len(parts) == 2:
                syms.add(parts[1])
        _partial_cache[:] = [mtime, syms]
    return _partial_cache[1]


def expire_leases(conn):
    cutoff = time.time() - LEASE_SECONDS
    for row in conn.execute("SELECT id, agent FROM tasks WHERE state='claimed' AND claimed_at < ?", (cutoff,)).fetchall():
        add_note(conn, row["id"], "server", f"lease of {row['agent']} expired")
        conn.execute("UPDATE tasks SET state='open', agent=NULL, claimed_at=NULL WHERE id=?", (row["id"],))


def task_dict(row):
    d = dict(row)
    d["notes"] = json.loads(d["notes"])
    d["asm_path"] = f"asm/nonmatchings/{d['unit']}/{d['symbol']}.s"
    d["source_path"] = f"src/{d['unit']}.cpp"
    return d


def stats(conn=None):
    conn = conn or db()
    counts = {r["state"]: r["n"] for r in conn.execute("SELECT state, COUNT(*) n FROM tasks GROUP BY state")}
    subs = {r["state"]: r["n"] for r in conn.execute("SELECT state, COUNT(*) n FROM submissions GROUP BY state")}
    splits = {r["state"]: r["n"] for r in conn.execute("SELECT state, COUNT(*) n FROM splits GROUP BY state")}
    result = {"tasks": counts, "submissions": subs, "splits": splits}
    print(json.dumps(result, indent=1))
    return result


# ---------------------------------------------------------------- HTTP API

class Handler(BaseHTTPRequestHandler):
    def log_message(self, fmt, *args):
        sys.stderr.write("%s %s\n" % (time.strftime("%H:%M:%S"), fmt % args))

    def reply(self, code, obj):
        body = json.dumps(obj, indent=1).encode()
        self.send_response(code)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def body(self):
        n = int(self.headers.get("Content-Length") or 0)
        return json.loads(self.rfile.read(n) or b"{}")

    def do_GET(self):
        url = urlparse(self.path)
        q = {k: v[0] for k, v in parse_qs(url.query).items()}
        parts = url.path.strip("/").split("/")
        with LOCK:
            conn = db()
            try:
                if url.path == "/api/next":
                    return self.next_task(conn, q.get("agent", "anonymous"), q.get("task"), q.get("prefer"))
                if parts[:2] == ["api", "task"] and len(parts) == 3:
                    row = conn.execute("SELECT * FROM tasks WHERE id=?", (parts[2],)).fetchone()
                    return self.reply(200, task_dict(row)) if row else self.reply(404, {"error": "no such task"})
                if url.path == "/api/tasks":
                    return self.list_tasks(conn, q)
                if url.path == "/api/submissions":
                    rows = conn.execute(f"SELECT {SUB_COLS}, t.unit, COALESCE(s.symbol, t.symbol) AS symbol FROM submissions s "
                                        "JOIN tasks t ON t.id=s.task_id WHERE s.state=? ORDER BY s.id",
                                        (q.get("state", "pending"),)).fetchall()
                    return self.reply(200, [dict(r) for r in rows])
                if parts[:2] == ["api", "submission"] and len(parts) == 3:
                    row = conn.execute(f"SELECT {SUB_COLS}, s.patch, t.unit, COALESCE(s.symbol, t.symbol) AS symbol "
                                       "FROM submissions s JOIN tasks t ON t.id=s.task_id WHERE s.id=?", (parts[2],)).fetchone()
                    return self.reply(200, dict(row)) if row else self.reply(404, {"error": "no such submission"})
                if parts[:2] == ["api", "submission"] and len(parts) == 4 and parts[3] == "bundle":
                    row = conn.execute("SELECT bundle_b64 FROM submissions WHERE id=?", (parts[2],)).fetchone()
                    if row is None or not row["bundle_b64"]:
                        return self.reply(404, {"error": "no bundle for that submission"})
                    body = base64.b64decode(row["bundle_b64"])
                    self.send_response(200)
                    self.send_header("Content-Type", "application/octet-stream")
                    self.send_header("Content-Length", str(len(body)))
                    self.end_headers()
                    self.wfile.write(body)
                    return
                if url.path == "/api/splits":
                    rows = conn.execute("SELECT * FROM splits WHERE state=? ORDER BY id",
                                        (q.get("state", "pending"),)).fetchall()
                    return self.reply(200, [dict(r) for r in rows])
                if url.path == "/api/stats":
                    return self.reply(200, stats(conn))
                if url.path == "/api/guide":
                    text = {}
                    for name in ("AGENTS.md", "docs/decomp_workflow.md", "docs/style_guide.md", "docs/agent_task_prompt.md"):
                        path = os.path.join(ROOT, name)
                        if os.path.exists(path):
                            text[name] = open(path, encoding="utf-8").read()
                    return self.reply(200, text)
                return self.reply(404, {"error": "unknown endpoint"})
            finally:
                conn.commit()
                conn.close()

    def do_POST(self):
        parts = urlparse(self.path).path.strip("/").split("/")
        if int(self.headers.get("Content-Length") or 0) > MAX_BODY:
            self.close_connection = True
            return self.reply(413, {"error": f"request body over {MAX_BODY} bytes"})
        data = self.body()
        with LOCK:
            conn = db()
            try:
                if parts[:2] == ["api", "task"] and len(parts) == 4 and parts[3] == "submit":
                    return self.submit(conn, int(parts[2]), data)
                if parts[:2] == ["api", "task"] and len(parts) == 4 and parts[3] == "release":
                    return self.release(conn, int(parts[2]), data)
                if parts[:2] == ["api", "submission"] and len(parts) == 4 and parts[3] == "decision":
                    return self.decide(conn, int(parts[2]), data)
                if parts == ["api", "splits"]:
                    return self.propose_split(conn, data)
                if parts[:2] == ["api", "split"] and len(parts) == 4 and parts[3] == "decision":
                    return self.decide_split(conn, int(parts[2]), data)
                return self.reply(404, {"error": "unknown endpoint"})
            finally:
                conn.commit()
                conn.close()

    def next_task(self, conn, agent, want=None, prefer=None):
        expire_leases(conn)
        row = conn.execute("SELECT * FROM tasks WHERE state='claimed' AND agent=?", (agent,)).fetchone()
        if row is None:
            if want:
                # A specific task, e.g. the manager pointing an agent at a near miss. Open or stuck only.
                row = conn.execute("SELECT * FROM tasks WHERE id=? AND state IN ('open','stuck')", (want,)).fetchone()
                if row is None:
                    # The agent's own pending submission holds the task: let it take the task back to rework
                    # it. The pending submission is withdrawn, since the new one will replace it.
                    row = conn.execute("SELECT * FROM tasks WHERE id=? AND state='submitted' AND agent=?",
                                       (want, agent)).fetchone()
                    if row is not None:
                        for old in conn.execute("SELECT id FROM submissions WHERE task_id=? AND agent=? AND "
                                                "state='pending'", (want, agent)).fetchall():
                            conn.execute("UPDATE submissions SET state='rejected', review_notes=?, reviewed=? "
                                         "WHERE id=?", ("withdrawn: the agent took the task back to rework it",
                                                         time.time(), old["id"]))
                        add_note(conn, want, agent, "took the task back from its pending submission to rework it")
                if row is None:
                    return self.reply(409, {"error": f"task {want} is not open or stuck"})
            else:
                # Fresh (never-started) tasks first, then partials; partials workers (PARTIAL_AGENTS, or
                # &prefer=partials) get partials first. A partial is a symbol in partial_symbols.txt.
                partial_first = agent in PARTIAL_AGENTS or prefer == "partials"
                psyms = load_partial_symbols()
                # A task with a pending submission is being reviewed: don't hand it out again, even if a
                # superseded submission's rejection set it back to open.
                rows = conn.execute("SELECT * FROM tasks WHERE state='open' AND id NOT IN "
                                    "(SELECT task_id FROM submissions WHERE state='pending') "
                                    "ORDER BY priority, id").fetchall()
                row = next((r for r in rows if (r["symbol"] in psyms) == partial_first), rows[0] if rows else None)
                if row is None:
                    return self.reply(200, {"task": None, "message": "queue is empty"})
            conn.execute("UPDATE tasks SET state='claimed', agent=?, claimed_at=?, attempts=attempts+1 WHERE id=?",
                         (agent, time.time(), row["id"]))
            row = conn.execute("SELECT * FROM tasks WHERE id=?", (row["id"],)).fetchone()
        return self.reply(200, {"task": task_dict(row), "lease_seconds": LEASE_SECONDS})

    def list_tasks(self, conn, q):
        """Read-only task listing in queue order. Filters: state (default open; "all" for every state), agent,
        symbol (exact) or symbol_like (substring), unit, address; limit (max 5000) and offset to page."""
        state = q.get("state", "open")
        try:
            limit = max(1, min(int(q.get("limit", "100")), 5000))
            offset = max(0, int(q.get("offset", "0")))
        except ValueError:
            return self.reply(400, {"error": "limit and offset must be numbers"})
        sql, args = "SELECT * FROM tasks WHERE 1=1", []
        if state != "all":
            sql += " AND state=?"
            args.append(state)
        for key, col in (("agent", "agent"), ("symbol", "symbol"), ("unit", "unit"), ("address", "address")):
            if q.get(key):
                sql += f" AND {col}=?"
                args.append(q[key])
        if q.get("symbol_like"):
            sql += " AND symbol LIKE ?"
            args.append(f"%{q['symbol_like']}%")
        sql += " ORDER BY priority, id LIMIT ? OFFSET ?"
        args += [limit, offset]
        return self.reply(200, [task_dict(r) for r in conn.execute(sql, args).fetchall()])

    def owned(self, conn, task_id, agent):
        row = conn.execute("SELECT * FROM tasks WHERE id=?", (task_id,)).fetchone()
        if row is None:
            self.reply(404, {"error": "no such task"})
            return None
        if row["state"] != "claimed" or row["agent"] != agent:
            self.reply(409, {"error": f"task is {row['state']} by {row['agent']}, not claimed by {agent}"})
            return None
        return row

    def submit(self, conn, task_id, data):
        agent = data.get("agent", "anonymous")
        row = conn.execute("SELECT * FROM tasks WHERE id=?", (task_id,)).fetchone()
        if row is not None and row["state"] == "submitted" and row["agent"] == agent:
            # A resubmission by the same agent (e.g. rebased onto main): it supersedes its pending submission.
            for old in conn.execute("SELECT id FROM submissions WHERE task_id=? AND agent=? AND state='pending'",
                                    (task_id, agent)).fetchall():
                conn.execute("UPDATE submissions SET state='rejected', review_notes=?, reviewed=? WHERE id=?",
                             ("superseded by a resubmission", time.time(), old["id"]))
                add_note(conn, task_id, agent, f"#{old['id']} superseded by a resubmission")
        elif self.owned(conn, task_id, agent) is None:
            return
        for key in ("branch", "commit"):
            if not data.get(key):
                return self.reply(400, {"error": f"missing {key}"})
        if data.get("bundle_b64"):
            try:
                base64.b64decode(data["bundle_b64"], validate=True)
            except (ValueError, TypeError):
                return self.reply(400, {"error": "bundle_b64 is not valid base64"})
        cur = conn.execute("INSERT INTO submissions (task_id, agent, branch, commit_sha, matched, percent, notes, "
                           "created, symbol, base_commit, bundle_b64, patch) VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                           (task_id, agent, data["branch"], data["commit"], int(bool(data.get("matched"))),
                            data.get("percent"), data.get("notes", ""), time.time(), data.get("symbol"),
                            data.get("base_commit"), data.get("bundle_b64"), data.get("patch")))
        conn.execute("UPDATE tasks SET state='submitted' WHERE id=?", (task_id,))
        add_note(conn, task_id, agent, f"submitted #{cur.lastrowid}: {data.get('notes', '')}".strip())
        return self.reply(200, {"submission": cur.lastrowid})

    def release(self, conn, task_id, data):
        agent = data.get("agent", "anonymous")
        row = conn.execute("SELECT state FROM tasks WHERE id=?", (task_id,)).fetchone()
        if row is not None and row["state"] in ("done", "skipped"):
            # Finished while the agent still held it (e.g. a sync closed it): nothing to hand back, but say OK so
            # the client drops its local copy instead of staying stuck on it.
            return self.reply(200, {"state": row["state"], "note": "task already finished; nothing to release"})
        if self.owned(conn, task_id, agent) is None:
            return
        state = "stuck" if data.get("stuck") else "open"
        add_note(conn, task_id, agent, ("stuck: " if data.get("stuck") else "released: ") + data.get("notes", ""))
        conn.execute("UPDATE tasks SET state=?, agent=NULL, claimed_at=NULL WHERE id=?", (state, task_id))
        return self.reply(200, {"state": state})

    def decide(self, conn, sub_id, data):
        decision = data.get("decision")
        if decision not in ("accepted", "rejected"):
            return self.reply(400, {"error": "decision must be accepted or rejected"})
        row = conn.execute("SELECT * FROM submissions WHERE id=?", (sub_id,)).fetchone()
        if row is None:
            return self.reply(404, {"error": "no such submission"})
        conn.execute("UPDATE submissions SET state=?, review_notes=?, reviewed=? WHERE id=?",
                     (decision, data.get("notes", ""), time.time(), sub_id))
        # Accepted: the task is done. Rejected: back to the queue with the reviewer's notes attached.
        new_state = "done" if decision == "accepted" else "open"
        conn.execute("UPDATE tasks SET state=?, agent=NULL, claimed_at=NULL WHERE id=?", (new_state, row["task_id"]))
        add_note(conn, row["task_id"], "reviewer", f"{decision} #{sub_id}: {data.get('notes', '')}".strip())
        return self.reply(200, {"task_state": new_state})

    def propose_split(self, conn, data):
        """A file split an agent found evidence for. The reviewer applies it (merge_unknown.py) and verifies."""
        agent = data.get("agent", "anonymous")
        unit, mode, evidence = data.get("unit", ""), data.get("mode", ""), (data.get("evidence") or "").strip()
        start, end = data.get("start", ""), data.get("end", "")
        if not UNIT.match(unit) or unit.startswith("_Unknown"):
            return self.reply(400, {"error": "unit must be a real source path without .cpp, e.g. input/ps2pad"})
        if not HEX.match(start) or not HEX.match(end) or int(start, 16) >= int(end, 16):
            return self.reply(400, {"error": "start and end must be 0x addresses with start < end"})
        if mode not in SPLIT_MODES:
            return self.reply(400, {"error": f"mode must be one of {', '.join(SPLIT_MODES)}"})
        if len(evidence) < 40:
            return self.reply(400, {"error": "give the evidence (PSP object, July 17 assert path or section name, "
                                             "shared class, static-constructor stubs, callers): at least 40 characters"})
        dup = conn.execute("SELECT id FROM splits WHERE state='pending' AND unit=? AND start=? AND end_addr=?",
                           (unit, start.lower(), end.lower())).fetchone()
        if dup:
            return self.reply(409, {"error": f"already proposed as split #{dup['id']}"})
        cur = conn.execute("INSERT INTO splits (agent, unit, start, end_addr, mode, evidence, task_id, created) "
                           "VALUES (?,?,?,?,?,?,?,?)", (agent, unit, start.lower(), end.lower(), mode, evidence,
                                                        data.get("task"), time.time()))
        if data.get("task"):
            add_note(conn, data["task"], agent, f"proposed split #{cur.lastrowid}: {unit} {start}-{end} ({mode})")
        return self.reply(200, {"split": cur.lastrowid})

    def decide_split(self, conn, split_id, data):
        decision = data.get("decision")
        if decision not in ("accepted", "rejected"):
            return self.reply(400, {"error": "decision must be accepted or rejected"})
        if conn.execute("SELECT id FROM splits WHERE id=?", (split_id,)).fetchone() is None:
            return self.reply(404, {"error": "no such split"})
        conn.execute("UPDATE splits SET state=?, review_notes=?, reviewed=? WHERE id=?",
                     (decision, data.get("notes", ""), time.time(), split_id))
        return self.reply(200, {"split": split_id, "state": decision})


def serve():
    host = os.environ.get("DECOMP_HOST", "127.0.0.1")
    port = int(os.environ.get("DECOMP_PORT", "8765"))
    db().close()
    print(f"decomp task server on http://{host}:{port} (db {DB})")
    ThreadingHTTPServer((host, port), Handler).serve_forever()


def reopen(task_id, note=""):
    conn = db()
    conn.execute("UPDATE tasks SET state='open', agent=NULL, claimed_at=NULL WHERE id=?", (task_id,))
    add_note(conn, task_id, "manager", "reopened" + (f": {note}" if note else ""))
    conn.commit()
    print(f"task {task_id} reopened")


def note(task_id, text):
    conn = db()
    add_note(conn, task_id, "manager", text)
    conn.commit()


if __name__ == "__main__":
    cmd = sys.argv[1] if len(sys.argv) > 1 else "serve"
    if cmd == "reopen" and len(sys.argv) > 2:
        reopen(int(sys.argv[2]), " ".join(sys.argv[3:]))
    elif cmd == "note" and len(sys.argv) > 3:
        note(int(sys.argv[2]), " ".join(sys.argv[3:]))
    else:
        {"init": init_queue, "sync": init_queue, "serve": serve, "stats": stats}.get(cmd, lambda: sys.exit(__doc__))()
