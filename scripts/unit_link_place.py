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
  linked_cxx_symbols.txt), else from retail's code references, else from the one place retail holds its contents;
  the bytes stay those of the unit that holds them. Switch tables of inline copies (.gnu.linkonce.r.<function>)
  likewise, from the code references.
- an inline unit's (src/inline/) .gnu.linkonce.t copies of inlines its INCLUDE_ASM lines don't name: retail has
  them in another unit, at the function's address in the link.

    python3 scripts/unit_link_place.py <unit> [...]     print the lines for these units
    python3 scripts/unit_link_place.py                  every unit with such a section
    option --write: merge the lines that were found into config/linked_cxx_sections.txt
    option --sdata-items: a unit with no sdata entry whose small data retail has in several places gets one line
           per item (`.sdata.0x<offset>`, see scripts/split_sdata.py)
    option --rodata-items: .rodata items (jump tables) that retail's code finds outside the unit's own .rodata
           range get one line each (`.rodata.0x<offset>`)

Run after a dual build (`python3 configure.py -a && ninja`). Problems (no reference, references that disagree,
a vtable with no known address) go to stderr. A unit with several common symbols (uninitialised C globals) gets a
line `<unit> =<symbol> <address>` for each, which the linker script assigns outright.
"""
import collections, json, os, re, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import data_reloc_check as D
import unit_link_check as C

ROOT = D.ROOT
TABLE = os.path.join(ROOT, "config", "linked_cxx_sections.txt")
FILE_DELTA = 0x00100000 - 0x1000
GP = 0x004A30F0
BSS = (".sbss", ".bss")
offsets = collections.defaultdict(set)     # section -> offsets the code references (from section_bases)


def asm_kept(unit):
    """The unit's functions the link copy keeps as retail asm (config/linked_asm_funcs.txt, scripts/asm_keep.py):
    their compiled code isn't linked, so its references say nothing."""
    path = os.path.join(ROOT, "config", "linked_asm_funcs.txt")
    if not os.path.exists(path):
        return set()
    return {f[1] for f in (l.split("#")[0].split() for l in open(path)) if len(f) == 2 and f[0] == unit}


def section_bases(unit, tobj, cobj, linked):
    """{section: Counter(base address)} for the unit's .sbss/.bss, and COMMON symbol names."""
    bases = collections.defaultdict(collections.Counter)
    kept = asm_kept(unit)
    offsets.clear()
    item_refs.clear()
    common = [s.name for s in cobj.syms if s["st_shndx"] in ("SHN_COMMON", "SHN_MIPS_SCOMMON")]
    for name, (tsec, toff, tsize) in tobj.funcs.items():
        if name not in cobj.funcs or name in kept or not tobj.secname(tsec).startswith(".text"):
            continue
        csec, coff, csize = cobj.funcs[name]
        if not tsize or not csize or not (tsize == csize or tsize - csize == 4):
            continue
        trefs = tobj.refs(tsec, toff, csize)
        crefs = cobj.refs(csec, coff, csize)
        for o, (sym, add, typ) in crefs.items():
            shndx = sym["st_shndx"]
            if typ == D.R_MIPS_26 and isinstance(shndx, int) and cobj.secname(shndx).startswith(".gnu.linkonce.t.") \
                    and o in trefs and trefs[o][0].name:
                # a call of an inline copy: retail's call goes to its address
                addrs = linked.lookup(trefs[o][0].name)
                if len(addrs) == 1:
                    off = sym["st_value"] if sym["st_info"]["type"] != "STT_SECTION" else add
                    bases[cobj.secname(shndx)][next(iter(addrs)) - off] += 1
                continue
            if not isinstance(shndx, int) or typ == D.R_MIPS_HI16 or not (
                    cobj.secname(shndx) in BSS + (".lit4", ".sdata", ".rodata")
                    or cobj.secname(shndx).startswith((".gnu.linkonce.d.", ".gnu.linkonce.r."))):
                continue
            if typ not in (D.R_MIPS_LO16, D.R_MIPS_GPREL16, D.R_MIPS_LITERAL, D.R_MIPS_32):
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
            offsets[cobj.secname(shndx)].add(off)
            if cobj.secname(shndx) in (".sdata", ".rodata"):
                item_refs[cobj.secname(shndx)][off].add(ta)
    return bases, common


def include_asm_names(unit):
    """The function names of a unit's INCLUDE_ASM / INCLUDE_ASM_FILE lines (as configure.py reads them)."""
    for ext in (".cpp", ".c"):
        src = os.path.join(ROOT, "src", unit + ext)
        if os.path.exists(src):
            body = open(src, encoding="utf-8", errors="replace").read()
            return [m.group(2) or m.group(1) for m in re.finditer(
                r'^INCLUDE_ASM(?:_FILE)?\(\s*"[^"]*"\s*,\s*([^,)\s]+)\s*(?:,\s*([^,)\s]+)\s*)?\)', body, re.M)]
    return []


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


def sdata_items(cobj, idx, retail, name=".sdata", own=None):
    """Small data that retail has in several places: one line per item (`.sdata.0x<offset>`, the section
    scripts/split_sdata.py moves it to in the link copy), each where retail's code finds it. Items start at the
    section's symbols and at the offsets the code refers to; every reference into an item must give the same base
    and retail must hold the item's bytes there (relocated words aside). Returns (lines, problem)."""
    data = cobj.data[idx]
    symstarts = {y["st_value"] for y in cobj.syms if y["st_shndx"] == idx and y["st_info"]["type"] != "STT_SECTION"}
    starts = {0} | symstarts
    refs = item_refs[name]
    # a reference into the middle of a string (its tail, shared as a shorter string) isn't an item: EE GCC aligns
    # every small-data and read-only item to 4 at least
    starts |= {o for o in refs if 0 <= o < len(data) and o % 4 == 0}
    starts = sorted(starts)
    reloc = {r["r_offset"] + i for r in cobj.relocs.get(idx, []) for i in range(4)}
    lines = []
    lead = []
    symsize = {y["st_value"]: y["st_size"] for y in cobj.syms if y["st_shndx"] == idx and y["st_info"]["type"] != "STT_SECTION"}
    # where the item would be in the unit's own range if it stays: the items that stay are laid out from the range's
    # start (string literals 8-aligned, variables 4-aligned), so an item retail keeps a copy of at that place stays
    # too, even when the code refers to another copy (fe/fememcard's "on": its code uses fe's shared one, retail's
    # range still holds the unit's own between "off" and cFEPopupConfirm::mUsePreFE)
    cursor = min(a for a, _n in own) if own else None
    for k, start in enumerate(starts):
        end = starts[k + 1] if k + 1 < len(starts) else len(data)
        bases = {ta - (o - start) for o, tas in refs.items() if start <= o < end for ta in tas}
        if own is not None:
            literal = start not in symstarts
            size = len(data[start:end].split(b"\0")[0]) + 1 if literal else (symsize.get(start) or end - start)
            here = (cursor + (7 if literal else 3)) & ~(7 if literal else 3) if cursor is not None else None
            stays = here is not None and name == ".sdata" and all(data[start + i] == retail[here - FILE_DELTA + i]
                                             for i in range(size) if start + i not in reloc)
            if not bases and name == ".sdata" and literal and data[start:end].strip(b"\0"):
                # an unreferenced string literal with no symbol: it leaves the unit's range (see same_bytes)
                at = same_bytes(data[start:end], retail) if not stays else None
                if at is not None:
                    lines.append((f"{name}.{start:#x}", at, end - start, at, start))
                elif here is not None:
                    cursor = here + size
                continue
            # only the items retail has outside the unit's own range move (the others stay in the section)
            if len(bases) != 1 or any(a <= next(iter(bases)) < a + n for a, n in own) or stays:
                if cursor is not None:
                    cursor = (next(iter(bases)) if len(bases) == 1 and not stays else here) + size
                continue
        elif not bases:
            # unreferenced (a header-inline literal the unit's code doesn't use): it follows the item before it
            # (the first one goes right before the next placed item); the section is unloaded, nothing addresses it
            if lines:
                sec, at0, size, b0, s0 = lines[-1]
                lines[-1] = (sec, at0, size + end - start, b0, s0)
            else:
                lead.append((start, end))
            continue
        elif len(bases) != 1:
            return [], f"{name} item at {start:#x}: {len(bases)} bases from the references"
        base = next(iter(bases))
        at = retail[base - FILE_DELTA:base - FILE_DELTA + end - start]
        # trailing alignment padding of the item isn't compared
        if any(data[start + i] != at[i] for i in range(end - start) if start + i not in reloc and data[start + i:end].strip(b"\0")):
            return [], f"{name} item at {start:#x}: retail's bytes at 0x{base:08X} differ"
        if lead and not lines:
            first = lead[0][0]
            lines.append((f"{name}.{first:#x}", base - (start - first), start - first, base - (start - first), first))
        lines.append((f"{name}.{start:#x}", base, end - start, base, start))
    if lead and not lines:
        # nothing referenced at all: only unreferenced string literals with no symbol can still go somewhere
        for start, end in lead:
            at = same_bytes(data[start:end], retail) if name == ".sdata" and start not in symstarts else None
            if at is None:
                return [], f"{name}: no item is referenced"
            lines.append((f"{name}.{start:#x}", at, end - start, at, start))
    return [line[:3] for line in lines], None


def same_bytes(item, retail):
    """Where retail's small data holds the bytes of an unreferenced string literal with no symbol, a header
    inline's that the unit's code doesn't use (fe/ovstates.h's " ": retail's fe unity units hold it twice for all of
    fe). EE GCC 2.95 emits the literals of every inline body it parses; retail's units don't have these. Nothing
    addresses the item and its section is unloaded (INFO), so it only has to go somewhere outside the unit's range.
    REVISIT with the header-literal problem (docs/notes/unit_link.md)."""
    lit = item.rstrip(b"\0") + b"\0"
    lo, hi = GP - 0x8000 - FILE_DELTA, GP + 0x8000 - FILE_DELTA
    at = retail.find(lit, lo, hi)
    while at >= 0 and (at % 4 or retail[at - 1:at] != b"\0"):
        at = retail.find(lit, at + 1, hi)
    return at + FILE_DELTA if at >= 0 else None


# section (.sdata, .rodata) -> offset -> retail addresses the code's references give
item_refs = collections.defaultdict(lambda: collections.defaultdict(set))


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
        owned = set(include_asm_names(unit)) if unit.startswith("inline/") else None
        own = [(a + FILE_DELTA, n) for sec in (".rodata", ".data") for a, n, _d in ranges.get(unit, {}).get(sec, [])]
        for s in cobj.secs:
            m = re.match(r"\.gnu\.linkonce\.([trd])\.(.+)$", s.name)
            if not m or not s["sh_size"]:
                continue
            kind, name = m.groups()
            idx = cobj.secs.index(s)
            if kind == "t":
                # an inline unit's copy of an inline that retail has elsewhere: its address in the link
                if owned is None or name in owned:
                    continue
                addrs = linked.lookup(name)
                if len(addrs) != 1 and len(bases.get(s.name, ())) == 1:
                    addrs = set(bases[s.name])                  # where retail's calls go
                if len(addrs) == 1:
                    found.append((unit, s.name, next(iter(addrs)), s["sh_size"]))
                elif args:
                    problems.append((unit, f"{s.name}: {len(addrs)} addresses in the link"))
                continue
            if not any(y.name == name and y["st_shndx"] == idx for y in cobj.syms):
                # the switch table of an inline copy: where retail's code refers to it
                if len(bases.get(s.name, ())) == 1:
                    addr = next(iter(bases[s.name]))
                    if not any(a <= addr < a + n for a, n in own):
                        found.append((unit, s.name, addr, s["sh_size"]))
                elif args:
                    problems.append((unit, f"{s.name}: no single reference from retail code"))
                continue
            addr = linked.files.get(name)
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
            if not any(a <= addr < a + n for a, n in own):
                found.append((unit, s.name, addr, s["sh_size"]))
        # float literals of a unit with no lit4 entry: where retail's code finds them, if the bytes are the same
        lit4 = [s for s in cobj.secs if s.name == ".lit4" and s["sh_size"]]
        if lit4 and not ranges.get(unit, {}).get(".lit4"):
            b = bases.get(".lit4")
            data = cobj.data[cobj.secs.index(lit4[0])]
            if b and len(b) == 1:
                base = next(iter(b))
                if all(data[o:o + 4] == retail[base + o - FILE_DELTA:base + o - FILE_DELTA + 4] for o in offsets[".lit4"]):
                    found.append((unit, ".lit4", base, lit4[0]["sh_size"]))
                elif args:
                    problems.append((unit, ".lit4: retail's literals at the referenced address differ"))
            elif args:
                problems.append((unit, f".lit4 with no lit4 entry: {len(b or ())} bases from the references"))
        # small data of a unit with no sdata entry (header-inline string literals such as " ", or globals that retail
        # has in an unnamed sdata entry: the link copy makes splat's labels local): where retail's code finds it, if
        # retail has the same bytes there (relocated words aside)
        sdata = [s for s in cobj.secs if s.name == ".sdata" and s["sh_size"]]
        if sdata and not ranges.get(unit, {}).get(".sdata"):
            idx = cobj.secs.index(sdata[0])
            b = bases.get(".sdata")
            data = cobj.data[idx]
            reloc = {r["r_offset"] + i for r in cobj.relocs.get(idx, []) for i in range(4)}
            whole = False
            if b and len(b) == 1:
                base = next(iter(b))
                at = retail[base - FILE_DELTA:base - FILE_DELTA + len(data)]
                whole = all(data[i] == at[i] for i in range(len(data)) if i not in reloc)
                if whole:
                    found.append((unit, ".sdata", base, sdata[0]["sh_size"]))
                elif args and "--sdata-items" not in sys.argv:
                    problems.append((unit, ".sdata: retail's bytes at the referenced address differ"))
            if whole:
                pass
            elif b and "--sdata-items" in sys.argv:
                # (also when one base doesn't hold the whole section: an unreferenced header literal leads it,
                # main/gamestate's " " before its "hud")
                lines, why = sdata_items(cobj, idx, retail)
                found.extend((unit, sec, addr, size) for sec, addr, size in lines)
                if why:
                    problems.append((unit, why))
            elif args:
                problems.append((unit, f".sdata with no sdata entry: {len(b or ())} bases from the references"))
        # small data of a unit with an sdata entry, of which retail has some items elsewhere (a string another unit
        # uses too, which retail keeps once: mem/memclass and memlink's "%s HIGH")
        if sdata and ranges.get(unit, {}).get(".sdata") and "--sdata-items" in sys.argv:
            own_sd = [(a + FILE_DELTA, n) for a, n, _d in ranges[unit][".sdata"]]
            lines, why = sdata_items(cobj, cobj.secs.index(sdata[0]), retail, ".sdata", own_sd)
            found.extend((unit, sec, addr, size) for sec, addr, size in lines)
        # jump tables retail has in another unit's range (the ai/control units' in ai/player's): one line per item
        rod = [s for s in cobj.secs if s.name == ".rodata" and s["sh_size"]]
        if rod and "--rodata-items" in sys.argv:
            own_ro = [(a + FILE_DELTA, n) for a, n, _d in ranges.get(unit, {}).get(".rodata", [])]
            lines, why = sdata_items(cobj, cobj.secs.index(rod[0]), retail, ".rodata", own_ro)
            found.extend((unit, sec, addr, size) for sec, addr, size in lines)
            if why:
                problems.append((unit, why))
        if not sizes and not has_common:
            cobj.fh.close()
            tobj.fh.close()
            continue
        # A common symbol (an uninitialised definition, cChaseCameraController::persistentPlayerChoiceType) has no
        # section in the object; ld's input section `.scommon` (small) or `COMMON` names the object's commons. With
        # one of a kind, its retail address in the symbol files is the place.
        kinds = collections.defaultdict(list)
        for s in cobj.syms:
            if s["st_shndx"] in ("SHN_COMMON", "SHN_MIPS_SCOMMON"):
                kinds[".scommon" if s["st_shndx"] == "SHN_MIPS_SCOMMON" else "COMMON"].append(s)
        # With several (C globals retail has in its common area, in ld's hash order and among other units' commons:
        # rpc-e's _Rpc_bDoneWait..), each gets a line `=<symbol>` with its address, which the linker script assigns
        # outright: references to a common go through its symbol, and bss holds no bytes, so only the address counts.
        for kind, syms in kinds.items():
            addrs = linked.lookup(syms[0].name) if len(syms) == 1 else set()
            if len(addrs) == 1:
                found.append((unit, kind, next(iter(addrs)), syms[0]["st_size"]))
                continue
            for y in syms:
                addrs = linked.lookup(y.name)
                if len(addrs) == 1:
                    found.append((unit, "=" + y.name, next(iter(addrs)), y["st_size"]))
                else:
                    problems.append((unit, f"{kind} symbol {y.name}: {len(addrs)} addresses in the link"))
        for sec, size in sorted(sizes.items()):
            b = bases.get(sec)
            if not b:
                # no comparable function refers to it: the addresses its global symbols have in the link (the symbol
                # files, or the label a splat data file gives a variable retail has in the loaded image), if they
                # agree on one base (render/vifpacket's sTextureState::s_defaultTextureState and gVu0Patch)
                idx = cobj.secs.index(next(s for s in cobj.secs if s.name == sec))
                b = collections.Counter()
                for y in cobj.syms:
                    if y["st_shndx"] == idx and y["st_info"]["bind"] == "STB_GLOBAL":
                        addrs = linked.lookup(y.name)
                        if len(addrs) == 1:
                            b[next(iter(addrs)) - y["st_value"]] += 1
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
