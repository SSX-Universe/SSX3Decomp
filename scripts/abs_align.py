#!/usr/bin/env python3
"""Rewrites EE GCC's assembly output so that 16-byte alignment in .rodata is absolute instead of relative to the
object's section (docs/notes/unit_link.md, "Absolute alignment").

Retail's jump tables (`.align 4` in .rdata) sit on 16-byte boundaries of the final address, while each object's
.rodata starts on an 8-byte boundary: be/beintscore's starts at 0x0045A858 with "BEScoreInt" and its table follows
at 0x0045A870, 0x18 bytes in, where the compiled object (aligned within its own section) has it 0x10 bytes in. The
original toolchain kept the alignment absolute; GNU ld can't, so the link copy of a unit whose .rodata doesn't start
on a 16-byte boundary is assembled from a copy of its compiler output in which every `.align 4` of .rdata becomes
`.align 3` plus the 8 bytes of padding the final address needs. The section's own alignment drops to 8 as well.
obj/current (what objdiff compares) is untouched.

A unit whose static initialiser stubs retail has in another unit (a `-` in config/static_inits.txt: the unity units'
`_stubs` and `_tail` units) gets them out of .text the same way: `--sti I` (or `I,D`) puts `_GLOBAL_$I$...`
(`_GLOBAL_$D$...`) in a section of its own, `.text.sti_I` (`.text.sti_D`), which config/linked_cxx_sections.txt
places at the retail stub.

    python3 scripts/abs_align.py <file.s> <rodata address> [--sti I,D]    rewrite in place (address: retail VMA,
                                                                           e.g. 0x45a858; 0 for none)
"""
import re
import sys

RODATA = {".rdata", ".rodata"}


def move_stubs(text: str, kinds) -> str:
    """Puts the _GLOBAL_$<kind>$ functions of `kinds` in their own .text.sti_<kind> sections."""
    out = []
    lines = text.split("\n")
    stub = None
    for i, line in enumerate(lines):
        s = line.strip()
        m = re.fullmatch(r"\.globl\s+_GLOBAL_\$([ID])\$\S+", s)
        if m and m.group(1) in kinds:
            stub = m.group(1)
        elif stub and s == ".text":
            out.append(f"\t.section\t.text.sti_{stub},\"ax\",@progbits")
            continue
        out.append(line)
        if stub and re.fullmatch(r"\.end\s+_GLOBAL_\$[ID]\$\S+", s):
            out.append("\t.text")
            stub = None
    return "\n".join(out)


def rewrite(text: str, base: int) -> str:
    if base % 16 == 0:
        return text
    if base % 8:
        sys.exit(f"abs_align: .rodata address {base:#x} isn't 8-aligned")
    out = []
    section = ".text"
    based = False
    for line in text.split("\n"):
        s = line.strip()
        m = re.match(r"\.section\s+([^\s,]+)", s)
        if m:
            section = m.group(1)
        elif re.fullmatch(r"\.(text|data|rdata|sdata|sbss|bss)", s):
            section = s
        elif section in RODATA:
            m = re.fullmatch(r"\.align\s+(\d+)", s)
            if m and int(m.group(1)) > 4:
                sys.exit(f"abs_align: .align {m.group(1)} in .rodata")
            if m and int(m.group(1)) == 4:
                out.append("\t.align\t3")
                out.append(f"\t.space\t(((. - $Labs_align_base) + {base % 16}) & 8)")
                continue
        out.append(line)
        if section in RODATA and not based:
            # the first switch to .rodata: offset 0 of the section
            out.append("$Labs_align_base:")
            based = True
    return "\n".join(out)


def main():
    path, base = sys.argv[1], int(sys.argv[2], 0)
    kinds = sys.argv[sys.argv.index("--sti") + 1].split(",") if "--sti" in sys.argv else []
    with open(path, encoding="latin-1") as fh:
        text = fh.read()
    new = rewrite(text, base)
    if kinds:
        new = move_stubs(new, kinds)
    if new != text:
        with open(path, "w", encoding="latin-1") as fh:
            fh.write(new)


if __name__ == "__main__":
    main()
