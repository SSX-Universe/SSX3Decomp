#!/usr/bin/env python3
"""Rebuild one unit and diff one function against the retail code with objdiff.

Usage (from the repo root, venv active, after `python3 configure.py -c -o`):
    python3 scripts/check_func.py <unit> <mangled symbol> [--quiet]

<unit> is the objdiff unit name, i.e. the src path without `.cpp` (e.g. `main/gamemode`).
<mangled symbol> is the name used in INCLUDE_ASM (e.g. `getMode__C12cGameModeMan`).

Prints MATCH, or the objdiff match percentage plus a side-by-side listing (target = retail on the left,
current = your C++ on the right) with the rows objdiff marks as different flagged `!!`.
A function whose only differences are the retail alignment nop after it, or the name of a data
symbol (retail D_XXXXXXXX vs. data your C++ defines, e.g. a static table), counts as a MATCH.
Branch targets print as section offsets, so they can differ between the columns without being a diff.
Exit status 0 only on a MATCH.
"""
import json, os, re, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OBJDIFF = os.path.join(ROOT, "tools", "objdiff", "objdiff-cli")


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    quiet = "--quiet" in sys.argv
    if len(args) != 2:
        sys.exit(__doc__)
    unit_name, symbol = args
    os.chdir(ROOT)

    units = {u["name"]: u for u in json.load(open("objdiff.json"))["units"]}
    unit = units.get(unit_name)
    if unit is None:
        sys.exit(f"no unit '{unit_name}' in objdiff.json (run `python3 configure.py -c -o` after adding a cpp segment)")

    # build.ninja has no header dependencies, so always recompile the C++ object: a header-only change
    # would otherwise be missed.
    if os.path.exists(unit["base_path"]):
        os.remove(unit["base_path"])
    build = subprocess.run(["ninja", unit["target_path"], unit["base_path"]], capture_output=True, text=True)
    if build.returncode != 0:
        print(build.stdout[-6000:], build.stderr[-3000:])
        sys.exit("build failed")

    with tempfile.NamedTemporaryFile(suffix=".json", delete=False) as fh:
        out = fh.name
    res = subprocess.run([OBJDIFF, "diff", "-p", ".", "-u", unit_name, "-o", out, "--format", "json", symbol],
                         capture_output=True, text=True)
    if res.returncode != 0:
        print(res.stdout, res.stderr)
        sys.exit("objdiff failed")
    data = json.load(open(out))
    os.unlink(out)

    def find(side):
        for s in data[side]["symbols"]:
            if s["name"] == symbol:
                return s
        return None

    left, right = find("left"), find("right")
    if left is None:
        sys.exit(f"{symbol} not found in the target object (check the INCLUDE_ASM name)")
    if right is None:
        print(f"{symbol}: MISSING from your build (is the SKIP_ASM definition there, with the same mangled name?)")
        names = sorted(s["name"] for s in data["right"]["symbols"] if s.get("kind") == "SYMBOL_FUNCTION")
        print("functions your build defines:", ", ".join(names))
        sys.exit(1)

    def rows(sym):
        out = []
        for r in sym.get("instructions", []):
            ins = r.get("instruction")
            out.append((ins["formatted"] if ins else "", r.get("diff_kind", "")))
        return out

    lr, rr = rows(left), rows(right)

    # The retail symbol size includes the nop that pads the next function to 8 bytes; the compiled
    # function's size does not. A diff that is only trailing padding nops on the target side is a match.
    def is_padding(i):
        return all(lr[j][0].strip() in ("nop", "") and (j >= len(rr) or not rr[j][0].strip()) for j in range(i, len(lr)))

    # Retail data that has not been moved into C++ yet is still referenced as D_XXXXXXXX (or jtbl_/
    # lit_ labels). When the C++ defines that data itself (a function-static table, a string literal),
    # the instruction is the same but the relocation names a different symbol. Treat a row as equal
    # when the only difference is such a data symbol name.
    data_sym = re.compile(r"\b(?:D|jtbl|lit|literal)_[0-9A-Fa-f]{8}\b")
    def strip_syms(text):
        return re.sub(r"%(hi|lo|gp_rel)\([^)]*\)", r"%\1(sym)", text)
    data_renames = set()
    def same_but_data_name(i):
        if i >= len(lr) or i >= len(rr):
            return False
        a, b = lr[i][0], rr[i][0]
        if a == b or not data_sym.search(a) or strip_syms(a) != strip_syms(b):
            return False
        data_renames.add((data_sym.search(a).group(0), re.search(r"%(?:hi|lo|gp_rel)\(([^)]*)\)", b).group(1)))
        return True

    first_diff = next((i for i in range(max(len(lr), len(rr)))
                       if ((i < len(lr) and lr[i][1]) or (i < len(rr) and rr[i][1])) and not same_but_data_name(i)), None)
    pct = left.get("match_percent", 0.0)
    padded = pct < 100.0 and first_diff is not None and len(rr) <= len(lr) and is_padding(first_diff)
    matched = pct >= 100.0 or padded or (first_diff is None and len(lr) == len(rr))
    notes = []
    if padded:
        notes.append("only the trailing alignment nop differs")
    if matched and data_renames:
        notes.append("static data not linked yet: " + ", ".join(f"{t} = {c}" for t, c in sorted(data_renames)))
    note = f" ({'; '.join(notes)})" if notes else ""
    print(f"{symbol}: {'MATCH' if matched else f'{pct:.2f}%'}{note}  (target {left.get('size')} bytes, current {right.get('size')} bytes)")
    if matched or quiet:
        sys.exit(0 if matched else 1)

    for i in range(max(len(lr), len(rr))):
        a, ka = lr[i] if i < len(lr) else ("", "")
        b, kb = rr[i] if i < len(rr) else ("", "")
        mark = "!!" if ka or kb else "  "
        print(f"{mark} {i * 4:4X}  {a:<42} | {b}")
    sys.exit(1)


if __name__ == "__main__":
    main()
