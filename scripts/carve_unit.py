#!/usr/bin/env python3
"""Give functions at the start or end of a unit back to an asm segment (undo a wrong placement).

    python3 scripts/carve_unit.py <unit> --head <first symbol to keep>
    python3 scripts/carve_unit.py <unit> --tail <last symbol to keep>

Removes the INCLUDE_ASM lines before/after that symbol from src/<unit>.cpp (refusing if any of them has
C++) and adjusts config/ssx3_us.yaml so the removed code is an asm segment again. Run
`python3 configure.py -c -o` first (addresses come from asm/nonmatchings) and verify_build.sh after.
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
YAML = os.path.join(ROOT, "config", "ssx3_us.yaml")
DELTA = 0xFF000


def address(unit, sym):
    p = os.path.join(ROOT, "asm", "nonmatchings", unit, sym + ".s")
    for line in open(p, encoding="utf-8", errors="replace"):
        m = re.search(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ", line)
        if m:
            return int(m.group(1), 16)
    sys.exit(f"no address for {sym}")


def main():
    unit, mode, sym = sys.argv[1], sys.argv[2], sys.argv[3]
    p = os.path.join(ROOT, "src", unit + ".cpp")
    s = open(p, encoding="utf-8").read()
    marker = f'INCLUDE_ASM("{unit}", {sym});'
    i = s.index(marker)
    lines = open(YAML, encoding="utf-8").read().split("\n")
    idx = next(k for k, l in enumerate(lines) if re.match(rf"\s*- \[0x[0-9a-f]+, cpp, {re.escape(unit)}\]", l))
    indent = re.match(r"(\s*)", lines[idx]).group(1)
    start = int(re.search(r"0x([0-9a-f]+)", lines[idx]).group(1), 16)
    if mode == "--head":
        first = re.search(rf'^INCLUDE_ASM(?:_FILE)?\("{re.escape(unit)}", ', s, re.M).start()
        removed = s[first:i]
        new_start = address(unit, sym) - DELTA
        lines[idx:idx + 1] = [f"{indent}- [0x{start:x}, asm]", f"{indent}- [0x{new_start:x}, cpp, {unit}]"]
        s = s[:first] + s[i:]
    elif mode == "--tail":
        end = s.index("\n", i) + 1
        m = re.search(r"#ifdef SKIP_ASM.*?#endif\n", s[end:], re.S)
        if m and m.start() == 0:
            end += m.end()
        rest = s[end:]
        removed = rest
        names = re.findall(rf'INCLUDE_ASM(?:_FILE)?\("{re.escape(unit)}", (?:[\w$]+, )?([^)]+)\);', rest)
        if not names:
            sys.exit("nothing after it")
        cut = address(unit, names[0]) - DELTA
        lines[idx + 1:idx + 1] = [f"{indent}- [0x{cut:x}, asm]"]
        s = s[:end].rstrip("\n") + "\n"
    else:
        sys.exit(__doc__)
    if "SKIP_ASM" in removed:
        sys.exit("a removed function has C++; move it by hand")
    n = removed.count("INCLUDE_ASM")
    open(p, "w", encoding="utf-8", newline="\n").write(s)
    open(YAML, "w", encoding="utf-8", newline="\n").write("\n".join(lines))
    print(f"{unit}: {n} functions back to asm")


if __name__ == "__main__":
    main()
