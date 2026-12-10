#!/usr/bin/env python3
"""Review agent submissions from the decompilation task server and merge the good ones.

Run from the main checkout (WSL, venv active), on a clean `main`:
    python3 scripts/review_queue.py list                     pending submissions
    python3 scripts/review_queue.py show ID                  details, automatic guideline checks and the diff
    python3 scripts/review_queue.py accept ID [--notes ".."] [--allow-partial]
            merge into main, rebuild, re-check the function and the full ELF; undone if anything fails
    python3 scripts/review_queue.py accept-batch ID [ID ...] [--notes ".."] [--allow-partial]
                                                     [--allow-lost "Class::func(args)" ...]
            the same for several at once: one rebuild and one full-link verify for the whole batch
    python3 scripts/review_queue.py reject ID --notes ".."   send it back to the queue with your notes

Split proposals (agents send them with `agent_client.py propose-split`):
    python3 scripts/review_queue.py splits                   pending proposals with their evidence
    python3 scripts/review_queue.py accept-split ID [--notes ".."]
            apply it with merge_unknown.py, regenerate, full-link verify, commit (not pushed); undone if it fails
    python3 scripts/review_queue.py accept-split ID --manual [--notes ".."]
            mark a mode "other" proposal accepted after applying it by hand
    python3 scripts/review_queue.py reject-split ID --notes ".."

The automatic checks only flag things; the reviewer reads the code against docs/decomp_workflow.md and
docs/style_guide.md before accepting.
"""
import json, os, re, subprocess, sys, urllib.request

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
from pathlib import Path
ROOT_PATH = Path(ROOT)
SERVER = os.environ.get("DECOMP_SERVER", "http://127.0.0.1:8765")
ALLOWED_PATHS = ("src/", "include/", "config/symbol_addrs.txt", "docs/problematic_functions.md",
                 "docs/unnamed_symbols.md", "docs/notes/")


def api(method, path, data=None):
    req = urllib.request.Request(SERVER + path, method=method,
                                 data=json.dumps(data).encode() if data is not None else None,
                                 headers={"Content-Type": "application/json"})
    try:
        with urllib.request.urlopen(req, timeout=30) as r:
            return json.loads(r.read())
    except urllib.error.URLError as e:
        sys.exit(f"cannot reach {SERVER}: {e}")


def sh(cmd, check=True):
    r = subprocess.run(cmd, cwd=ROOT, shell=True, capture_output=True, text=True, executable="/bin/bash")
    if check and r.returncode != 0:
        raise RuntimeError(f"{cmd}\n{r.stdout[-3000:]}\n{r.stderr[-3000:]}")
    return r.stdout


def ensure_commit(sub):
    """Make the submission's commit available locally. Agents on other machines send it with the submission:
    a git bundle (fetching it gives the same SHA) and a format-patch fallback for when the bundle's base is
    missing here. Returns the commit to review, which is sub['commit_sha'] unless the patch had to be used."""
    sha = sub["commit_sha"]
    if subprocess.run(["git", "cat-file", "-e", f"{sha}^{{commit}}"], cwd=ROOT, capture_output=True).returncode == 0:
        return sha
    if subprocess.run(["git", "fetch", "-q", "origin", sub["branch"]], cwd=ROOT, capture_output=True).returncode == 0 \
            and subprocess.run(["git", "cat-file", "-e", f"{sha}^{{commit}}"], cwd=ROOT, capture_output=True).returncode == 0:
        return sha
    ref = f"refs/heads/{sub['branch']}"
    if sub.get("has_bundle"):
        path = os.path.join(ROOT, ".git", f"submission-{sub['id']}.bundle")
        try:
            with urllib.request.urlopen(f"{SERVER}/api/submission/{sub['id']}/bundle", timeout=120) as r, \
                    open(path, "wb") as f:
                f.write(r.read())
            r = subprocess.run(["git", "fetch", "-q", path, f"+HEAD:{ref}"], cwd=ROOT, capture_output=True, text=True)
            if r.returncode == 0:
                return sha
            print(f"bundle fetch failed ({r.stderr.strip()[-300:]}); trying the patch")
        except urllib.error.URLError as e:
            print(f"bundle download failed ({e}); trying the patch")
        finally:
            if os.path.exists(path):
                os.remove(path)
    if not sub.get("patch"):
        sys.exit(f"commit {sha[:10]} isn't here, and the submission has no usable bundle or patch")
    # Apply the patch in a temporary worktree so the main checkout is never touched.
    base = sub.get("base_commit")
    if not base or subprocess.run(["git", "cat-file", "-e", f"{base}^{{commit}}"], cwd=ROOT,
                                  capture_output=True).returncode != 0:
        base = "main"
    tmp = os.path.join(ROOT, ".git", f"submission-{sub['id']}-wt")
    try:
        sh(f"git worktree add -q --detach '{tmp}' {base}")
        r = subprocess.run(["git", "-c", "user.name=GlitcherOG",
                            "-c", "user.email=54088472+GlitcherOG@users.noreply.github.com", "am", "-q", "--3way"],
                           cwd=tmp, input=sub["patch"], capture_output=True, text=True)
        if r.returncode != 0:
            sys.exit(f"the submission's patch doesn't apply onto {base}:\n{r.stderr[-1500:]}")
        new = subprocess.run(["git", "rev-parse", "HEAD"], cwd=tmp, capture_output=True, text=True).stdout.strip()
        sh(f"git update-ref {ref} {new}")
        print(f"applied the patch onto {base[:10]} as {new[:10]} (branch {sub['branch']})")
        return new
    finally:
        sh(f"git worktree remove --force '{tmp}'", check=False)


def lint(sub):
    """Automatic checks against the workflow and style guide. Returns a list of warnings."""
    warnings = []
    base = sh(f"git merge-base main {sub['commit_sha']}").strip()
    files = sh(f"git diff --name-only {base} {sub['commit_sha']}").split()
    for f in files:
        if not f.startswith(ALLOWED_PATHS):
            warnings.append(f"touches {f} (outside src/, include/, symbol_addrs.txt and the notes docs)")
    diff = sh(f"git diff -U0 {base} {sub['commit_sha']} -- src include")
    added = [l[1:] for l in diff.splitlines() if l.startswith("+") and not l.startswith("+++")]
    removed = [l[1:] for l in diff.splitlines() if l.startswith("-") and not l.startswith("---")]
    if any("INCLUDE_ASM" in l for l in removed) and \
            sum("INCLUDE_ASM" in l for l in removed) > sum("INCLUDE_ASM" in l for l in added):
        warnings.append("removes INCLUDE_ASM lines (they must stay; the C++ goes under #ifdef SKIP_ASM)")
    if any(l.startswith("INCLUDE_RODATA") for l in removed):
        warnings.append("removes or moves INCLUDE_RODATA lines (they place the unit's .rodata in address order; "
                        "see docs/data_sections.md)")
    patterns = [(r"\bparam_\d+|\b[ui]Var\d+|\bf?Var\d+\b", "decompiler-style names (param_1, uVar2, ...)"),
                (r'extern\s+"C"', 'extern "C" (only for real C library code)'),
                (r"\bnullptr\b", "nullptr (this compiler predates C++11; use 0)"),
                (r"\bgoto\b", "goto"),
                (r"\(\s*\*\s*\(\s*\w+\s*\*\s*\)\s*\(\s*\(\s*\w+\s*\)|\*\s*\(\s*\w+\s*\*\s*\)\s*\("
                 r"|\(\s*(char|u8|unsigned char)\s*\*\s*\)\s*\w+\s*\+", "raw pointer arithmetic on offsets"),
                (r"\b(unk|field)_[0-9a-fA-F]+\b", "placeholder member names (unk_XX / field_XX)"),
                (r"\t", "tab indentation (use 4 spaces)")]
    for regex, what in patterns:
        hits = [l for l in added if re.search(regex, l)]
        if hits:
            warnings.append(f"{what}: {hits[0].strip()[:90]}")
    if not any("#ifdef SKIP_ASM" in l for l in added):
        warnings.append("no new #ifdef SKIP_ASM block")
    for f in files:
        if f.endswith((".cpp", ".c")):
            new = misplaced_blocks(sh(f"git show {sub['commit_sha']}:{f}", check=False))
            old = misplaced_blocks(sh(f"git show {base}:{f}", check=False))
            for what in new[len(old):] if len(new) > len(old) else []:
                warnings.append(f"{f}: #ifdef SKIP_ASM block not directly below its INCLUDE_ASM line ({what})")
    return warnings


def misplaced_blocks(text):
    """`#ifdef SKIP_ASM` blocks whose line just above isn't an INCLUDE_ASM(...) line, described by the next line."""
    lines = text.splitlines()
    return [(lines[i + 1].strip() if i + 1 < len(lines) else "?")
            for i, l in enumerate(lines) if l.strip() == "#ifdef SKIP_ASM"
            and not (i > 0 and lines[i - 1].strip().startswith("INCLUDE_ASM("))]


def cmd_list(args):
    subs = api("GET", "/api/submissions?state=pending")
    if not subs:
        print("no pending submissions")
    n_splits = len(api("GET", "/api/splits?state=pending"))
    if n_splits:
        print(f"{n_splits} pending split proposal(s): review_queue.py splits")
    for s in subs:
        status = "MATCH" if s["matched"] else f"{s['percent'] or 0:.2f}%"
        print(f"#{s['id']:<4} task {s['task_id']:<5} {status:>7}  {s['agent']:<14} {s['unit']}  {s['symbol']}")
        if s["notes"]:
            print(f"        notes: {s['notes'][:150]}")


def cmd_show(args):
    sub = api("GET", f"/api/submission/{args[0]}")
    sub["commit_sha"] = ensure_commit(sub)
    task = api("GET", f"/api/task/{sub['task_id']}")
    print(json.dumps({k: sub[k] for k in ("id", "task_id", "agent", "branch", "commit_sha", "matched", "percent",
                                          "notes", "state", "review_notes")}, indent=1))
    if task["notes"]:
        print("task history:")
        for n in task["notes"]:
            print(f"  [{n['time']} {n['who']}] {n['text']}")
    print("\nautomatic checks:")
    for w in lint(sub) or ["none flagged"]:
        print("  - " + w)
    base = sh(f"git merge-base main {sub['commit_sha']}").strip()
    print("\n" + sh(f"git diff --stat {base} {sub['commit_sha']}"))
    print(sh(f"git diff {base} {sub['commit_sha']}"))


def cmd_accept(args):
    sub = api("GET", f"/api/submission/{args[0]}")
    notes = args[args.index("--notes") + 1] if "--notes" in args else ""
    if sh("git rev-parse --abbrev-ref HEAD").strip() != "main" or sh("git status --porcelain --untracked-files=no").strip():
        sys.exit("run this from a clean main checkout")
    if not sub["matched"] and "--allow-partial" not in args:
        sys.exit("submission doesn't match; pass --allow-partial to accept a same-behaviour partial anyway")
    sub["commit_sha"] = ensure_commit(sub)
    before = sh("git rev-parse HEAD").strip()
    try:
        sh(f"git -c user.name=GlitcherOG -c user.email=54088472+GlitcherOG@users.noreply.github.com "
           f"merge --no-ff -m 'Merge agent submission #{sub['id']}: {sub['symbol']}' {sub['commit_sha']}")
        print("merged; rebuilding ...")
        sh(". venv/bin/activate && python3 configure.py -a > /dev/null")
        # Keep going past compile errors: a submission whose unit doesn't build just fails its check below and
        # is set aside, instead of sinking the whole batch.
        errs = sh(". venv/bin/activate && ninja -k 0 2>&1 | grep -E '^src/.*: |FAILED' | head -20", check=False)
        if errs.strip():
            print("build errors (those submissions will be set aside):\n" + errs.rstrip())
        out = sh(f". venv/bin/activate && python3 scripts/check_func.py {sub['unit']} '{sub['symbol']}' --quiet", check=False)
        print(out.strip())
        if "MATCH" not in out and "--allow-partial" not in args:
            raise RuntimeError("function does not match after merging")
        out = sh(". venv/bin/activate && scripts/verify_build.sh --no-configure", check=False)
        if "IDENTICAL" not in out:
            raise RuntimeError("full ELF is no longer identical:\n" + out[-2000:])
    except RuntimeError as e:
        sh(f"git reset -q --hard {before}", check=False)
        sys.exit(f"accept failed, main restored:\n{e}")
    api("POST", f"/api/submission/{sub['id']}/decision", {"decision": "accepted", "notes": notes})
    print(f"accepted #{sub['id']}; main is now {sh('git rev-parse --short HEAD').strip()} (not pushed)")


SYMS_PATH = "config/symbol_addrs.txt"
SYM_ENTRY = re.compile(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;")


def sym_entries(text):
    """address -> (name, line) for a symbol_addrs.txt text."""
    out = {}
    for line in text.splitlines():
        m = SYM_ENTRY.match(line)
        if m:
            out.setdefault(int(m.group(2), 16), (m.group(1), line.strip()))
    return out


def is_placeholder(name):
    """func_/D_ names and C-style Class_method placeholders (no mangling)."""
    return bool(re.match(r"(func|D|jtbl|lit)_[0-9A-Fa-f]{8}", name)) or \
        ("__" not in name and "$" not in name and bool(re.match(r"c[A-Z]\w*_\w+$", name)))


def resolve_symbols(ours_text, theirs_text, base_text=""):
    """Union of two symbol_addrs.txt versions, sorted by address. Where an address has two names, main's
    (ours) wins and the submission's name is returned for renaming. Returns (text, renames) or raises
    ValueError when one name ends up at two addresses."""
    ours, theirs = sym_entries(ours_text), sym_entries(theirs_text)
    base = sym_entries(base_text)
    merged, renames = dict(ours), {}
    for addr, (name, line) in theirs.items():
        # deleted on main since the branch point and unchanged on the branch: stays deleted
        if addr not in ours and base.get(addr) == (name, line):
            continue
        if addr in merged:
            ours_name = merged[addr][0]
            if ours_name != name:
                # The branch still has the name it started from: main renamed it since (for example a name
                # without evidence turned back into a placeholder), so main's name stands.
                if base.get(addr, (None,))[0] == name:
                    renames[name] = ours_name
                elif is_placeholder(ours_name) and not is_placeholder(name):
                    merged[addr] = (name, line)      # a real name beats main's placeholder
                    renames[ours_name] = name
                else:
                    renames[name] = ours_name
            continue
        merged[addr] = (name, line)
    seen = {}
    for addr, (name, _line) in merged.items():
        if name in seen:
            raise ValueError(f"{name} would be at both 0x{seen[name]:08X} and 0x{addr:08X}")
        seen[name] = addr
    return "\n".join(line for _a, (_n, line) in sorted(merged.items())) + "\n", renames


def rename_include_asm(renames):
    for path in [*(ROOT_PATH / "src").rglob("*.cpp"), *(ROOT_PATH / "src").rglob("*.c")]:
        text = path.read_text(encoding="utf-8", errors="surrogateescape")
        new = re.sub(r'(INCLUDE_ASM(?:_FILE)?\("[^"]+",\s*(?:[\w$]+,\s*)?)([^)\s]+)(\s*\))',
                     lambda m: m.group(1) + renames.get(m.group(2), m.group(2)) + m.group(3), text)
        if new != text:
            path.write_text(new, encoding="utf-8", errors="surrogateescape")


def merge_submission(sub):
    """Merge one submission into the current branch; False (and the merge undone) on a conflict.

    symbol_addrs.txt is one sorted entry per line, so a conflict there alone is resolved mechanically:
    both sides' entries are kept and re-sorted; where an address got two names, main's wins and the
    submission's INCLUDE_ASM lines are renamed to it; a name landing at two addresses is a real conflict."""
    msg = f"Merge agent submission #{sub['id']}: {sub['symbol']}"
    ident = "git -c user.name=GlitcherOG -c user.email=54088472+GlitcherOG@users.noreply.github.com"
    r = subprocess.run(f"{ident} merge -q --no-ff -m '{msg}' {sub['commit_sha']}",
                       cwd=ROOT, shell=True, capture_output=True, text=True, executable="/bin/bash")
    if r.returncode != 0:
        conflicted = sh("git diff --name-only --diff-filter=U", check=False).split()
        # The generated reports are rebuilt after every batch: take main's copy.
        generated = [f for f in conflicted if f in ("MATCHING.md", "docs/progress.svg")]
        if generated:
            sh("git checkout --ours -- " + " ".join(generated) + " && git add -- " + " ".join(generated), check=False)
            conflicted = [f for f in conflicted if f not in generated]
            if not conflicted:
                sh(f"{ident} commit -q --no-verify -m '{msg} (generated reports: main kept)'")
                return True
        if conflicted != [SYMS_PATH]:
            sh("git merge --abort", check=False)
            return False
        try:
            text, renames = resolve_symbols(sh(f"git show :2:{SYMS_PATH}"), sh(f"git show :3:{SYMS_PATH}"),
                                            sh(f"git show :1:{SYMS_PATH}", check=False))
        except ValueError as e:
            print(f"#{sub['id']}: symbol_addrs.txt conflict not resolvable ({e})")
            sh("git merge --abort", check=False)
            return False
        (ROOT_PATH / SYMS_PATH).write_text(text, encoding="utf-8")
        if renames:
            rename_include_asm(renames)
            print(f"#{sub['id']}: names settled (old -> kept): " + ", ".join(f"{a} -> {b}" for a, b in renames.items()))
        sh("git add -A src config", check=False)
        sh(f"{ident} commit -q --no-verify -m '{msg} (symbol_addrs.txt merged and re-sorted)'")
        print(f"#{sub['id']}: resolved the symbol_addrs.txt conflict")
        return True
    # A clean merge can still leave the file unsorted (an entry placed by an older rename_symbol.py).
    current = (ROOT_PATH / SYMS_PATH).read_text(encoding="utf-8")
    try:
        text, _ = resolve_symbols(current, "")
    except ValueError as e:
        print(f"#{sub['id']}: {e}")
        sh("git reset -q --hard HEAD~1", check=False)
        return False
    if text != current:
        (ROOT_PATH / SYMS_PATH).write_text(text, encoding="utf-8")
        sh(f"git add {SYMS_PATH} && {ident} commit -q --no-verify --amend --no-edit", check=False)
    return True


def cmd_accept_batch(args):
    """Accept several submissions with one rebuild and one full-link verify instead of one each.

    Merges every submission (skipping conflicts), rebuilds once and checks each function. If any fail,
    main is reset and only the passing ones are merged again. Then verify_build.sh runs once; if the
    ELF isn't identical, main is reset and the slow one-at-a-time `accept` is the fallback."""
    notes = args[args.index("--notes") + 1] if "--notes" in args else ""
    allow_partial = "--allow-partial" in args
    ids = [a for i, a in enumerate(args) if a.isdigit() and (i == 0 or args[i - 1] != "--notes")]
    if not ids:
        sys.exit("usage: review_queue.py accept-batch ID [ID ...] [--notes ..] [--allow-partial]")
    if sh("git rev-parse --abbrev-ref HEAD").strip() != "main" or sh("git status --porcelain --untracked-files=no").strip():
        sys.exit("run this from a clean main checkout")
    subs = []
    for i in ids:
        sub = api("GET", f"/api/submission/{i}")
        if sub["state"] != "pending":
            print(f"#{i}: skipped, it is {sub['state']}")
            continue
        if not sub["matched"] and not allow_partial:
            print(f"#{i}: skipped, not a match (use --allow-partial, or accept it on its own)")
            continue
        sub["commit_sha"] = ensure_commit(sub)
        subs.append(sub)
    before = sh("git rev-parse HEAD").strip()

    def merge_all(batch):
        merged = []
        for sub in batch:
            if merge_submission(sub):
                merged.append(sub)
            else:
                print(f"#{sub['id']}: merge conflict, left pending")
        return merged

    def build_and_check(batch):
        print(f"rebuilding once for {len(batch)} submission(s) ...")
        sh(". venv/bin/activate && python3 configure.py -a > /dev/null")
        errs = sh(". venv/bin/activate && ninja -k 0 2>&1 | grep -E '^src/.*: |FAILED' | head -20", check=False)
        if errs.strip():
            print("build errors (those submissions will be set aside):\n" + errs.rstrip())
        good, bad = [], []
        for sub in batch:
            out = sh(f". venv/bin/activate && python3 scripts/check_func.py {sub['unit']} '{sub['symbol']}' --quiet",
                     check=False).strip()
            ok = "MATCH" in out or allow_partial
            print(f"#{sub['id']}: {out.splitlines()[0] if out else 'no output'}")
            (good if ok else bad).append(sub)
        return good, bad

    try:
        batch = merge_all(subs)
        good, bad = build_and_check(batch)
        if bad:
            print(f"{len(bad)} didn't match after merging; merging the other {len(good)} again")
            sh(f"git reset -q --hard {before}")
            batch = merge_all(good)
            good, bad2 = build_and_check(batch)
            if bad2:
                raise RuntimeError("functions stopped matching when merged without the failures: "
                                   + ", ".join(f"#{s['id']}" for s in bad2))
        if not good:
            sh(f"git reset -q --hard {before}")
            sys.exit("nothing left to accept")
        print("full-link verify ...")
        out = sh(". venv/bin/activate && scripts/verify_build.sh --no-configure", check=False)
        if "IDENTICAL" not in out:
            raise RuntimeError("full ELF is no longer identical; accept these one at a time to find the culprit:\n"
                               + out[-1500:])
    except RuntimeError as e:
        sh(f"git reset -q --hard {before}", check=False)
        sys.exit(f"accept-batch failed, main restored:\n{e}")
    # Merge commits skip the pre-commit hook, so refresh the matching report here (verify_build.sh has just
    # restored the dual-object build it reads).
    sh(". venv/bin/activate && python3 scripts/matching_report.py > /dev/null", check=False)
    # A header change in one submission can break functions that already matched elsewhere (only the
    # submitted functions are checked above), so compare the report with the one before the batch.
    lost = matched_functions(sh(f"git show {before}:MATCHING.md", check=False)) - \
        matched_functions(open(os.path.join(ROOT, "MATCHING.md"), encoding="utf-8").read())
    lost -= renamed_in_batch(lost, before)
    # --allow-lost "Name(args)" (repeatable): a loss the reviewer checked, e.g. a class rename the rename
    # detection misses (both the class and the destructor name change).
    lost -= {args[i + 1] for i, a in enumerate(args) if a == "--allow-lost" and i + 1 < len(args)}
    if lost:
        sh(f"git reset -q --hard {before}", check=False)
        sys.exit("accept-batch failed, main restored: these functions matched before the batch and don't now "
                 "(a shared-header change; accept the batch in parts to find it):\n  " + "\n  ".join(sorted(lost)))
    if sh("git status --porcelain --untracked-files=no").strip():
        sh("git add MATCHING.md docs/progress.svg && git -c user.name=GlitcherOG "
           "-c user.email=54088472+GlitcherOG@users.noreply.github.com commit -q --no-verify "
           "-m 'Update MATCHING.md after merging agent submissions'", check=False)
    for sub in good:
        api("POST", f"/api/submission/{sub['id']}/decision", {"decision": "accepted", "notes": notes})
    print(f"accepted {', '.join('#' + str(s['id']) for s in good)}; main is now "
          f"{sh('git rev-parse --short HEAD').strip()} (not pushed)")
    for sub in bad:
        print(f"#{sub['id']} is still pending (didn't match after merging)")


def renamed_in_batch(lost, before):
    """The lost report names that are placeholders (func_XXXXXXXX, Class_method) renamed by the batch: the
    function is still there under its new name, so it isn't a regression."""
    def by_name(text):
        return {m.group(1): m.group(2).upper() for m in re.finditer(r"^\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", text, re.M)}
    old = by_name(sh(f"git show {before}:config/symbol_addrs.txt", check=False))
    new_at = {a: n for n, a in by_name(open(os.path.join(ROOT, "config", "symbol_addrs.txt"), encoding="utf-8").read()).items()}
    out = set()
    for name in lost:
        core = name.split("(")[0]
        auto = re.match(r"func_([0-9A-Fa-f]{8})$", core)
        if auto and core not in old and new_at.get(auto.group(1).upper(), core) != core:
            out.add(name)                      # an auto-named placeholder (no symbol_addrs entry) now named
            continue
        prefixes = [core + "__"]
        if "::" in core:                       # a demangled member: also its GCC 2.95 prefix, method__<len>Class
            cls, meth = core.rsplit("::", 1)
            if "::" not in cls:
                prefixes.append(f"{meth}__{len(cls)}{cls}")
        for n, a in old.items():
            if (n == core or any(n.startswith(p) for p in prefixes)) and new_at.get(a, n) != n:
                out.add(name)
                break
    return out


def matched_functions(report):
    """The functions a MATCHING.md report lists as Matching."""
    return set(re.findall(r"^\| `([^`]+)` \| Matching \|", report, re.M))


def cmd_splits(args):
    splits = api("GET", "/api/splits?state=" + (args[0] if args else "pending"))
    if not splits:
        print("no pending split proposals")
    for p in splits:
        print(f"split #{p['id']:<4} {p['mode']:<8} {p['unit']}  {p['start']}-{p['end_addr']}  by {p['agent']}"
              + (f" (task {p['task_id']})" if p["task_id"] else ""))
        print(f"        evidence: {p['evidence']}")


def get_split(split_id):
    for p in api("GET", "/api/splits?state=pending"):
        if str(p["id"]) == str(split_id):
            return p
    sys.exit(f"split #{split_id} is not pending")


def cmd_accept_split(args):
    p = get_split(args[0])
    notes = args[args.index("--notes") + 1] if "--notes" in args else ""
    if "--manual" in args:
        api("POST", f"/api/split/{p['id']}/decision", {"decision": "accepted", "notes": notes or "applied by hand"})
        return print(f"split #{p['id']} marked accepted")
    if p["mode"] == "other":
        sys.exit("mode 'other': apply it by hand, verify, then accept-split ID --manual")
    if sh("git status --porcelain --untracked-files=no -- src config include").strip():
        sys.exit("src/, config/ or include/ has uncommitted changes; commit or stash them first")
    before = sh("git rev-parse HEAD").strip()
    flag = {"new": "", "append": "--append", "prepend": "--prepend"}[p["mode"]]
    try:
        print(sh(f". venv/bin/activate && python3 scripts/merge_unknown.py {p['unit']} {p['start']} "
                 f"{p['end_addr']} {flag} --apply").strip())
        print("regenerating and verifying the full link ...")
        out = sh(". venv/bin/activate && python3 configure.py -c > /dev/null && scripts/verify_build.sh", check=False)
        if "IDENTICAL" not in out:
            raise RuntimeError("full ELF is not identical after the split:\n" + out[-1500:])
        sh(". venv/bin/activate && python3 scripts/matching_report.py > /dev/null", check=False)
        lost = matched_functions(sh(f"git show {before}:MATCHING.md", check=False)) - \
            matched_functions(open(os.path.join(ROOT, "MATCHING.md"), encoding="utf-8").read())
        if lost:
            raise RuntimeError("functions stopped matching:\n  " + "\n  ".join(sorted(lost)))
        sh("git add -A src config/ssx3_us.yaml MATCHING.md docs/progress.svg")
        sh("git -c user.name=GlitcherOG -c user.email=54088472+GlitcherOG@users.noreply.github.com commit -q "
           f"--no-verify -m 'Split: {p['unit']} {p['start']}-{p['end_addr']} ({p['mode']}, proposed by {p['agent']})"
           f"\n\nEvidence: {p['evidence'].replace(chr(39), '')}'")
    except RuntimeError as e:
        sh(f"git reset -q --hard {before}", check=False)
        sh("git clean -fdq -- src", check=False)
        sys.exit(f"accept-split failed, main restored (reject it with a note, or fix and retry):\n{e}")
    api("POST", f"/api/split/{p['id']}/decision", {"decision": "accepted", "notes": notes})
    print(f"split #{p['id']} accepted; main is now {sh('git rev-parse --short HEAD').strip()} (not pushed). "
          "Run tools/decomp_server/server.py sync after pushing.")


def cmd_reject_split(args):
    if "--notes" not in args:
        sys.exit("say why with --notes \"...\"")
    get_split(args[0])
    api("POST", f"/api/split/{args[0]}/decision", {"decision": "rejected", "notes": args[args.index("--notes") + 1]})
    print(f"split #{args[0]} rejected")


def cmd_reject(args):
    if "--notes" not in args:
        sys.exit("say what to fix with --notes \"...\"")
    notes = args[args.index("--notes") + 1]
    reply = api("POST", f"/api/submission/{args[0]}/decision", {"decision": "rejected", "notes": notes})
    print(f"rejected; task is {reply['task_state']} again with your notes attached")


COMMANDS = {"list": cmd_list, "show": cmd_show, "accept": cmd_accept, "accept-batch": cmd_accept_batch,
            "reject": cmd_reject, "splits": cmd_splits, "accept-split": cmd_accept_split,
            "reject-split": cmd_reject_split}

if __name__ == "__main__":
    if len(sys.argv) < 2 or sys.argv[1] not in COMMANDS or (sys.argv[1] not in ("list", "splits") and len(sys.argv) < 3):
        sys.exit(__doc__)
    COMMANDS[sys.argv[1]](sys.argv[2:])
