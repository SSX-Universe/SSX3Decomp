#!/usr/bin/env python3
"""Turn the game functions still in `asm` segments into one-function `_Unknown/` units, so the task server
offers them. Library code (outside propose_splits' GAME_START..GAME_END) is left alone.

    python3 scripts/carve_asm_unknown.py            report what would be carved
    python3 scripts/carve_asm_unknown.py --apply    edit config/ssx3_us.yaml and write src/_Unknown/*.cpp

Run `python3 configure.py -c` first (it reads asm/<offset>.s), then regenerate and run verify_build.sh.
Later, propose_splits.py moves these stubs into real files once names give it the evidence.
"""
import os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import propose_splits as ps

ROOT = ps.ROOT
YAML = os.path.join(ROOT, "config", "ssx3_us.yaml")
SRC = os.path.join(ROOT, "src", "_Unknown")


def unit_name(sym, addr):
    """Class_method for a mangled member function, otherwise the symbol itself."""
    if sym.startswith("func_"):
        return sym.split("__")[0]
    m = re.match(r"(_\$_|__|[A-Za-z_]\w*?__)C?(\d+)([A-Za-z_]\w*)", sym)
    if m:
        n = int(m.group(2))
        cls = m.group(3)[:n]
        meth = {"_$_": "dtor", "__": "ctor"}.get(m.group(1), m.group(1)[:-2])
        if len(cls) == n and meth:
            return f"{cls}_{meth}"
    clean = re.sub(r"\W", "_", sym.split("__")[0])
    return clean if clean and len(clean) <= 60 else "func_%08X" % addr


def main():
    apply = "--apply" in sys.argv
    lines = open(YAML).read().split("\n")
    # objdiff objects are named by basename, so a new unit can't share one with any existing unit
    used = {os.path.splitext(f)[0] for f in os.listdir(SRC)}
    used |= {m.group(1).rsplit("/", 1)[-1] for m in re.finditer(r", cpp, ([^\]\s]+)\]", "\n".join(lines))}
    used = {u.lower() for u in used}
    out, carved, files = [], 0, {}
    for line in lines:
        m = re.match(r"(\s*)- \[(0x[0-9a-fA-F]+), asm\]\s*$", line)
        if not m:
            out.append(line)
            continue
        start = int(m.group(2), 16)
        path = os.path.join(ROOT, "asm", "%X.s" % start)
        if not (ps.GAME_START <= start < ps.GAME_END) or not os.path.exists(path):
            out.append(line)
            continue
        funcs = ps.parse_functions(path)
        if not funcs:
            out.append(line)
            continue
        indent = m.group(1)
        if funcs[0][0] - ps.DELTA != start:   # leading non-function bytes stay asm
            out.append(line)
        for addr, sym, _ in funcs:
            if len(sym) > 200:   # too long for its asm/nonmatchings file name: stays asm
                out.append(f"{indent}- [0x{addr - ps.DELTA:x}, asm]")
                continue
            base = unit_name(sym, addr)
            name = base if base.lower() not in used else "%s_%08X" % (base, addr)
            used.add(name.lower())
            out.append(f"{indent}- [0x{addr - ps.DELTA:x}, cpp, _Unknown/{name}]  # needs to be sorted")
            files[name] = sym
            carved += 1
    print(f"{carved} functions -> {len(files)} _Unknown units")
    if not apply:
        return
    open(YAML, "w").write("\n".join(out))
    for name, sym in files.items():
        with open(os.path.join(SRC, name + ".cpp"), "w") as fh:
            fh.write(f'#include "common.h"\n\nINCLUDE_ASM("_Unknown/{name}", {sym});\n')


if __name__ == "__main__":
    main()
