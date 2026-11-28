#!/usr/bin/env python3
"""Merge a run of consecutive one-function src/_Unknown units into one real unit.

    python3 scripts/merge_unknown.py <unit> <start vram> <end vram> [--apply]

<unit> is the source path without .cpp (e.g. main/visualeffectsmenu). Every yaml segment from <start> up to
(not including) <end> must be an `_Unknown` cpp unit. Their INCLUDE_ASM lines, and any C++ under them, are
concatenated in address order into src/<unit>.cpp (an empty "//Known file in project" placeholder is
replaced; an existing file refuses). The units' #include lines are merged at the top. Run
`python3 configure.py -c` afterwards and check verify_build.sh.

Evidence first: the start is usually the file's first function (its PSP object's first function), the end the
next file's start. GCC's global constructor/destructor stubs (`func(1 or 0, 0xFFFF)` calls to the file's static
initialiser) are the last functions of a file.
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
YAML = os.path.join(ROOT, "config", "ssx3_us.yaml")
DELTA = 0xFF000
PLACEHOLDER = "//Known file in project"


def main():
    if len(sys.argv) < 4:
        sys.exit(__doc__)
    unit, start, end = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)
    apply = "--apply" in sys.argv
    lines = open(YAML).read().split("\n")
    seg = re.compile(r"(\s*)- \[(0x[0-9a-fA-F]+), (\w+)(?:, ([^\]]+))?\]")
    picked, first = [], None
    for i, l in enumerate(lines):
        m = seg.match(l)
        if not m:
            continue
        a = int(m.group(2), 16) + DELTA
        if start <= a < end:
            name = (m.group(4) or "").split()[0] if m.group(4) else ""
            if m.group(3) != "cpp" or not name.startswith("_Unknown/"):
                sys.exit(f"0x{a:08X} is {m.group(3)} {name}, not an _Unknown unit")
            picked.append((i, a, name))
            if first is None:
                first = (i, m.group(1))
    if not picked or picked[0][1] != start:
        sys.exit("no _Unknown unit starts exactly at the start address")
    target = os.path.join(ROOT, "src", unit + ".cpp")
    if os.path.exists(target) and open(target).read().strip() not in ("", PLACEHOLDER):
        sys.exit(f"{target} already has content")
    includes, bodies = [], []
    for _, _, name in picked:
        src = open(os.path.join(ROOT, "src", name + ".cpp")).read()
        for inc in re.findall(r'^#include .*$', src, re.M):
            if inc not in includes:
                includes.append(inc)
        body = re.sub(r'^#include .*\n', "", src, flags=re.M).strip("\n")
        bodies.append(body.replace(f'INCLUDE_ASM("{name}",', f'INCLUDE_ASM("{unit}",'))
    if '#include "common.h"' in includes:
        includes.remove('#include "common.h"')
    text = "\n".join(['#include "common.h"'] + includes) + "\n\n" + "\n\n".join(bodies) + "\n"
    print(f"{len(picked)} units 0x{start:08X}-0x{end:08X} -> {unit}")
    if not apply:
        return
    keep = {i for i, _, _ in picked}
    out = []
    for i, l in enumerate(lines):
        if i == first[0]:
            out.append(f"{first[1]}- [0x{start - DELTA:x}, cpp, {unit}]")
        elif i not in keep:
            out.append(l)
    open(YAML, "w").write("\n".join(out))
    os.makedirs(os.path.dirname(target), exist_ok=True)
    open(target, "w").write(text)
    for _, _, name in picked:
        os.remove(os.path.join(ROOT, "src", name + ".cpp"))


if __name__ == "__main__":
    main()
