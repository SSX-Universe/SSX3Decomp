#!/usr/bin/env python3
"""Move a unit's `lit4` yaml entry onto the retail bytes of its compiled .lit4 (docs/notes/unit_link.md).

Retail packs each unit's float literals right after the previous unit's, 4-byte aligned, but the yaml's lit4 entries
were cut at 8-byte boundaries, so many start or end one word off. A unit in config/linked_cxx.txt links its own
.lit4 in place of splat's file, so its entry must cover exactly its literals. For each unit this finds the compiled
.lit4 (obj/current, needs a dual build) in the retail executable near the entry and moves the entry's start, and the
start of the entry after it (or adds an unnamed `lit4` entry), to fit. Byte-neutral for the INCLUDE_ASM build:
only the split between splat's data files changes.

    scripts/unit_link_fix_lit4.py ai/control/bumpcontrol ...     # print what would change
    scripts/unit_link_fix_lit4.py --write ai/control/bumpcontrol ...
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


def lit4_bytes(unit):
    obj = ROOT / "obj" / "current" / (Path(unit).name + ".o")
    out = subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "--only-section=.lit4", str(obj), "/dev/stdout"],
                         capture_output=True)
    return out.stdout if out.returncode == 0 else None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("units", nargs="+")
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args()
    lines = YAML.read_text().split("\n")
    exe = EXE.read_bytes()
    status = 0
    for unit in args.units:
        idx = [i for i, l in enumerate(lines) if re.match(rf"\s*- \[0x[0-9A-Fa-f]+, lit4, {re.escape(unit)}\]\s*$", l)]
        data = lit4_bytes(unit)
        if not idx:
            if data:
                print(f"{unit}: compiled .lit4 ({len(data):#x} bytes) but no lit4 entry")
                status = 1
            continue
        if len(idx) > 1 or not data:
            print(f"{unit}: {len(idx)} lit4 entries, compiled .lit4 {len(data or b''):#x} bytes: skipped")
            status = 1
            continue
        i = idx[0]
        start = int(ENTRY.match(lines[i]).group(2), 16)
        nxt = next(j for j in range(i + 1, len(lines)) if ENTRY.match(lines[j]))
        end = int(ENTRY.match(lines[nxt]).group(2), 16)
        hits = [s for s in range(start - 0x20, start + 0x24, 4) if exe[s:s + len(data)] == data]
        if not hits:
            print(f"{unit}: compiled .lit4 not found near {start:#x}")
            status = 1
            continue
        new_start = min(hits, key=lambda s: abs(s - start))
        new_end = new_start + len(data)
        if (new_start, new_end) == (start, end):
            continue
        print(f"{unit}: lit4 {start:#x}-{end:#x} -> {new_start:#x}-{new_end:#x}")
        m = ENTRY.match(lines[i])
        lines[i] = f"{m.group(1)}0x{new_start:x}{m.group(3)}"
        if new_end != end:
            after = ENTRY.match(lines[nxt])
            following = int(ENTRY.match(lines[next(j for j in range(nxt + 1, len(lines)) if ENTRY.match(lines[j]))]).group(2), 16)
            if new_end > end or re.match(r", lit4\]\s*$", after.group(3)):
                if new_end >= following:
                    print(f"{unit}: would swallow the entry after {lines[nxt].strip()}")
                    status = 1
                    lines[i] = m.group(0)
                    continue
                lines[nxt] = f"{after.group(1)}0x{new_end:x}{after.group(3)}"      # the next entry starts later/earlier
            else:
                lines.insert(nxt, f"{m.group(1)}0x{new_end:x}, lit4]")             # a new unnamed entry for the rest
    if args.write:
        YAML.write_text("\n".join(lines))
    return status


if __name__ == "__main__":
    sys.exit(main())
