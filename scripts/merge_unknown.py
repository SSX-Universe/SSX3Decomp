#!/usr/bin/env python3
"""Merge a run of consecutive one-function src/_Unknown units into one real unit.

    python3 scripts/merge_unknown.py <unit> <start vram> <end vram> [--apply]

<unit> is the source path without extension (e.g. main/visualeffectsmenu). Every yaml segment from <start> up to
(not including) <end> must be an `_Unknown` or `_UnknownLib` unit. A run of only C units becomes <unit>.c; any
C++ unit in it, or --cpp, makes <unit>.cpp (C functions in it are then declared extern "C" from a header). Their INCLUDE_ASM lines, and any C++ under them, are
concatenated in address order into src/<unit>.cpp (an empty "//Known file in project" placeholder is
replaced). With --append, <unit> must be the yaml unit just before <start>: the units are added to its end
(for a file whose global constructor stubs show it runs on through them). With --prepend, <unit> must be the
yaml unit that starts at <end>: the units are put in front of its first function and its segment starts at
<start>. The units' #include lines are merged at the top. Run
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


def _add_includes(old, missing):
    """Adds #include lines after the file's last #include, so they come after an inline unit's
    `#pragma implementation` block (a header read before the pragma is taken as interface only, and its inline
    copies are no longer emitted)."""
    incs = [m for m in re.finditer(r'^#include .*\n', old, re.M)]
    k = incs[-1].end() if incs else 0
    return old[:k] + "\n".join(missing) + "\n" + old[k:]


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
            if m.group(3) not in ("cpp", "c") or not name.startswith(("_Unknown/", "_UnknownLib/")):
                sys.exit(f"0x{a:08X} is {m.group(3)} {name}, not an _Unknown unit")
            picked.append((i, a, name, m.group(3)))
            if first is None:
                first = (i, m.group(1))
    if not picked or picked[0][1] != start:
        sys.exit("no _Unknown unit starts exactly at the start address")
    # a run of C units becomes a .c file; any C++ unit in it (or --cpp) makes the whole file C++
    kind = "c" if all(p[3] == "c" for p in picked) and "--cpp" not in sys.argv else "cpp"
    target = os.path.join(ROOT, "src", unit + "." + kind)
    append = "--append" in sys.argv
    prepend = "--prepend" in sys.argv
    nxt_line = None
    if prepend:
        for i, l in enumerate(lines):
            m = seg.match(l)
            if m and int(m.group(2), 16) + DELTA == end:
                if ((m.group(4) or "").split() or [""])[0] != unit:
                    sys.exit(f"--prepend: the segment at 0x{end:08X} is {m.group(3)} {m.group(4)}, not {unit}")
                nxt_line = i
                kind = m.group(3)  # joining an existing file keeps its language
                target = os.path.join(ROOT, "src", unit + "." + kind)
                break
        if nxt_line is None:
            sys.exit(f"--prepend: no segment starts at 0x{end:08X}")
    if append:
        prev = None
        for l in lines[:first[0]]:
            m = seg.match(l)
            if m:
                prev = (m.group(3), (m.group(4) or "").split()[0] if m.group(4) else "")
        if prev is None or prev[1] != unit:
            sys.exit(f"--append: the segment before 0x{start:08X} is {prev}, not {unit}")
        kind = prev[0]  # joining an existing file keeps its language
        target = os.path.join(ROOT, "src", unit + "." + kind)
    elif not prepend and os.path.exists(target) and open(target).read().strip() not in ("", PLACEHOLDER):
        sys.exit(f"{target} already has content")
    includes, bodies = [], []
    for _, _, name, k in picked:
        src = open(os.path.join(ROOT, "src", name + "." + k)).read()
        for inc in re.findall(r'^#include .*$', src, re.M):
            if inc not in includes:
                includes.append(inc)
        body = re.sub(r'^#include .*\n', "", src, flags=re.M).strip("\n")
        bodies.append(body.replace(f'INCLUDE_ASM("{name}",', f'INCLUDE_ASM("{unit}",'))
    if '#include "common.h"' in includes:
        includes.remove('#include "common.h"')
    if append:
        old = open(target).read()
        missing = [i for i in includes if i not in old]
        if missing:
            old = _add_includes(old, missing)
        text = old.rstrip("\n") + "\n\n" + "\n\n".join(bodies) + "\n"
    elif prepend:
        old = open(target).read()
        missing = [i for i in includes if i not in old]
        if missing:
            old = _add_includes(old, missing)
        k = old.index("INCLUDE_ASM(")
        text = old[:k] + "\n\n".join(bodies) + "\n\n" + old[k:]
    else:
        text = "\n".join(['#include "common.h"'] + includes) + "\n\n" + "\n\n".join(bodies) + "\n"
    # A unit's data defined for the asm build (`#ifndef SKIP_ASM` blocks with definitions) must come before the
    # first INCLUDE_ASM: the included asm leaves the assembler in .text, so data after it lands in the code.
    first_asm = text.find("INCLUDE_ASM(")
    hoisted = []

    def _hoist(m):
        if m.start() > first_asm and re.search(r'^\w[^(;]*=', m.group(1), re.M):
            hoisted.append(m.group(0).rstrip("\n"))
            return ""
        return m.group(0)
    text = re.sub(r'#ifndef SKIP_ASM\n(.*?)#endif\n\n?', _hoist, text, flags=re.S)
    if hoisted:
        k = text.find("INCLUDE_ASM(")
        k = text.rfind("\n\n", 0, k) + 2 if text.rfind("\n\n", 0, k) >= 0 else k
        text = text[:k] + "\n\n".join(hoisted) + "\n\n" + text[k:]
        print(f"  moved {len(hoisted)} data block(s) above the first INCLUDE_ASM; check their order against the "
              f"retail section (one object's .sdata/.data is contiguous, in definition order)")
    print(f"{len(picked)} units 0x{start:08X}-0x{end:08X} -> {unit}" + (" (appended)" if append else " (prepended)" if prepend else ""))
    if not apply:
        return
    keep = {p[0] for p in picked}
    out = []
    for i, l in enumerate(lines):
        if i == first[0] and not append:
            out.append(f"{first[1]}- [0x{start - DELTA:x}, {kind}, {unit}]")
        elif i == nxt_line:
            continue
        elif i not in keep:
            out.append(l)
    open(YAML, "w").write("\n".join(out))
    os.makedirs(os.path.dirname(target), exist_ok=True)
    open(target, "w").write(text)
    for _, _, name, k in picked:
        os.remove(os.path.join(ROOT, "src", name + "." + k))


if __name__ == "__main__":
    main()
