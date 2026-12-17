#!/usr/bin/env python3
"""Fixed retail addresses of compiled sections, for config/linked_cxx_sections.txt (docs/notes/unit_link.md).

configure.py (place_linked_cxx_sections) gives each line of that table a NOLOAD output section at its address. Two
kinds of section go there:

- .sbss/.bss: the binary holds no bss, only the code that addresses it, so a compiled unit's own uninitialised
  globals and statics go to the address retail's code uses. Every relocation of a Matching function that points
  into the compiled .sbss/.bss is paired with the same instruction of the retail asm object, whose operand gives the
  retail address; the section's base is that address minus the offset. All references of a section must agree.
- .gnu.linkonce.r/d vtables that retail has in another unit's data (the class's key function or `#pragma
  implementation` is there): the symbol's retail address comes from the symbol files (symbol_addrs.txt,
  linked_cxx_symbols.txt); the bytes stay those of the unit that holds them.

    python3 scripts/unit_link_place.py <unit> [...]     print the lines for these units
    python3 scripts/unit_link_place.py                  every unit with such a section
    option --write: merge the lines that were found into config/linked_cxx_sections.txt

Run after a dual build (`python3 configure.py -a && ninja`). Problems (no reference, references that disagree,
COMMON symbols, a vtable with no known address) go to stderr.
"""
import collections, json, os, re, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import data_reloc_check as D
import unit_link_check as C

ROOT = D.ROOT
TABLE = os.path.join(ROOT, "config", "linked_cxx_sections.txt")
FILE_DELTA = 0x00100000 - 0x1000
BSS = (".sbss", ".bss")


def section_bases(unit, tobj, cobj, linked):
    """{section: Counter(base address)} for the unit's .sbss/.bss, and COMMON symbol names."""
    bases = collections.defaultdict(collections.Counter)
    common = [s.name for s in cobj.syms if s["st_shndx"] in ("SHN_COMMON", "SHN_MIPS_SCOMMON")]
    for name, (tsec, toff, tsize) in tobj.funcs.items():
        if name not in cobj.funcs or not tobj.secname(tsec).startswith(".text"):
            continue
        csec, coff, csize = cobj.funcs[name]
        if not tsize or not csize or not (tsize == csize or tsize - csize == 4):
            continue
        trefs = tobj.refs(tsec, toff, csize)
        crefs = cobj.refs(csec, coff, csize)
        for o, (sym, add, typ) in crefs.items():
            shndx = sym["st_shndx"]
            if not isinstance(shndx, int) or typ == D.R_MIPS_HI16 or not (
                    cobj.secname(shndx) in BSS or cobj.secname(shndx).startswith((".gnu.linkonce.d.", ".gnu.linkonce.r."))):
                continue
            if typ not in (D.R_MIPS_LO16, D.R_MIPS_GPREL16, D.R_MIPS_32):
                continue
            off = add + (sym["st_value"] if sym["st_info"]["type"] != "STT_SECTION" else 0)
            ins = tobj.word(tsec, toff + o)
            if o in trefs:
                addrs = linked.lookup(trefs[o][0].name) if trefs[o][0].name else set()
                if len(addrs) != 1:
                    continue
                ta = next(iter(addrs)) + (trefs[o][1] if trefs[o][2] != D.R_MIPS_26 else 0)
                if trefs[o][0]["st_info"]["type"] == "STT_SECTION":
                    continue
            else:
                ta = D.gp_operand(ins)
                if ta is None:
                    continue
            # ldl/sdl, lwl/swl address the high byte of the unaligned unit in both objects
            bases[cobj.secname(shndx)][ta - off] += 1
    return bases, common


def find_in_retail(cobj, idx, linked, retail):
    """Addresses where retail holds the contents of a compiled data section (a vtable): its bytes, with each
    relocated word resolved through the link; a word whose symbol has no single address matches anything."""
    data = cobj.data[idx]
    words = {}
    for r in cobj.relocs.get(idx, []):
        sym = cobj.syms[r["r_info_sym"]]
        if r["r_info_type"] != D.R_MIPS_32 or r["r_offset"] % 4:
            return []
        addrs = linked.lookup(sym.name) if sym.name and sym["st_info"]["type"] != "STT_SECTION" else set()
        add = struct.unpack_from("<I", data, r["r_offset"])[0]
        words[r["r_offset"]] = struct.pack("<I", (next(iter(addrs)) + add) & 0xFFFFFFFF) if len(addrs) == 1 else None
    pattern = b""
    for off in range(0, len(data) - len(data) % 4, 4):
        if off in words:
            pattern += b"(?s:.{4})" if words[off] is None else re.escape(words[off])
        else:
            pattern += re.escape(data[off:off + 4])
    if not data or not any(w for w in words.values()):
        return []
    return [m.start() + FILE_DELTA for m in re.finditer(pattern, retail) if (m.start() + FILE_DELTA) % 4 == 0]


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    os.chdir(ROOT)
    units = {u["name"]: u for u in json.load(open("objdiff.json"))["units"]}
    linked = D.Linked()
    names = args or sorted(units)
    found, problems = [], []
    ranges = C.yaml_ranges()
    retail = open(D.RETAIL, "rb").read()
    for unit in names:
        u = units.get(unit)
        if not u or not u.get("target_path") or not u.get("base_path") or not os.path.exists(u["base_path"]):
            if args:
                problems.append((unit, "no compiled object"))
            continue
        cobj = D.Obj(u["base_path"])
        sizes = {s.name: s["sh_size"] for s in cobj.secs if s.name in BSS and s["sh_size"]}
        has_common = any(s["st_shndx"] in ("SHN_COMMON", "SHN_MIPS_SCOMMON") for s in cobj.syms)
        tobj = D.Obj(u["target_path"])
        bases, common = section_bases(unit, tobj, cobj, linked)
        for s in cobj.secs:
            m = re.match(r"\.gnu\.linkonce\.[rd]\.(.+)$", s.name)
            if not m or not s["sh_size"]:
                continue
            idx = cobj.secs.index(s)
            if not any(y.name == m.group(1) and y["st_shndx"] == idx for y in cobj.syms):
                continue        # not a vtable or other data object of that name (a switch table of an inline copy)
            addr = linked.files.get(m.group(1))
            if addr is None and len(bases.get(s.name, ())) == 1:
                addr = next(iter(bases[s.name]))            # where retail's code refers to it
            if addr is None:
                hits = find_in_retail(cobj, idx, linked, retail)
                if len(hits) == 1:
                    addr = hits[0]
                else:
                    if args:
                        problems.append((unit, f"{s.name}: no retail address in the symbol files, "
                                               f"{len(hits)} places in retail with its contents"))
                    continue
            own = [(a + FILE_DELTA, n) for sec in (".rodata", ".data") for a, n, _d in ranges.get(unit, {}).get(sec, [])]
            if not any(a <= addr < a + n for a, n in own):
                found.append((unit, s.name, addr, s["sh_size"]))
        if not sizes and not has_common:
            cobj.fh.close()
            tobj.fh.close()
            continue
        if common:
            problems.append((unit, "COMMON symbols: " + " ".join(common[:5])))
        for sec, size in sorted(sizes.items()):
            b = bases.get(sec)
            if not b:
                problems.append((unit, f"{sec} (0x{size:X} bytes): no reference from a comparable function"))
            elif len(b) > 1:
                problems.append((unit, f"{sec}: references disagree: " +
                                 ", ".join(f"0x{a:08X} x{n}" for a, n in b.most_common(4))))
            else:
                found.append((unit, sec, next(iter(b)), size))
        tobj.fh.close()
        cobj.fh.close()
    for unit, sec, base, size in found:
        print(f"{unit} {sec} 0x{base:08X}  # 0x{size:X} bytes")
    for unit, why in problems:
        print(f"PROBLEM {unit}: {why}", file=sys.stderr)
    if "--write" in sys.argv:
        table = {}
        if os.path.exists(TABLE):
            for line in open(TABLE):
                f = line.split("#")[0].split()
                if len(f) == 3:
                    table[(f[0], f[1])] = line.rstrip("\n")
        for unit, sec, base, size in found:
            table[(unit, sec)] = f"{unit} {sec} 0x{base:08X}"
        head = ("# Fixed retail addresses of sections of units in config/linked_cxx.txt: unit, input section, address.\n"
                "# The linker script gives each a NOLOAD output section there (.sbss/.bss, and vtables whose bytes are\n"
                "# in another unit's data). scripts/unit_link_place.py finds them; docs/notes/unit_link.md.\n")
        with open(TABLE, "w") as fh:
            fh.write(head + "".join(table[k] + "\n" for k in sorted(table)))


if __name__ == "__main__":
    main()
