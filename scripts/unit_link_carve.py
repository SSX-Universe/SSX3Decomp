#!/usr/bin/env python3
"""Give a unit an undotted yaml entry for compiled data that retail has inside an unnamed entry
(docs/notes/unit_link.md, "Data in an unattributed range").

A unit's compiled object (obj/current, needs a dual build) can have .rodata (strings, jump tables), .sdata or
.data that the yaml doesn't attribute to the unit: retail's bytes sit in an unnamed `rodata`/`sdata`/`data` entry
that splat extracts for the INCLUDE_ASM build. Linked from C++ (config/linked_cxx.txt), the unit's own section must
take the place of exactly those bytes. This looks for the compiled section in the unnamed entries between the
entries of the units before and after it in code order (comparing every byte that has no relocation; each unit's
piece starts on an 8-byte boundary) and, when it occurs once, splits it off as `[start, <section>, <unit>]`. The
INCLUDE_ASM build still assembles splat's file for it, so this is byte-neutral there.

    scripts/unit_link_carve.py --section sdata render/ps2scratchpad ...     # print what would change
    scripts/unit_link_carve.py --section sdata --write render/ps2scratchpad ...
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
YAML = ROOT / "config" / "ssx3_us.yaml"
EXE = ROOT / "disc" / "SLUS_207.72"
ENTRY = re.compile(r"^(\s*- \[)(0x[0-9A-Fa-f]+)(.*)$")


def section(unit, name):
    """(bytes, set of relocated word offsets) of an object's section."""
    obj = ROOT / "obj" / "current" / (Path(unit).name + ".o")
    data = subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", f"--only-section=.{name}", str(obj), "/dev/stdout"],
                          capture_output=True).stdout
    rel = subprocess.run(["mips-linux-gnu-readelf", "-r", "-W", str(obj)], capture_output=True, text=True).stdout
    masked, current = set(), None
    for line in rel.splitlines():
        m = re.match(r"Relocation section '\.rel(\S+)'", line)
        if m:
            current = m.group(1)
            continue
        m = re.match(r"([0-9a-f]{8})\s+[0-9a-f]+\s+R_MIPS_", line)
        if m and current == f".{name}":
            masked.add(int(m.group(1), 16) & ~3)
    return data, masked


def matches(exe, at, data, masked):
    for off in range(0, len(data), 4):
        if off not in masked and exe[at + off:at + off + 4] != data[off:off + 4]:
            return False
    return True


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--section", required=True, choices=["rodata", "sdata", "data"])
    ap.add_argument("--write", action="store_true")
    ap.add_argument("units", nargs="+")
    args = ap.parse_args()
    sec = args.section
    lines = YAML.read_text().split("\n")
    exe = EXE.read_bytes()
    status = 0
    for unit in args.units:
        code = [m.group(2).strip() for m in (re.match(r"\s*- \[0x[0-9A-Fa-f]+, (cpp|c|asm), ([^\]]+)\]", l) for l in lines) if m]
        if unit not in code:
            continue
        if any(re.match(rf"\s*- \[0x[0-9A-Fa-f]+, \.?{sec}, {re.escape(unit)}\]", l) for l in lines):
            continue                                        # already has one
        data, masked = section(unit, sec)
        if not data:
            continue
        owners = {}
        for i, l in enumerate(lines):
            m = re.match(rf"\s*- \[0x[0-9A-Fa-f]+, \.?{sec}, ([^\]]+)\]", l)
            if m:
                owners.setdefault(m.group(1).strip(), i)
        pos = code.index(unit)
        before = next((owners[u] for u in reversed(code[:pos]) if u in owners), None)
        after = next((owners[u] for u in code[pos + 1:] if u in owners), None)
        if before is None or after is None:
            print(f"{unit}: no neighbouring {sec} entries")
            status = 1
            continue
        idx = [i for i in range(before, after + 1) if ENTRY.match(lines[i])]
        hits = []
        for i, j in zip(idx, idx[1:]):
            if not re.match(rf"\s*- \[0x[0-9A-Fa-f]+, {sec}\]", lines[i]):
                continue
            start, end = int(ENTRY.match(lines[i]).group(2), 16), int(ENTRY.match(lines[j]).group(2), 16)
            hits += [(i, s, end) for s in range((start + 7) & ~7, end - len(data) + 1, 8) if matches(exe, s, data, masked)]
        if len(hits) != 1:
            print(f"{unit}: compiled .{sec} ({len(data):#x} bytes) found {len(hits)} times")
            status = 1
            continue
        i, s, end = hits[0]
        start = int(ENTRY.match(lines[i]).group(2), 16)
        prefix = ENTRY.match(lines[i]).group(1)
        stop = (s + len(data) + 7) & ~7
        new = ([lines[i]] if s > start else []) + [f"{prefix}0x{s:x}, {sec}, {unit}]"] + \
              ([f"{prefix}0x{stop:x}, {sec}]"] if stop < end else [])
        print(f"{unit}: new {sec} entry {s:#x}-{min(stop, end):#x}")
        lines[i:i + 1] = new
    if args.write:
        YAML.write_text("\n".join(lines))
    return status


if __name__ == "__main__":
    sys.exit(main())
