#!/usr/bin/env python3
"""Add INCLUDE_RODATA lines for a unit whose .rodata piece is its own (`.rodata, <unit>` in the yaml).

With rodata migration, splat moves constants used by a single function into that function's .s file
(emitted where its INCLUDE_ASM is). Every other symbol in the piece needs an INCLUDE_RODATA line, and the
unit's .rodata only comes out byte-identical if all of them are emitted in address order. This script
takes the undefined data symbols from a failed link (or --syms), finds the migrated symbols in the unit's
function files, and inserts each INCLUDE_RODATA just before the INCLUDE_ASM of the function that owns the
next migrated symbol (or at the end of the file).

    python3 scripts/place_rodata.py <unit> --syms D_0048DD40,D_0048DDD8,...
    python3 scripts/place_rodata.py <unit> --from-link /tmp/nj.log
Then run configure.py -c -o (splat emits the INCLUDE_RODATA files) and verify_build.sh.
"""
import glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def addr(sym):
    m = re.search(r"_([0-9A-F]{8})$", sym)
    return int(m.group(1), 16) if m else None


def main():
    unit = sys.argv[1]
    if "--syms" in sys.argv:
        syms = sys.argv[sys.argv.index("--syms") + 1].split(",")
    else:
        log = open(sys.argv[sys.argv.index("--from-link") + 1], encoding="utf-8", errors="replace").read()
        syms = sorted(set(re.findall(r"undefined reference to `((?:D|jtbl)_[0-9A-F]{8})'", log)))
    # migrated symbols: glabels inside the .rodata block of each function file
    migrated = []   # (addr, sym, function)
    for p in glob.glob(os.path.join(ROOT, "asm", "nonmatchings", unit, "*.s")):
        func = os.path.basename(p)[:-2]
        in_rodata = False
        for line in open(p, encoding="utf-8", errors="replace"):
            if line.startswith(".section"):
                in_rodata = ".rodata" in line
            m = re.match(r"glabel (\S+)", line)
            if m and in_rodata and addr(m.group(1)):
                migrated.append((addr(m.group(1)), m.group(1), func))
    migrated.sort()
    src_path = os.path.join(ROOT, "src", unit + ".cpp")
    src = open(src_path, encoding="utf-8").read()
    order = [m.group(1) for m in re.finditer(r'^INCLUDE_ASM\("[^"]+", ([^)]+)\);', src, re.M)]
    pos = {f: i for i, f in enumerate(order)}
    # the migrated symbols must already be in function order, or no placement can work
    seq = [pos[f] for _, _, f in migrated]
    if seq != sorted(seq):
        sys.exit("migrated rodata isn't in function order; the piece boundaries are probably wrong")
    before = {}       # function -> [syms to emit before its INCLUDE_ASM]
    tail = []
    for s in sorted(syms, key=addr):
        nxt = next((m for m in migrated if m[0] > addr(s)), None)
        if nxt:
            before.setdefault(nxt[2], []).append(s)
        else:
            tail.append(s)
    for func, ss in before.items():
        marker = f'INCLUDE_ASM("{unit}", {func});'
        block = "".join(f'INCLUDE_RODATA("{unit}", {s});\n\n' for s in ss)
        src = src.replace(marker, block + marker, 1)
    if tail:
        src = src.rstrip("\n") + "\n\n" + "".join(f'INCLUDE_RODATA("{unit}", {s});\n\n' for s in tail)
    open(src_path, "w", encoding="utf-8", newline="\n").write(src)
    print(f"{len(syms)} INCLUDE_RODATA lines: {sum(len(v) for v in before.values())} before functions, "
          f"{len(tail)} at the end; {len(migrated)} migrated symbols")


if __name__ == "__main__":
    main()
