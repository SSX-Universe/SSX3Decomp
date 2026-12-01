#!/usr/bin/env python3
"""Client for the decompilation task server, for local AI agents (or people).

Each agent works in its own git worktree, never in the main checkout:

    python3 scripts/agent_client.py setup ../ssx3-agent-1          (once, from the main checkout)
    cd ../ssx3-agent-1 && . venv/bin/activate
    python3 scripts/agent_client.py next [--task ID]                claim a function (or task ID); prints the brief
    ... edit src/, header, config/symbol_addrs.txt ...
    python3 scripts/agent_client.py check                           does it match yet?
    python3 scripts/agent_client.py submit --notes "what I did / what's left"
    python3 scripts/agent_client.py giveup --notes "why"            stuck: hand it back with notes
    python3 scripts/agent_client.py release --notes "why"           not stuck, just not doing it
    python3 scripts/agent_client.py status
    python3 scripts/agent_client.py propose-split --unit input/ps2pad --start 0x326D60 --end 0x326DF0 \
            --mode prepend --evidence "why"                         propose a file split for the reviewer

Environment: DECOMP_SERVER (default http://127.0.0.1:8765), DECOMP_AGENT (default: the worktree name).
Read docs/agent_task_prompt.md first.
"""
import base64, json, os, re, subprocess, sys, urllib.request

# submit sends the commit (bundle + patch) to the server, so a reviewer on another machine can fetch it.
# Agent harnesses check for this name before claiming tasks.
SUBMIT_SENDS_PATCH = True

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SERVER = os.environ.get("DECOMP_SERVER", "http://127.0.0.1:8765")
TASK_FILE = os.path.join(ROOT, ".agent_task.json")
# Untracked inputs a worktree needs from the main checkout.
SHARED = ["disc", "disc_psp", "disc_july17", "disc_koreademo", "disc_september112003", "disc_SSX3PS2Demo",
          "tools/cc/eegcc-2.95.3-V1.36", "tools/objdiff", "venv"]


def agent_name():
    return os.environ.get("DECOMP_AGENT") or os.path.basename(ROOT)


def api(method, path, data=None):
    req = urllib.request.Request(SERVER + path, method=method,
                                 data=json.dumps(data).encode() if data is not None else None,
                                 headers={"Content-Type": "application/json"})
    try:
        with urllib.request.urlopen(req, timeout=120) as r:
            return json.loads(r.read())
    except urllib.error.HTTPError as e:
        sys.exit(f"server: {e.code} {e.read().decode(errors='replace')}")
    except urllib.error.URLError as e:
        sys.exit(f"cannot reach {SERVER}: {e.reason} (is tools/decomp_server/server.py serve running?)")


def git(*args, check=True, cwd=ROOT):
    r = subprocess.run(["git", *args], cwd=cwd, capture_output=True, text=True)
    if check and r.returncode != 0:
        sys.exit(f"git {' '.join(args)} failed:\n{r.stderr}")
    return r.stdout.strip()


def load_task():
    if not os.path.exists(TASK_FILE):
        sys.exit("no current task; run `agent_client.py next`")
    return json.load(open(TASK_FILE))


def task_objects(task):
    """The objdiff objects check_func.py compares for this task's unit (named by the unit's basename)."""
    base = os.path.basename(task["unit"])
    return f"obj/target/{base}.o obj/current/{base}.o"


def run_build(task):
    """Incremental: configure.py -a reruns splat (renames and splits on main need it) but keeps what is built,
    and only the task's two objects are built. A clean `configure.py -c -o && ninja` is about 5,500 targets
    since the _Unknown carve, too slow to run on every claim."""
    ninja_file = os.path.join(ROOT, "build.ninja")
    inputs = [os.path.join(ROOT, "config", n) for n in ("ssx3_us.yaml", "symbol_addrs.txt")]
    stale = not os.path.exists(ninja_file) or any(os.path.getmtime(f) > os.path.getmtime(ninja_file) for f in inputs)
    conf = "python3 configure.py -a > /tmp/agent_configure.log 2>&1 && " if stale else ""
    print(("reconfiguring (configure.py -a) and " if stale else "") + "building the task's objects ...")
    r = subprocess.run(f"{conf}ninja {task_objects(task)} > /tmp/agent_ninja.log 2>&1", shell=True, cwd=ROOT)
    if r.returncode != 0:
        sys.exit("build failed; see /tmp/agent_configure.log and /tmp/agent_ninja.log")


def current_symbol(task):
    """The task's function name now: agents often give it its real name with rename_symbol.py."""
    addr = int(task["address"], 16)
    for line in open(os.path.join(ROOT, "config", "symbol_addrs.txt"), encoding="utf-8", errors="replace"):
        m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", line)
        if m and int(m.group(2), 16) == addr:
            return m.group(1)
    return task["symbol"]


def check(task, quiet=False):
    args = [sys.executable, "scripts/check_func.py", task["unit"], current_symbol(task)] + (["--quiet"] if quiet else [])
    r = subprocess.run(args, cwd=ROOT, capture_output=True, text=True)
    out = (r.stdout + r.stderr).strip()
    first = out.splitlines()[0] if out else ""
    matched = r.returncode == 0 and "MATCH" in first
    m = re.search(r"(\d+(?:\.\d+)?)%", first)
    percent = 100.0 if matched else (float(m.group(1)) if m else 0.0)
    return matched, percent, out


def resolve_symbols_conflict(ident):
    """During submit's rebase: when config/symbol_addrs.txt is the only conflicted file, merge it the way
    review_queue.py accept-batch does (union, sorted, main's name wins unless it's a placeholder) and
    continue the rebase. True if the rebase then completed."""
    conflicted = git("diff", "--name-only", "--diff-filter=U", check=False).split()
    if conflicted != ["config/symbol_addrs.txt"]:
        return False
    import review_queue
    try:
        # in a rebase, stage 2 is the upstream (main) side and stage 3 the commit being replayed
        text, renames = review_queue.resolve_symbols(git("show", ":2:config/symbol_addrs.txt"),
                                                     git("show", ":3:config/symbol_addrs.txt"),
                                                     git("show", ":1:config/symbol_addrs.txt", check=False))
    except ValueError as e:
        print(f"symbol_addrs.txt conflict not resolvable: {e}")
        return False
    open(os.path.join(ROOT, "config", "symbol_addrs.txt"), "w", encoding="utf-8").write(text)
    if renames:
        review_queue.rename_include_asm(renames)
        print("rebase: names in symbol_addrs.txt: " + ", ".join(f"{a} -> {b}" for a, b in renames.items()))
    git("add", "-A", "config", "src")
    r = subprocess.run(["git", *ident, "-c", "core.editor=true", "rebase", "--continue"], cwd=ROOT,
                       capture_output=True, text=True, env={**os.environ, "GIT_EDITOR": "true"})
    return r.returncode == 0


# ------------------------------------------------------------------ commands

def cmd_setup(args):
    if not args:
        sys.exit("usage: agent_client.py setup <path for the new worktree>")
    path = os.path.abspath(args[0])
    name = os.path.basename(path)
    git("worktree", "add", "-B", f"agent/{name}/idle", path, "main")
    for rel in SHARED:
        src = os.path.join(ROOT, rel)
        if os.path.exists(src):
            dst = os.path.join(path, rel)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            if not os.path.exists(dst):
                os.symlink(src, dst)
    print(f"worktree ready at {path}. Building it once (takes a few minutes) ...")
    r = subprocess.run(f". venv/bin/activate && python3 configure.py -c -o > /dev/null 2>&1 && ninja > /dev/null 2>&1",
                       shell=True, cwd=path, executable="/bin/bash")
    print("build ok" if r.returncode == 0 else "build FAILED: run `python3 configure.py -c -o && ninja` there to see why")
    print(f"next: cd {path} && . venv/bin/activate && DECOMP_AGENT={name} python3 scripts/agent_client.py next")


GENERATED = ("MATCHING.md", "docs/progress.svg")


def restore_generated():
    """configure.py, ninja and check regenerate MATCHING.md and docs/progress.svg in the worktree. They are the
    reviewer's job: put them back to HEAD so they never block next, a rebase or a commit."""
    git("checkout", "-q", "HEAD", "--", *GENERATED, check=False)


def cmd_next(args):
    if os.path.exists(TASK_FILE):
        t = json.load(open(TASK_FILE))
        sys.exit(f"you already have task {t['id']} ({t['symbol']}); submit, giveup or release it first")
    restore_generated()
    if git("status", "--porcelain"):
        sys.exit("worktree has uncommitted changes; clean it up first")
    want = f"&task={int(args[args.index('--task') + 1])}" if "--task" in args else ""
    reply = api("GET", f"/api/next?agent={agent_name()}{want}")
    task = reply.get("task")
    if not task:
        sys.exit(reply.get("message", "no task"))
    short = re.sub(r"[^A-Za-z0-9_]", "_", task["symbol"])[:40]
    branch = f"agent/{agent_name()}/{task['id']}-{short}"
    git("fetch", ".", "main:main", check=False)
    if git("rev-parse", "--verify", "-q", branch, check=False) and git("rev-list", "--count", f"main..{branch}", check=False) not in ("", "0"):
        print(f"note: {branch} already exists with commits not on main (an earlier attempt or submission); "
              f"it is being reset to main. Its old tip was {git('rev-parse', '--short', branch)}.")
    git("checkout", "-B", branch, "main")
    task["branch"] = branch
    json.dump(task, open(TASK_FILE, "w"), indent=1)
    # The server renames tasks as soon as a rename lands on GitHub, but this main can lag behind it. The
    # function is still here under its old name (same address): say so, so the task isn't given up.
    here = current_symbol(task)
    if here != task["symbol"]:
        print(f"note: the server calls this function {task['symbol']}, but this main still has it as {here} "
              f"(same address {task['address']}): main is behind GitHub. Work on {here} as it is (its "
              f"INCLUDE_ASM stub is under that name), or ask for main to be pulled first. Do not give it up.")
    unit_src = os.path.join(ROOT, "src", task["unit"] + ".cpp")
    if os.path.exists(unit_src) and f", {here});" not in open(unit_src, encoding="utf-8", errors="replace").read():
        print(f"note: {task['unit']}.cpp in this checkout has no INCLUDE_ASM for {here}: the split that moved it "
              f"there is newer than this main. Pull main, run `python3 configure.py -a` and rebuild, then work on "
              f"it. Do not give it up.")
    if "--no-build" not in args:
        run_build(task)
    print_brief(task)


def print_brief(task):
    print(f"""
=== Task {task['id']}: {task['symbol']} ===
unit:          {task['unit']}       (source {task['source_path']})
address:       0x{task['address']}   instructions: {task['instructions']}
branch:        {task['branch']}
asm:           {task['asm_path']}
""")
    if task["notes"]:
        print("Notes from earlier attempts and reviews:")
        for n in task["notes"]:
            print(f"  [{n['time']} {n['who']}] {n['text']}")
        print()
    asm = os.path.join(ROOT, task["asm_path"])
    if os.path.exists(asm):
        print(open(asm, encoding="utf-8", errors="replace").read())
    print("""Steps (details in docs/agent_task_prompt.md and docs/decomp_workflow.md):
  1. Find the real name/class: python3 scripts/psp_disasm.py --grep "<Class>::" ; python3 scripts/psp_class.py --methods <Class>
  2. Write the C++ under #ifdef SKIP_ASM below the INCLUDE_ASM line (keep the INCLUDE_ASM line).
  3. python3 scripts/agent_client.py check     (repeat until MATCH, or 10 tries without progress)
  4. python3 scripts/agent_client.py submit --notes "..."    or    giveup --notes "..."
""")


def cmd_check(args):
    task = load_task()
    matched, percent, out = check(task)
    print(out)


def notes_arg(args):
    if "--notes" in args:
        return args[args.index("--notes") + 1]
    return ""


def cmd_submit(args):
    task = load_task()
    notes = notes_arg(args)
    matched, percent, out = check(task, quiet=True)
    print(out.splitlines()[0] if out else "check produced no output")
    if not matched and "--partial" not in args:
        sys.exit("not a MATCH. Keep working, or submit it anyway with --partial and explain in --notes "
                 "(only if it behaves exactly like the original), or giveup --notes.")
    # One commit on the branch's merge base with main: commits left on the branch by an earlier submit attempt
    # (possibly carrying the generated reports) are folded in, so the rebase replays a single clean commit.
    base = git("merge-base", "main", "HEAD", check=False) or "HEAD"
    if base != "HEAD" and git("rev-list", "--count", f"{base}..HEAD", check=False) not in ("", "0"):
        git("reset", "-q", "--soft", base)
    git("add", "-A")
    # MATCHING.md and docs/progress.svg are regenerated by every check and by the reviewer on merge: committing
    # them only makes the rebase onto main conflict, so they stay out of submissions (as they are at the base).
    generated_files = ("MATCHING.md", "docs/progress.svg")
    for generated in generated_files:
        git("reset", "-q", base, "--", generated, check=False)
        git("checkout", "-q", base, "--", generated, check=False)
    if not git("diff", "--cached", "--name-only"):
        sys.exit("nothing to submit: no changes")
    symbol = current_symbol(task)
    msg = f"Decompile {symbol} ({task['unit']})\n\nTask {task['id']}. " + \
          ("Matches." if matched else f"Partial: {percent:.2f}%.") + (f"\n\nAgent notes: {notes}" if notes else "")
    ident = ["-c", f"user.name={agent_name()}", "-c", f"user.email={agent_name()}@decomp.local"]
    # --no-verify: the pre-commit hook regenerates and stages the reports on any branch not named agent/*, which
    # put them back after the reset above. Its other job, keeping symbol_addrs.txt sorted, is done here instead.
    if "config/symbol_addrs.txt" in git("diff", "--cached", "--name-only").splitlines():
        subprocess.run([sys.executable, "scripts/sort_symbols.py"], cwd=ROOT, capture_output=True)
        git("add", "config/symbol_addrs.txt")
    git(*ident, "commit", "-q", "--no-verify", "-m", msg)
    # Rebase onto the local main (synced from GitHub) so the reviewer can merge it cleanly. On a conflict the
    # commit is undone and the changes are left in the worktree to resolve; then rebuild, check and submit again.
    if git("rev-parse", "--verify", "-q", "main", check=False):
        restore_generated()
        before = git("rev-parse", "HEAD~1")
        r = subprocess.run(["git", *ident, "rebase", "-q", "main"], cwd=ROOT, capture_output=True, text=True)
        if r.returncode != 0 and resolve_symbols_conflict(ident):
            r = subprocess.CompletedProcess(r.args, 0, "", "")
            print("rebase: resolved a config/symbol_addrs.txt conflict (both sides' entries kept, re-sorted)")
        if r.returncode != 0:
            subprocess.run(["git", "rebase", "--abort"], cwd=ROOT, capture_output=True)
            # Leave the work as one commit on this worktree's own branch: rebasing that is per-worktree, unlike
            # git stash, whose refs/stash every worktree of the repo shares (one worker could pop another's).
            who = f"-c user.name={agent_name()} -c user.email={agent_name()}@decomp.local"
            sys.exit("rebase onto main conflicts (nothing was submitted). Your work is committed on your branch:\n"
                     f"  git {who} rebase main            then fix the conflicted files (keep both sides' header additions),\n"
                     f"  git add <files> && git {who} rebase --continue\n"
                     "  git reset --soft HEAD~1    to uncommit it again, then rebuild, check and submit.\n"
                     "Never use git stash: all worktrees share one stash.\n" + (r.stdout + r.stderr)[-1500:])
        if git("rev-parse", "HEAD~1") != before:
            # New commits may rename symbols: splat must regenerate asm/nonmatchings before the check can find them.
            if git("diff", "--name-only", before, "HEAD~1", "--", "config/symbol_addrs.txt", "config/ssx3_us.yaml"):
                subprocess.run(f". venv/bin/activate && python3 configure.py -a > /dev/null && "
                               f"ninja {task_objects(task)} > /dev/null",
                               shell=True, cwd=ROOT, executable="/bin/bash")
            matched2, percent2, out2 = check(task, quiet=True)
            print("after rebasing onto main: " + (out2.splitlines()[0] if out2 else "no output"))
            if matched and not matched2:
                git("reset", "-q", "--soft", "HEAD~1")
                sys.exit("no longer a MATCH after rebasing onto main (nothing was submitted). Your changes are in the "
                         "worktree on top of main: fix, check and submit again.")
            matched, percent = matched2, percent2
    restore_generated()
    # Last guard: whatever put them back (the pre-commit hook outside an agent/* branch, a manual commit), the
    # submitted commit must not carry the generated reports. Restore them from the parent and amend.
    if git("diff", "--name-only", "HEAD~1", "HEAD", "--", *generated_files, check=False):
        git("checkout", "-q", "HEAD~1", "--", *generated_files, check=False)
        git(*ident, "commit", "-q", "--amend", "--no-edit", "--no-verify", check=False)
        print("note: dropped MATCHING.md / docs/progress.svg from the commit (the reviewer regenerates them)")
    sha = git("rev-parse", "HEAD")
    # The reviewer may be on another machine: send the commit itself, as a git bundle (same SHA when fetched)
    # plus a format-patch fallback in case the reviewer lacks the base commit.
    base = git("rev-parse", "HEAD~1")
    bundle = subprocess.run(["git", "bundle", "create", "-", f"{base}..HEAD"], cwd=ROOT, capture_output=True)
    if bundle.returncode != 0:
        sys.exit(f"git bundle failed (the commit is kept; submit again to retry):\n{bundle.stderr.decode(errors='replace')}")
    patch = git("format-patch", "-1", "--stdout", "HEAD")
    reply = api("POST", f"/api/task/{task['id']}/submit", {
        "agent": agent_name(), "branch": task["branch"], "commit": sha, "symbol": symbol,
        "matched": matched, "percent": percent, "notes": notes,
        "base_commit": base, "bundle_b64": base64.b64encode(bundle.stdout).decode(), "patch": patch})
    os.remove(TASK_FILE)
    print(f"submitted as #{reply['submission']} on {task['branch']} ({sha[:8]})")


def release(args, stuck):
    task = load_task()
    notes = notes_arg(args)
    if not notes:
        sys.exit("say why with --notes \"...\"")
    api("POST", f"/api/task/{task['id']}/release", {"agent": agent_name(), "notes": notes, "stuck": stuck})
    git("checkout", "-q", "--", ".", check=False)
    git("clean", "-fdq", "-e", ".agent_task.json", "--", "src", "include", "config", check=False)
    os.remove(TASK_FILE)
    print(f"task {task['id']} handed back ({'stuck' if stuck else 'released'})")


def cmd_status(args):
    if os.path.exists(TASK_FILE):
        print_brief(load_task())
    else:
        print("no current task")
    print(json.dumps(api("GET", "/api/stats"), indent=1))


def opt(args, name):
    return args[args.index(name) + 1] if name in args and args.index(name) + 1 < len(args) else ""


def cmd_propose_split(args):
    """Propose merging a run of one-function _Unknown units into a real file. Checked locally with
    merge_unknown.py's dry run; the reviewer applies it and verifies the build. See docs/agent_task_prompt.md."""
    unit, start, end = opt(args, "--unit"), opt(args, "--start"), opt(args, "--end")
    mode, evidence = opt(args, "--mode") or "new", opt(args, "--evidence")
    if not (unit and start and end and evidence):
        sys.exit("usage: propose-split --unit <file> --start 0x.. --end 0x.. --mode new|append|prepend|other "
                 "--evidence \"...\"")
    if mode != "other":
        flag = {"new": [], "append": ["--append"], "prepend": ["--prepend"]}.get(mode)
        if flag is None:
            sys.exit("--mode must be new, append, prepend or other")
        r = subprocess.run([sys.executable, "scripts/merge_unknown.py", unit, start, end, *flag], cwd=ROOT,
                           capture_output=True, text=True)
        if r.returncode != 0:
            sys.exit("merge_unknown.py rejects this split (nothing was sent):\n" + (r.stdout + r.stderr).strip())
        print((r.stdout.strip().splitlines() or ["(dry run ok)"])[0])
    task = json.load(open(TASK_FILE)) if os.path.exists(TASK_FILE) else {}
    reply = api("POST", "/api/splits", {"agent": agent_name(), "unit": unit, "start": start, "end": end,
                                        "mode": mode, "evidence": evidence, "task": task.get("id")})
    print(f"proposed as split #{reply['split']}; the reviewer applies it. Carry on with your task.")


COMMANDS = {"setup": cmd_setup, "next": cmd_next, "check": cmd_check, "submit": cmd_submit,
            "giveup": lambda a: release(a, True), "release": lambda a: release(a, False), "status": cmd_status,
            "propose-split": cmd_propose_split}

if __name__ == "__main__":
    if len(sys.argv) < 2 or sys.argv[1] not in COMMANDS or any(a in ("-h", "--help") for a in sys.argv[2:]):
        sys.exit(__doc__)
    COMMANDS[sys.argv[1]](sys.argv[2:])
