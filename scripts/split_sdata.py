#!/usr/bin/env python3
"""Moves chosen small-data items of EE GCC's assembly output into sections of their own, for the link copy of a unit
whose small data retail has in several places (docs/notes/unit_link.md, "Small data in several places").

Jump tables (or other .rodata items) that retail has in another unit's range move the same way, to
`.rodata.0x<offset>` (`--rodata`), in the same file: nothing addresses .rodata through $gp.

Each item (a label and its data in .sdata) is named by its offset in the compiled object's .sdata, the offset that
scripts/unit_link_place.py reports (`<unit> .sdata.0x<offset> <address>` in config/linked_cxx_sections.txt). The
items given move to `.sdata.0x<offset>`, which that table places at the retail address, each with the unlisted items
after it (retail has them in a row there).

EE GCC's assembler only addresses a symbol through $gp (`lw $2,sym` -> `lw $2,%gp_rel(sym)($28)`) when the symbol
is in a section named .sdata/.sbss, or is undefined and declared small with `.extern sym,size`. So the moved items
go to a second file, assembled on its own, and the code file declares their labels `.extern`: the instructions come
out the same as before. Local labels (`$LC4`) and file-static items that cross between the two files get a global
name of their own (`sdata$<stem>$LC4`), and the two objects are joined with `ld -r`. Those names stay global: made
local after `ld -r`, a $gp-relative reference would be off by the gp0 that `ld -r` gives the joined object (the
same goes for splat's labels, which the build weakens in these objects instead of making them local).

    python3 scripts/split_sdata.py <file.s> <data.s> <stem> <offset>[,<offset>...]|- [--rodata <offset>[,...]] [--only]
        (--only: the unit has an sdata entry of its own; only the items given move)
        rewrites <file.s> in place and writes the moved items to <data.s>
"""
import re
import struct
import sys

SECTION = re.compile(r"\s*\.(?:section\s+([^\s,]+)|(text|data|rdata|sdata|sbss|bss))\b")
LABEL = re.compile(r"^([$.\w]+):\s*$")
LOCAL = re.compile(r"\$L\w+")


def data_size(line):
    """Bytes a data directive emits (None for a line that emits nothing)."""
    s = line.strip()
    m = re.match(r"\.(ascii|asciz|string)\s+(.*)$", s)
    if m:
        body = m.group(2)
        n = 0
        for lit in re.findall(r'"((?:[^"\\]|\\.)*)"', body):
            n += len(re.findall(r"\\[0-7]{1,3}|\\x[0-9a-fA-F]+|\\.|.", lit))
            if m.group(1) != "ascii":
                n += 1
        return n
    m = re.match(r"\.(byte|half|short|hword|word|int|long|dword|quad|float|single|double)\s+(.*)$", s)
    if m:
        width = {"byte": 1, "half": 2, "short": 2, "hword": 2, "word": 4, "int": 4, "long": 4, "float": 4,
                 "single": 4, "dword": 8, "quad": 8, "double": 8}[m.group(1)]
        return width * len(m.group(2).split(","))
    m = re.match(r"\.(space|skip)\s+(\d+)", s)
    if m:
        return int(m.group(2))
    if s.startswith((".align", ".type", ".size", ".globl", ".local", ".weak", ".extern", ".comm")) or not s or s.startswith("#"):
        return None
    sys.exit(f"split_sdata: can't size {s!r}")


def sections_of(lines):
    """The (current, previous) section at each line (`.previous` swaps them); .rdata is .rodata."""
    cur, prev = ".text", ".text"
    out = []
    for line in lines:
        out.append((cur, prev))
        m = SECTION.match(line)
        if m:
            name = "." + m.group(2) if m.group(2) else m.group(1)
            cur, prev = (".rodata" if name == ".rdata" else name), cur
        elif re.match(r"\s*\.previous\b", line):
            cur, prev = prev, cur
    out.append((cur, prev))
    return out


def items_of(lines, sections):
    """The data items of the given sections, in order: [label, offset, size, [line indices], alignment]."""
    offset = 0
    items = []
    pending = []       # .align/.type/.size/.globl lines before a label
    align = 0
    state = sections_of(lines)
    for i, line in enumerate(lines):
        section = state[i + 1][0]
        if SECTION.match(line) or re.match(r"\s*\.previous\b", line):
            pending = []
            continue
        m = re.match(r"\s*li\.d\s+\$\d+\s*,\s*(\S+)", line)
        if ".rodata" in sections and m and struct.pack("<d", float(m.group(1)))[:4] != bytes(4):
            # the assembler puts the double of `li.d` into a general register pair in .rodata (8 bytes, unlabeled),
            # unless its low word is zero (then it loads the high word as an immediate)
            offset = ((offset + 7) & ~7) + 8
            continue
        if section not in sections:
            continue
        s = line.strip()
        lm = LABEL.match(s)
        m = re.match(r"\.align\s+(\d+)", s)
        if m:
            offset = (offset + (1 << int(m.group(1))) - 1) & ~((1 << int(m.group(1))) - 1)
            align = max(align, int(m.group(1)))
            pending.append(i)
        elif lm:
            items.append([lm.group(1), offset, 0, pending + [i], align])
            pending, align = [], 0
        else:
            n = data_size(line)
            if n is None:
                pending.append(i)
            else:
                if not items:
                    sys.exit(f"split_sdata: data before the first {section} label")
                items[-1][2] += n
                items[-1][3].append(i)
                offset += n
    return items


def pick(items, wanted, what):
    by_offset = {it[1]: it for it in items}
    missing = wanted - set(by_offset)
    if missing:
        sys.exit(f"split_sdata: no {what} item at " + ", ".join(hex(o) for o in sorted(missing)) +
                 " (items: " + ", ".join(f"{it[0]}@{it[1]:#x}" for it in items) + ")")
    return [by_offset[o] for o in sorted(wanted)]


def split_rodata(lines, wanted):
    """Read-only items (jump tables retail has in another unit's range) go to .rodata.0x<offset> in the same file."""
    moved = pick(items_of(lines, {".rodata"}), wanted, ".rodata")
    state = sections_of(lines)
    before, after = {}, {}
    for it in moved:
        before[min(it[3])] = f"\t.section\t.rodata.{it[1]:#x},\"a\",@progbits"
        # back to the section the item was in, with the same one before it (for a later .previous)
        cur, prev = state[max(it[3]) + 1]
        after[max(it[3])] = f"\t.section\t{prev}\n\t.section\t{cur}"
    out = []
    for i, line in enumerate(lines):
        if i in before:
            out.append(before[i])
        out.append(line)
        if i in after:
            out.extend(after[i].split("\n"))
    return out


def main():
    path, data_path, stem = sys.argv[1], sys.argv[2], sys.argv[3]
    wanted = {int(x, 16) for x in sys.argv[4].split(",") if x and x != "-"}
    rodata = set()
    if "--rodata" in sys.argv:
        rodata = {int(x, 16) for x in sys.argv[sys.argv.index("--rodata") + 1].split(",") if x}
    lines = open(path, encoding="latin-1").read().split("\n")
    if rodata:
        lines = split_rodata(lines, rodata)
    if not wanted:
        open(path, "w", encoding="latin-1").write("\n".join(lines))
        return
    items = items_of(lines, {".sdata"})
    if "--only" in sys.argv:
        # a unit with an sdata entry of its own: the other items stay in .sdata
        moved = pick(items, wanted, ".sdata")
    else:
        # every item moves: one that isn't listed follows the listed one before it (retail has them in a row there)
        pick(items, wanted, ".sdata")
        if items and items[0][1] not in wanted:
            sys.exit(f"split_sdata: the first .sdata item ({items[0][0]}) isn't placed")
        moved = items
    moved_lines = {i for it in moved for i in it[3]}
    # the labels that cross: moved labels (the code refers to them) and local labels the moved data refers to
    code_text = "\n".join(l for i, l in enumerate(lines) if i not in moved_lines)
    data_refs = set()
    for it in moved:
        for i in it[3]:
            data_refs.update(LOCAL.findall(lines[i]))
    rename = {}
    for it in moved:
        if it[0].startswith("$L"):
            rename[it[0]] = f"sdata${stem}${it[0][1:]}"
        elif not re.search(rf"^\s*\.globl\s+{re.escape(it[0])}\s*$", "\n".join(lines), re.M):
            rename[it[0]] = f"sdata${stem}${it[0]}"      # a file-static item
    for name in data_refs:
        if name not in rename and re.search(rf"^{re.escape(name)}:", code_text, re.M):
            rename[name] = f"sdata${stem}${name[1:]}"

    names = re.compile("|".join(rf"(?<![\w$.]){re.escape(n)}(?![\w$.])" for n in sorted(rename, key=len, reverse=True))) \
        if rename else None

    def sub(text):
        return names.sub(lambda m: rename[m.group(0)], text) if names else text
    out_code, out_data = [], []
    for name, new in sorted(rename.items()):
        if not any(it[0] == name for it in moved):
            out_code.append(f"\t.globl\t{new}")      # a code-file label the moved data refers to
    for it in moved:
        name = rename.get(it[0], it[0])
        out_code.append(f"\t.extern\t{name},{it[2]}")
    for i, line in enumerate(lines):
        if i not in moved_lines:
            out_code.append(sub(line))
    for it in moved:
        name = rename.get(it[0], it[0])
        if it[1] in wanted:
            out_data.append(f"\t.section\t.sdata.{it[1]:#x},\"aw\",@progbits")
        out_data.append(f"\t.globl\t{name}")
        for i in it[3]:
            # no .align for the first item: the section is placed at retail's address (unloaded), which needn't be the compiled
            # alignment (bx/bxstring's "" is at 0x0048DCD4 in retail)
            # (an item that follows another in its section keeps it)
            if it[1] not in wanted or not re.match(r"\s*\.align\b", lines[i]):
                out_data.append(sub(lines[i]))
    open(path, "w", encoding="latin-1").write("\n".join(out_code))
    open(data_path, "w", encoding="latin-1").write("\n".join(out_data) + "\n")


if __name__ == "__main__":
    main()
