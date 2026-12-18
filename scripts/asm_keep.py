#!/usr/bin/env python3
"""Links a unit from its compiled C++ while some of its functions keep retail's asm (docs/notes/unit_link.md,
"Partial functions kept as asm").

A unit in config/linked_cxx.txt links its compiled object. A function of it that doesn't match yet (a partial,
listed in config/linked_asm_funcs.txt) would put its non-matching code in the executable, so the link copy of such a
unit is made from the compiler's assembly output (ninja rule link_obj_abs) with each of those functions replaced by
the retail asm of its INCLUDE_ASM line, at the same position. obj/current (what objdiff compares) is not touched.

`cut` rewrites the compiler output (after scripts/abs_align.py):
  - the function's code, from `.ent` to `.end`, is cut. The .text after it goes to a section of its own,
    `.text.lcxx<N>`, so the compiled .text becomes parts with a gap where each cut function was;
  - its data stays where GCC emitted it (string literals before the function, which the asm still uses), except:
    - its jump tables (`.word $L..` lines in .rdata pointing into the cut code) get the words of the retail jump
      table in the same order (`jtbl_XXXXXXXX`, the case labels the retail asm defines with `jlabel`), under the
      retail name;
    - EE GCC's assembler puts the float literal of each `li.s` into .lit4 (with -G8, when both halves of the value
      are nonzero). The cut code's literals are replaced by the retail function's: the .lit4 words its asm loads
      from $gp, read from the retail executable, at the place of the cut code. With -G0 an `li.d` whose low word
      isn't zero puts its double into .rdata; those stay, in order;
  - each cut function's asm goes to a piece file, `<file.s>.keep<N>.s`: the INCLUDE_ASM expansion, without the
    `.section .rodata` block splat puts a migrated jump table in (the table now comes from the compiled .rdata).
`merge` assembles the pieces with binutils (like every INCLUDE_ASM object: EE GCC's assembler pads short loops) and
joins them with the compiled object through `ld -r`, whose script interleaves .text: part 0, piece 1, part 1, ...

    python3 scripts/asm_keep.py cut <file.s> <unit> <func>[,<func>...] [--g0]   (--g0: the unit is built with -G0)
    python3 scripts/asm_keep.py merge <file.s> <out.o> <in.o>...
"""
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
YAML = ROOT / "config" / "ssx3_us.yaml"
RETAIL = ROOT / "disc" / "SLUS_207.72"
GP = 0x004A30F0
MAIN_ROM, MAIN_VRAM = 0x1000, 0x100000
CROSS = "mips-linux-gnu-"

SECTION_RE = re.compile(r"\s*(?:\.section\s+([^\s,]+)|\.(text|data|rdata|sdata|sbss|bss)\s*$)")


def section_of(line):
    m = SECTION_RE.match(line)
    if not m:
        return None
    return m.group(1) or "." + m.group(2)


def lit4_range():
    """(start, end) VMA of retail's .lit4: the first lit4 entry of the yaml to the next entry of another kind."""
    start = end = None
    for line in YAML.read_text(encoding="utf-8").split("\n"):
        m = re.match(r"\s*- \[(0x[0-9A-Fa-f]+), \.?(\w+)", line)
        if not m:
            continue
        addr = int(m.group(1), 16) - MAIN_ROM + MAIN_VRAM
        if m.group(2) == "lit4":
            if start is None:
                start = addr
        elif start is not None:
            end = addr
            break
    return start, end


def retail_words(addr, count):
    data = RETAIL.read_bytes()
    off = addr - MAIN_VRAM + MAIN_ROM
    return list(struct.unpack_from(f"<{count}I", data, off))


def symbol_address(name):
    """VMA of a D_/jtbl_ style name (its hex suffix)."""
    m = re.search(r"_([0-9A-Fa-f]{8})$", name)
    return int(m.group(1), 16) if m else None


def asm_file(unit, func):
    path = ROOT / "asm" / "nonmatchings" / unit / f"{func}.s"
    if not path.exists():
        sys.exit(f"asm_keep: no retail asm {path}")
    return path


def find_jtbl(unit, name):
    """The `.word` operands of retail jump table `name`: from the function's own asm (splat migrates a table of the
    unit into it), an INCLUDE_RODATA file, or splat's data files."""
    cands = list((ROOT / "asm" / "nonmatchings" / unit).glob("*.s")) + list((ROOT / "asm" / "data").rglob("*.s"))
    pat = re.compile(rf"^\s*dlabel\s+{re.escape(name)}\s*$")
    for path in cands:
        lines = path.read_text(encoding="latin-1").split("\n")
        for i, line in enumerate(lines):
            if pat.match(line):
                words = []
                for l in lines[i + 1:]:
                    s = re.sub(r"/\*.*?\*/", "", l).strip()
                    if not s:
                        continue
                    m = re.match(r"\.word\s+(\S+)$", s)
                    if not m:
                        break
                    words.append(m.group(1))
                return words
    sys.exit(f"asm_keep: retail jump table {name} not found")


def retail_info(unit, func):
    """(piece text, [jump table names in address order], [lit4 VMAs]) of a retail function's asm."""
    text = asm_file(unit, func).read_text(encoding="latin-1")
    body, skip = [], False
    for line in text.split("\n"):
        sec = section_of(line)
        if sec is not None:
            skip = sec != ".text"
            continue
        if not skip:
            body.append(line)
    code = "\n".join(body)
    jtbls = sorted(set(re.findall(r"%(?:hi|lo)\((jtbl_[0-9A-Fa-f]{8})\)", code)), key=symbol_address)
    lo, hi = lit4_range()
    lits = set()
    for m in re.finditer(r",\s*(-?0x[0-9A-Fa-f]+|-?\d+|%gp_rel\((\w+)\))\(\$gp\)", code):
        if m.group(2):
            addr = symbol_address(m.group(2))
        else:
            addr = GP + int(m.group(1), 0)
        if addr is not None and lo <= addr < hi:
            lits.add(addr)
    piece = (
        '.include "include/macro.inc"\n'
        # not .text: binutils gives .text 16-byte alignment, which would pad the part before the piece
        '.section .text.keep,"ax",@progbits\n'
        "   .set noat\n"
        "   .set noreorder\n"
        f"   .globl\t{func}\n"
        f"   .ent\t{func}\n"
        f"{code}\n"
        "   .set reorder\n"
        "   .set at\n"
        f"   .end\t{func}\n"
    )
    return piece, jtbls, sorted(lits)


def float_bits(text):
    return struct.unpack("<I", struct.pack("<f", float(text)))[0]


def static_init_names(unit):
    """{compiled name: retail name} of the unit's static initialiser (config/static_inits.txt): the compiler output
    names it __static_initialization_and_destruction_0, scripts/rename_static_init.py renames it in the object."""
    table = ROOT / "config" / "static_inits.txt"
    out = {}
    if table.exists():
        for line in table.read_text().splitlines():
            f = line.split("#", 1)[0].split()
            if len(f) == 4 and f[0] == unit and f[1] != "-":
                out["__static_initialization_and_destruction_0"] = f[1]
    return out


def double_words(text):
    return struct.unpack("<II", struct.pack("<d", float(text)))


def cut(path, unit, funcs, g0=False):
    lines = Path(path).read_text(encoding="latin-1").split("\n")
    renamed = static_init_names(unit)
    out = []
    part = 0
    pieces = []
    section = ".text"
    i = 0
    funcs = list(funcs)
    found = set()

    def text_name():
        return ".text" if part == 0 else f".text.lcxx{part}"

    while i < len(lines):
        line = lines[i]
        m = re.match(r"\s*\.ent\s+(\S+)\s*$", line)
        if m and renamed.get(m.group(1), m.group(1)) in funcs:
            cname = m.group(1)
            func = renamed.get(cname, cname)
            found.add(func)
            end = i
            while not re.match(rf"\s*\.end\s+{re.escape(cname)}\s*$", lines[end]):
                end += 1
            region = lines[i:end + 1]
            piece, jtbls, lits = retail_info(unit, func)
            # labels of the cut code
            code_labels = set()
            sec = section
            for l in region:
                s = section_of(l)
                if s is not None:
                    sec = s
                    continue
                lm = re.match(r"(\$L\d+):", l.strip())
                if lm and sec.startswith(".text"):
                    code_labels.add(lm.group(1))
            # the float literals of the cut code (li.s with both halves nonzero) give way to the retail ones
            nlit = 0
            sec = section
            for l in region:
                s = section_of(l)
                if s is not None:
                    sec = s
                    continue
                lm = re.match(r"\s*li\.s\s+\$f\d+,\s*(\S+)$", l)
                if lm and sec.startswith(".text") and not g0:
                    b = float_bits(lm.group(1))
                    if b >> 16 and b & 0xFFFF:
                        nlit += 1
                dm = re.match(r"\s*li\.d\s+\$(f?)\d+,\s*(\S+)$", l)
                if dm and sec.startswith(".text") and (dm.group(1) or not g0) and double_words(dm.group(2))[0]:
                    sys.exit(f"asm_keep: {func}: li.d with a literal (.lit8) in the cut code is not handled")
            if lits:
                n = (lits[-1] - lits[0]) // 4 + 1
                if n != len(lits):
                    print(f"asm_keep: {func}: retail .lit4 references aren't contiguous ({len(lits)} of {n})",
                          file=sys.stderr)
                words = retail_words(lits[0], n)
                out.append("\t.section\t.lit4")
                out += [f"\t.word\t{w:#010x}" for w in words]
                if nlit != n:
                    print(f"asm_keep: {func}: {nlit} compiled .lit4 literals, retail has {n}", file=sys.stderr)
            elif nlit:
                print(f"asm_keep: {func}: {nlit} compiled .lit4 literals, retail has none", file=sys.stderr)
            # keep the region's data, with its jump tables replaced by retail's
            case_labels = set()
            sec = section
            tables = 0
            j = 0
            while j < len(region):
                l = region[j]
                s = section_of(l)
                if s is not None:
                    sec = s
                    if not s.startswith(".text"):
                        out.append(l)
                    j += 1
                    continue
                if sec.startswith(".text"):
                    # -G0: an li.d whose low word isn't zero puts its double in .rdata, 8-aligned, where the
                    # assembler is (EE GCC's gas, M_LI_D); the asm loads retail's copy at the same place
                    dm = re.match(r"\s*li\.d\s+\$\d+,\s*(\S+)$", l)
                    if dm and g0 and double_words(dm.group(1))[0]:
                        lo_w, hi_w = double_words(dm.group(1))
                        out += ["\t.rdata", "\t.align\t3", f"\t.word\t{lo_w:#010x}", f"\t.word\t{hi_w:#010x}"]
                    j += 1
                    continue
                lm = re.match(r"(\$L\d+):$", l.strip())
                k = j + 1
                words = []
                while lm and k < len(region):
                    wm = re.match(r"\s*\.word\s+(\$L\d+)\s*$", region[k])
                    if not wm or wm.group(1) not in code_labels:
                        break
                    words.append(wm.group(1))
                    k += 1
                if lm and words:
                    if tables >= len(jtbls):
                        sys.exit(f"asm_keep: {func}: more jump tables in the C++ than in retail ({len(jtbls)})")
                    name = jtbls[tables]
                    rw = find_jtbl(unit, name)
                    if len(rw) < len(words) or any(w not in ("0x00000000", "0") for w in rw[len(words):]):
                        sys.exit(f"asm_keep: {func}: jump table {name} has {len(rw)} words, the C++ one "
                                 f"{len(words)}")
                    out.append(l)
                    out.append(f"\t.globl\t{name}")
                    out.append(f"{name}:")
                    # the case labels as global names the piece defines (EE GCC's assembler keeps a `.L` name
                    # local, so a reference to the piece's `.L` label wouldn't resolve)
                    for w in rw[:len(words)]:
                        if w.startswith(".L"):
                            case_labels.add(w)
                    out += [f"\t.word\t{'lcxx' + w if w.startswith('.L') else w}" for w in rw[:len(words)]]
                    tables += 1
                    j = k
                    continue
                out.append(l)
                j += 1
            if tables != len(jtbls):
                sys.exit(f"asm_keep: {func}: {tables} jump tables in the C++, retail has {len(jtbls)}")
            for lab in sorted(case_labels):
                piece, n = re.subn(rf"^(\s*(?:jlabel\s+{re.escape(lab)}|{re.escape(lab)}:)\s*)$", rf"\1\n.globl lcxx{lab}\nlcxx{lab}:", piece,
                                   flags=re.M)
                if n != 1:
                    sys.exit(f"asm_keep: {func}: case label {lab} not in the retail asm")
            part += 1
            pieces.append(piece)
            out.append(f"\t.section\t{text_name()},\"ax\",@progbits")
            section = text_name()
            i = end + 1
            continue
        s = section_of(line)
        if s is not None:
            if s == ".text" and part:
                line = f"\t.section\t{text_name()},\"ax\",@progbits"
                s = text_name()
            section = s
        out.append(line)
        i += 1
    # the stubs call a kept static initialiser by its retail name (scripts/rename_static_init.py expects that)
    for cname, rname in renamed.items():
        if rname in found:
            out = [re.sub(rf"\b{re.escape(cname)}\b", rname, l) for l in out]
    missing = [f for f in funcs if f not in found]
    if missing:
        sys.exit(f"asm_keep: not in the compiler output: {', '.join(missing)}")
    Path(path).write_text("\n".join(out), encoding="latin-1")
    for n, piece in enumerate(pieces, 1):
        Path(f"{path}.keep{n}.s").write_text(piece, encoding="latin-1")
    Path(f"{path}.keep").write_text(f"{len(pieces)}\n")


def merge(path, out, inputs):
    n = int(Path(f"{path}.keep").read_text())
    main = inputs[0]
    parts = [f"{main}(.text)"]
    for k in range(1, n + 1):
        piece = f"{path}.keep{k}.s"
        obj = f"{path}.keep{k}.o"
        subprocess.run([f"{CROSS}as", "-no-pad-sections", "-EL", "-march=5900", "-mabi=eabi", "-Iinclude", piece,
                        "-o", obj], check=True)
        subprocess.run([f"{CROSS}strip", obj, "-N", "dummy-symbol-name"], check=True)
        parts.append(f"{obj}(.text.keep)")
        parts.append(f"{main}(.text.lcxx{k})")
        inputs = inputs + [obj]
    # empty 16-aligned sections of the other inputs (the pieces' .data/.bss, split_sdata's .text/.data/.bss) would
    # pad the end of the main object's sections of the same name
    for obj in inputs[1:]:
        heads = subprocess.run([f"{CROSS}objdump", "-h", obj], capture_output=True, text=True, check=True).stdout
        empty = [m.group(1) for m in re.finditer(r"^\s*\d+\s+(\.(?:text|data|bss|rodata|sdata|sbss))\s+0+\s", heads,
                                                 re.M)]
        if empty:
            subprocess.run([f"{CROSS}objcopy"] + [a for e in empty for a in ("-R", e)] + [obj], check=True)
    script = f"{path}.keep.ld"
    # the pieces' own (empty, 16-aligned) .text would join the output .text as an orphan and pad its end
    empty = " ".join(f"{path}.keep{k}.o(.text)" for k in range(1, n + 1))
    Path(script).write_text("SECTIONS\n{\n  .text : { " + " ".join(parts) + " }\n  /DISCARD/ : { " + empty
                            + " }\n}\n")
    subprocess.run([f"{CROSS}ld", "-EL", "-r", "-T", script] + inputs + ["-o", out], check=True)


def main():
    if len(sys.argv) >= 5 and sys.argv[1] == "cut":
        cut(sys.argv[2], sys.argv[3], sys.argv[4].split(","), g0="--g0" in sys.argv[5:])
    elif len(sys.argv) >= 5 and sys.argv[1] == "merge":
        merge(sys.argv[2], sys.argv[3], sys.argv[4:])
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
