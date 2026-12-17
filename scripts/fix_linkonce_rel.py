#!/usr/bin/env python3
"""Copies a compiled object for the full link, correcting the addends of relocations against local labels in
.gnu.linkonce sections (docs/notes/unit_link.md, "Jump tables of inline copies").

EE GCC's assembler reduces a relocation against a local label (`$L12`) to one against the section symbol, with the
label's offset as the addend, except when the label is in a .gnu.linkonce section: there the relocation keeps the
label as its symbol, yet the addend it stores in the instruction or word is still the label's offset. ld adds the
symbol's value to that, so the switch table of an out-of-line inline copy (`.word $L660` in
.gnu.linkonce.r.<function>) points twice as far into the function as it should. This subtracts the label's value
from the stored addend of every such relocation, so ld computes the label's address.

    python3 scripts/fix_linkonce_rel.py <in.o> <out.o>      write the corrected copy
    python3 scripts/fix_linkonce_rel.py --scan <obj> ...     count the affected relocations, change nothing
"""
import struct, sys

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

R_MIPS_32, R_MIPS_HI16, R_MIPS_LO16 = 2, 5, 6


def sext16(v):
    return v - 0x10000 if v & 0x8000 else v


def fixes(path):
    """[(file offset, old word, new word)] and the relocation types left alone, for one object."""
    out, other = [], []
    with open(path, "rb") as fh:
        elf = ELFFile(fh)
        secs = [elf.get_section(i) for i in range(elf.num_sections())]
        syms = list(elf.get_section_by_name(".symtab").iter_symbols())
        data = {}

        def word(sec, off):
            if sec not in data:
                data[sec] = secs[sec].data()
            return struct.unpack_from("<I", data[sec], off)[0]

        for rs in secs:
            if not isinstance(rs, RelocationSection) or rs["sh_type"] != "SHT_REL":
                continue
            target = rs["sh_info"]
            base = secs[target]["sh_offset"]
            rels = list(rs.iter_relocations())
            for i, r in enumerate(rels):
                sym = syms[r["r_info_sym"]]
                shndx = sym["st_shndx"]
                if (sym["st_info"]["bind"] != "STB_LOCAL" or sym["st_info"]["type"] == "STT_SECTION"
                        or not isinstance(shndx, int) or not secs[shndx].name.startswith(".gnu.linkonce.")
                        or not sym["st_value"]):
                    continue
                value, typ, off = sym["st_value"], r["r_info_type"], r["r_offset"]
                if typ == R_MIPS_32:
                    w = word(target, off)
                    out.append((base + off, w, (w - value) & 0xFFFFFFFF))
                elif typ == R_MIPS_HI16:
                    # the addend is split over the %hi and the %lo relocations of the same symbol that follow it
                    los = []
                    for r2 in rels[i + 1:]:
                        if r2["r_info_sym"] == r["r_info_sym"] and r2["r_info_type"] == R_MIPS_LO16:
                            los.append(r2)
                            break
                    if not los:
                        other.append((path, secs[target].name, off, typ, sym.name))
                        continue
                    hi = word(target, off)
                    lo = word(target, los[0]["r_offset"])
                    add = ((hi & 0xFFFF) << 16) + sext16(lo & 0xFFFF) - value
                    out.append((base + off, hi, (hi & 0xFFFF0000) | (((add + 0x8000) >> 16) & 0xFFFF)))
                elif typ == R_MIPS_LO16:
                    lo = word(target, off)
                    out.append((base + off, lo, (lo & 0xFFFF0000) | ((lo - value) & 0xFFFF)))
                else:
                    other.append((path, secs[target].name, off, typ, sym.name))
    return out, other


def main():
    if sys.argv[1] == "--scan":
        for path in sys.argv[2:]:
            out, other = fixes(path)
            if out or other:
                print(f"{path}: {len(out)} addends corrected, {len(other)} other relocations " +
                      " ".join(f"{s}+0x{o:X}:type{t}:{n}" for _p, s, o, t, n in other[:4]))
        return
    src, dst = sys.argv[1], sys.argv[2]
    out, other = fixes(src)
    if other:
        sys.exit(f"{src}: relocation against a local label in a .gnu.linkonce section that isn't corrected: "
                 + ", ".join(f"{s}+0x{o:X} type {t} {n}" for _p, s, o, t, n in other))
    blob = bytearray(open(src, "rb").read())
    for pos, _old, new in out:
        struct.pack_into("<I", blob, pos, new)
    with open(dst, "wb") as fh:
        fh.write(blob)


if __name__ == "__main__":
    main()
