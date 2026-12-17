#!/usr/bin/env python3
"""Pre-check units for config/linked_cxx.txt (docs/notes/unit_link.md).

For each unit, compares the sections of its compiled object (obj/current, the -DSKIP_ASM build) with the retail
ranges its yaml entries cover, the way place_linked_cxx_sections in configure.py would link them:

    .text + .gnu.linkonce.t.*          against the unit's cpp/c entry
    .data                              against its .data / data entries
    .rodata + .gnu.linkonce.r/d.*      against its .rodata entry
    .lit4, .sdata                      against its lit4 / .sdata / sdata entries

A size difference, a section with no retail range, or an extra section (.sbss, .bss, COMMON, .lit8, ...) is
reported. OK means only that the sizes agree: the SHA-1 of the full link is the real test.

    scripts/unit_link_check.py input/inputpad ai/ridermetrix     # these units
    scripts/unit_link_check.py --all                             # every unit with a source file
"""
import argparse
import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
YAML = ROOT / "config" / "ssx3_us.yaml"

SECTION_OF = {"cpp": ".text", "c": ".text", ".data": ".data", "data": ".data", ".rodata": ".rodata",
              "rodata": ".rodata", "lit4": ".lit4", ".lit4": ".lit4", ".sdata": ".sdata", "sdata": ".sdata"}


def yaml_ranges():
    """{unit: {section: [(start, size, dotted)]}} from the main segment's subsegments (file offsets)."""
    entries = []
    for line in YAML.read_text().splitlines():
        m = re.match(r"\s*- \[(0x[0-9A-Fa-f]+)(?:, *([.\w]+))?(?:, *([^\]]+))?\]", line)
        if m:
            entries.append((int(m.group(1), 16), m.group(2), (m.group(3) or "").strip()))
    out = defaultdict(lambda: defaultdict(list))
    for i, (start, kind, unit) in enumerate(entries[:-1]):
        if unit and kind in SECTION_OF:
            out[unit][SECTION_OF[kind]].append((start, entries[i + 1][0] - start, kind.startswith(".")))
    return out


def object_sections(obj: Path):
    """[(name, size, align)] of an object's allocated sections, and whether it has COMMON symbols."""
    text = subprocess.run(["mips-linux-gnu-readelf", "-S", "-W", str(obj)], capture_output=True, text=True).stdout
    secs = []
    for line in text.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+\S+\s+\S+\s+([0-9a-f]+)\s+\S+\s+(\S*)\s+\S+\s+\S+\s+(\d+)", line)
        if m and "A" in m.group(4):
            secs.append((m.group(1), int(m.group(3), 16), int(m.group(5))))
    syms = subprocess.run(["mips-linux-gnu-readelf", "-s", "-W", str(obj)], capture_output=True, text=True).stdout
    common = [l.split()[-1] for l in syms.splitlines() if " COM " in l or "SCOM" in l]
    return secs, common


def check(unit, ranges):
    obj = ROOT / "obj" / "current" / (Path(unit).name + ".o")
    if not obj.exists():
        return "NO-OBJECT", []
    secs, common = object_sections(obj)
    have = defaultdict(int)
    problems = []
    for name, size, align in secs:
        if name in (".text", ".data", ".rodata", ".lit4", ".sdata"):
            have[name] += size
        elif name.startswith(".gnu.linkonce.t."):
            have[".text"] += size
        elif name.startswith((".gnu.linkonce.r.", ".gnu.linkonce.d.")):
            have[".rodata"] += size
        elif name in (".reginfo", ".mdebug.eabi64", ".mdebug.eabi32", ".comment", ".pdr"):
            continue
        elif size:
            problems.append(f"{name}:{size:#x}")
    if common:
        problems.append("COMMON:" + ",".join(common[:4]))
    r = ranges.get(unit, {})
    for section in (".text", ".data", ".rodata", ".lit4", ".sdata"):
        want = sum(s for _, s, _ in r.get(section, ()))
        got = have.get(section, 0)
        if len(r.get(section, ())) > 1:
            problems.append(f"{section}:{len(r[section])}-ranges")
        # retail pads a unit's sections to 8 (pad_owned_data puts that back)
        if got != want and not (want and got <= want < got + 8 and want % 4 == 0):
            problems.append(f"{section}:{got:#x}!={want:#x}")
    return ("OK" if not problems else "DIFF"), problems


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("units", nargs="*")
    ap.add_argument("--all", action="store_true")
    args = ap.parse_args()
    ranges = yaml_ranges()
    units = args.units
    if args.all:
        units = sorted(u for u in ranges if (ROOT / "src" / (u + ".cpp")).exists() or (ROOT / "src" / (u + ".c")).exists())
    for unit in units:
        status, problems = check(unit, ranges)
        print(f"{status}\t{unit}\t{' '.join(problems)}")


if __name__ == "__main__":
    sys.exit(main())
