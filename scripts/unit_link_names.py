#!/usr/bin/env python3
"""Find the retail addresses of symbols a unit's compiled code uses but nothing in the link defines
(docs/notes/unit_link.md, "Symbols only the INCLUDE_ASM build had a name for").

A unit's compiled object (obj/current) can reference a vtable or global by its C++ name where retail's copy is an
unnamed D_ label, so linking the unit from C++ fails with an undefined reference. The unit's functions match, so
the retail asm of the same function has the same instruction at the same offset, with the D_ label (or another
known symbol) in place of the C++ name. This prints a config/symbol_addrs.txt line for each such name.

    scripts/unit_link_names.py fe/festatecredits ai/motion/groundmotion
"""
import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def known_symbols():
    known = {}
    for f in ("config/symbol_addrs.txt", "config/lib_symbol_addrs.txt", "config/undefined_syms_auto.txt",
              "config/undefined_funcs_auto.txt"):
        p = ROOT / f
        if p.exists():
            for line in p.read_text().splitlines():
                m = re.match(r"([A-Za-z_.][\w$.]*) = 0x([0-9A-Fa-f]+);", line)
                if m:
                    known.setdefault(m.group(1), int(m.group(2), 16))
    return known


def compiled_relocs(obj):
    """{function: [(offset in function, symbol)]} for the relocations in .text, and the object's defined globals."""
    out = subprocess.run(["mips-linux-gnu-objdump", "-dr", str(obj)], capture_output=True, text=True).stdout
    relocs = defaultdict(list)
    func, base = None, 0
    for line in out.splitlines():
        m = re.match(r"([0-9a-f]+) <(\S+)>:", line)
        if m:
            func, base = m.group(2), int(m.group(1), 16)
            continue
        m = re.match(r"\s+([0-9a-f]+): R_MIPS_\w+\s+(\S+)", line)
        if m and func:
            relocs[func].append((int(m.group(1), 16) - base, m.group(2)))
    syms = subprocess.run(["mips-linux-gnu-nm", "--defined-only", "-g", str(obj)], capture_output=True, text=True).stdout
    defined = {l.split()[-1] for l in syms.splitlines() if l.strip()}
    return relocs, defined


def retail_symbols(asm_file):
    """{offset in function: symbol} from a splat asm file (%hi/%lo/%gp_rel operands and jal targets)."""
    out = {}
    index = 0
    for line in asm_file.read_text().splitlines():
        m = re.match(r"\s*/\*\s+[0-9A-F]+\s+[0-9A-F]{8}\s+[0-9A-F]{8}\s+\*/\s+\S+\s*(.*)$", line)
        if not m:
            continue
        s = re.search(r"%(?:hi|lo|gp_rel)\(([^)+]+)", m.group(1)) or re.search(r"^(?:jal|j)\s+(\S+)", m.group(1).strip()) \
            or re.search(r"\b(D_[0-9A-F]{8})\b", m.group(1))
        if s:
            out[index * 4] = s.group(1)
        index += 1
    return out


def main():
    known = known_symbols()
    found = {}
    for unit in sys.argv[1:]:
        obj = ROOT / "obj" / "current" / (Path(unit).name + ".o")
        relocs, defined = compiled_relocs(obj)
        for func, items in relocs.items():
            asm = ROOT / "asm" / "nonmatchings" / unit / f"{func}.s"
            if not asm.exists():
                continue
            retail = retail_symbols(asm)
            for off, sym in items:
                if sym in known or sym in defined or sym.startswith(".") or sym in found:
                    continue
                r = retail.get(off)
                if not r:
                    continue
                m = re.fullmatch(r"(?:D|func|jtbl)_([0-9A-F]{8})", r)
                addr = int(m.group(1), 16) if m else known.get(r)
                if addr is not None:
                    found[sym] = (addr, unit, func, r)
    for sym, (addr, unit, func, r) in sorted(found.items(), key=lambda x: x[1][0]):
        print(f"{sym} = 0x{addr:08X}; // {unit}: retail {func} uses {r}")


if __name__ == "__main__":
    main()
