#!/usr/bin/env python3
"""Review agent submissions from the decompilation task server and merge the good ones.

Run from the main checkout (WSL, venv active), on a clean `main`:
    python3 scripts/review_queue.py list                     pending submissions
    python3 scripts/review_queue.py show ID                  details, automatic guideline checks and the diff
    python3 scripts/review_queue.py accept ID [--notes ".."] [--allow-partial]
            merge into main, rebuild, re-check the function and the full ELF; undone if anything fails
    python3 scripts/review_queue.py reject ID --notes ".."   send it back to the queue with your notes

The automatic checks only flag things; the reviewer reads the code against docs/decomp_workflow.md and
docs/style_guide.md before accepting.
"""
import json, os, re, subprocess, sys, urllib.request

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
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
        if f.endswith(".cpp"):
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
    for s in subs:
        status = "MATCH" if s["matched"] else f"{s['percent'] or 0:.2f}%"
        print(f"#{s['id']:<4} task {s['task_id']:<5} {status:>7}  {s['agent']:<14} {s['unit']}  {s['symbol']}")
        if s["notes"]:
            print(f"        notes: {s['notes'][:150]}")


def cmd_show(args):
    sub = api("GET", f"/api/submission/{args[0]}")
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
    before = sh("git rev-parse HEAD").strip()
    try:
        sh(f"git -c user.name=GlitcherOG -c user.email=54088472+GlitcherOG@users.noreply.github.com "
           f"merge --no-ff -m 'Merge agent submission #{sub['id']}: {sub['symbol']}' {sub['commit_sha']}")
        print("merged; rebuilding ...")
        sh(". venv/bin/activate && python3 configure.py -c -o > /dev/null && ninja > /dev/null")
        out = sh(f". venv/bin/activate && python3 scripts/check_func.py {sub['unit']} '{sub['symbol']}' --quiet", check=False)
        print(out.strip())
        if "MATCH" not in out and "--allow-partial" not in args:
            raise RuntimeError("function does not match after merging")
        out = sh(". venv/bin/activate && scripts/verify_build.sh", check=False)
        if "IDENTICAL" not in out:
            raise RuntimeError("full ELF is no longer identical:\n" + out[-2000:])
    except RuntimeError as e:
        sh(f"git reset -q --hard {before}", check=False)
        sys.exit(f"accept failed, main restored:\n{e}")
    api("POST", f"/api/submission/{sub['id']}/decision", {"decision": "accepted", "notes": notes})
    print(f"accepted #{sub['id']}; main is now {sh('git rev-parse --short HEAD').strip()} (not pushed)")


def cmd_reject(args):
    if "--notes" not in args:
        sys.exit("say what to fix with --notes \"...\"")
    notes = args[args.index("--notes") + 1]
    reply = api("POST", f"/api/submission/{args[0]}/decision", {"decision": "rejected", "notes": notes})
    print(f"rejected; task is {reply['task_state']} again with your notes attached")


COMMANDS = {"list": cmd_list, "show": cmd_show, "accept": cmd_accept, "reject": cmd_reject}

if __name__ == "__main__":
    if len(sys.argv) < 2 or sys.argv[1] not in COMMANDS or (sys.argv[1] != "list" and len(sys.argv) < 3):
        sys.exit(__doc__)
    COMMANDS[sys.argv[1]](sys.argv[2:])
