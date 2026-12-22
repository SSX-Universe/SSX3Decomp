#!/usr/bin/env python3
"""Whole-build data-reference check: does every matching function refer to the same addresses as retail?

check_func.py (and objdiff's score) compare instructions but not the names of the data their relocations point
at, so a function can be `Matching` while it loads the wrong global (`cGraphicsMan::TheGraphicsMan` where retail
loads `GrMan`). The full link only notices when the unit links its compiled object (config/linked_cxx.txt).
This script resolves every relocation of the compiled object (obj/current) and of the retail asm object
(obj/target) to an address and compares them instruction by instruction:

- global and named symbols resolve through the linked ELF (out/SLUS_207.72.elf, which has every symbol of the
  link: asm labels, the C++ data the INCLUDE_ASM build defines, splat's undefined_syms, config/*symbols*.txt);
  `D_XXXXXXXX`/`func_XXXXXXXX`/`jtbl_XXXXXXXX` also resolve from the name itself;
- a section-relative reference (string literal, jump table, `.lit4` constant, static) resolves through the
  link map when the object is linked (the target object, or a unit in config/linked_cxx.txt); otherwise the
  compiled bytes at the reference are compared with the retail bytes at the retail address (words with a
  relocation are resolved and compared as addresses);
- a `.text` reference (call to a static function, `&function`) resolves through the function that holds it;
- retail `$gp`-relative operands without a relocation resolve as `_gp` + offset.

A function is checked when its instructions are identical to retail outside the relocated fields (that is
what `Matching` means to check_func, plus the alignment nop it ignores). Others are counted as skipped.

    python3 scripts/data_reloc_check.py                 every unit in objdiff.json
    python3 scripts/data_reloc_check.py <unit> [...]    only these units (e.g. intersect/bxtree)
    options: --linked (only units in config/linked_cxx.txt), --tsv <file> (one row per mismatch),
             --verbose (also list the skipped functions and the retail names with no address)

Run after a dual build (`python3 configure.py -a && ninja`). Prints one line per mismatch (unit, function,
instruction offset, ours vs retail) and exits non-zero if there is any. A compiled name the link has no
address for (mostly vtables retail only has as a `D_` label, see config/linked_cxx_symbols.txt) can't be
compared: those are summed per name (`unresolved`) and don't count as mismatches.
"""
import bisect, collections, json, os, re, struct, sys

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LINKED_ELF = os.path.join(ROOT, "out", "SLUS_207.72.elf")
MAP = os.path.join(ROOT, "out", "SLUS_207.72.map")
RETAIL = os.path.join(ROOT, "disc", "SLUS_207.72")
LINKED_LIST = os.path.join(ROOT, "config", "linked_cxx.txt")
COPY_NAMES = os.path.join(ROOT, "config", "copy_names.txt")
SYMBOL_FILES = [os.path.join(ROOT, "config", f) for f in (
    "symbol_addrs.txt", "lib_symbol_addrs.txt", "linked_cxx_symbols.txt", "undefined_syms_auto.txt",
    "undefined_funcs_auto.txt")]
SYM_LINE = re.compile(r"^\s*([^\s=;/]+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;")
GP = 0x004A30F0
FILE_DELTA = 0x00100000 - 0x1000

R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16, R_MIPS_LITERAL, R_MIPS_PC16 = 2, 4, 5, 6, 7, 8, 10
DATA_TYPES = (R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16, R_MIPS_LITERAL)
ADDR_NAME = re.compile(r"^(?:D|func|jtbl|lbl|L)_([0-9A-Fa-f]{8})$")
UNALIGNED_LEFT = {0x1A: 7, 0x2C: 7, 0x22: 3, 0x2A: 3}     # ldl, sdl, lwl, swl
# I-type opcodes whose base register + 16-bit offset is an address (loads, stores, addiu/daddiu)
MEM_OPS = {0x09, 0x19, 0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x28, 0x29, 0x2B, 0x31, 0x35, 0x37, 0x39, 0x3D,
           0x3F, 0x1E, 0x1F}


def sext16(v):
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


class Linked:
    """Addresses of the full link: symbols of the linked ELF, section placements of the map."""

    def __init__(self):
        self.names = collections.defaultdict(set)
        with open(LINKED_ELF, "rb") as fh:
            elf = ELFFile(fh)
            local = collections.defaultdict(set)
            for sym in elf.get_section_by_name(".symtab").iter_symbols():
                if sym.name and sym["st_shndx"] != "SHN_UNDEF" and sym["st_info"]["type"] != "STT_SECTION":
                    # a file static of a linked C/C++ object can share the name the asm build gives the retail
                    # variable (netgame/netgamelink's sLinkDestroyState): the global one is retail's
                    (self.names if sym["st_info"]["bind"] != "STB_LOCAL" else local)[sym.name].add(sym["st_value"])
            for name, addrs in local.items():
                if name not in self.names:
                    self.names[name] = addrs
        # names the link only has as PROVIDE for linked units, or that splat resolves itself
        self.files = {}
        for path in SYMBOL_FILES:
            if not os.path.exists(path):
                continue
            for line in open(path, encoding="utf-8", errors="replace"):
                m = SYM_LINE.match(line)
                if m:
                    self.files.setdefault(m.group(1), int(m.group(2), 16))
        self.placement = {}           # (object path, section) -> address
        sec = None
        line_re = re.compile(r"^ (\S+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) (\S+)$")
        head_re = re.compile(r"^ (\S+)$")
        cont_re = re.compile(r"^\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) (\S+)$")
        for line in open(MAP, encoding="utf-8", errors="replace"):
            line = line.rstrip("\n")
            m = line_re.match(line)
            if m:
                if int(m.group(3), 16):
                    self.placement.setdefault((os.path.normpath(m.group(4)), m.group(1)), int(m.group(2), 16))
                sec = None
                continue
            m = head_re.match(line)
            if m:
                sec = m.group(1)
                continue
            m = cont_re.match(line)
            if m and sec:
                if int(m.group(2), 16):
                    self.placement.setdefault((os.path.normpath(m.group(3)), sec), int(m.group(1), 16))
            sec = None

    def lookup(self, name):
        """The set of addresses a symbol name has in the link (empty if none)."""
        if name in self.names:
            return self.names[name]
        if name in self.files:
            return {self.files[name]}
        m = ADDR_NAME.match(name)
        if m:
            return {int(m.group(1), 16)}
        return set()


MIPS_SHN = {0xFF00: "SHN_MIPS_ACOMMON", 0xFF01: "SHN_MIPS_TEXT", 0xFF02: "SHN_MIPS_DATA",
            0xFF03: "SHN_MIPS_SCOMMON", 0xFF04: "SHN_MIPS_SUNDEFINED"}


class Obj:
    def __init__(self, path):
        self.path = path
        self.fh = open(path, "rb")
        self.elf = ELFFile(self.fh)
        self.secs = [self.elf.get_section(i) for i in range(self.elf.num_sections())]
        self.syms = list(self.elf.get_section_by_name(".symtab").iter_symbols())
        # pyelftools leaves the MIPS special section indices as numbers (a small common symbol, an uninitialised
        # static member such as cChaseCameraController::persistentPlayerChoiceType, has 0xFF03): name them
        for s in self.syms:
            if s["st_shndx"] in MIPS_SHN:
                s.entry["st_shndx"] = MIPS_SHN[s["st_shndx"]]
        self.data = {i: (s.data() if s["sh_type"] != "SHT_NOBITS" else b"") for i, s in enumerate(self.secs)}
        self.relocs = collections.defaultdict(list)      # section index -> [reloc entries, in table order]
        for s in self.secs:
            if isinstance(s, RelocationSection):
                self.relocs[s["sh_info"]] = list(s.iter_relocations())
        # gas stores a local %gp_rel addend relative to the object's gp0 (.reginfo ri_gp_value)
        reginfo = self.elf.get_section_by_name(".reginfo")
        self.gp0 = struct.unpack_from("<i", reginfo.data(), 20)[0] if reginfo is not None else 0
        self.funcs = {}                                   # name -> (section index, offset, size)
        self.func_index = collections.defaultdict(list)   # section index -> sorted [(offset, size, name)]
        for sym in self.syms:
            if sym["st_info"]["type"] == "STT_FUNC" and isinstance(sym["st_shndx"], int):
                self.funcs.setdefault(sym.name, (sym["st_shndx"], sym["st_value"], sym["st_size"]))
                self.func_index[sym["st_shndx"]].append((sym["st_value"], sym["st_size"], sym.name))
        for v in self.func_index.values():
            v.sort()

    def secname(self, idx):
        return self.secs[idx].name

    def word(self, sec, off):
        return struct.unpack_from("<I", self.data[sec], off)[0]

    def refs(self, sec, start, size):
        """offset in function -> (symbol, address addend, reloc type), for the relocations of one function."""
        out = {}
        rels = self.relocs.get(sec, [])
        pending_hi = collections.defaultdict(list)
        for i, r in enumerate(rels):
            off = r["r_offset"]
            typ = r["r_info_type"]
            sym = self.syms[r["r_info_sym"]]
            ins = self.word(sec, off) if off + 4 <= len(self.data[sec]) else 0
            if typ == R_MIPS_HI16:
                # pair with the next LO16 of the same symbol
                lo = 0
                for r2 in rels[i + 1:]:
                    if r2["r_info_type"] == R_MIPS_LO16 and r2["r_info_sym"] == r["r_info_sym"]:
                        lo = sext16(self.word(sec, r2["r_offset"]))
                        break
                add = ((ins & 0xFFFF) << 16) + lo
                pending_hi[r["r_info_sym"]].append(((ins >> 16) & 31, ins & 0xFFFF))
            elif typ == R_MIPS_LO16:
                # the %hi whose lui loaded this instruction's base register (several can be pending)
                his = pending_hi.get(r["r_info_sym"], [])
                base = (ins >> 21) & 31
                same = [h for reg, h in his if reg == base]
                hi = same[-1] if same else (his[-1][1] if his else 0)
                add = (hi << 16) + sext16(ins)
            elif typ in (R_MIPS_GPREL16, R_MIPS_LITERAL):
                add = sext16(ins)
                if sym["st_info"]["bind"] == "STB_LOCAL":
                    add += self.gp0
            elif typ == R_MIPS_26:
                add = (ins & 0x3FFFFFF) << 2
            elif typ == R_MIPS_32:
                add = ins
            else:
                add = 0
            if start <= off < start + size:
                out[off - start] = (sym, add, typ)
        return out

    def containing_func(self, sec, off):
        lst = self.func_index.get(sec, [])
        i = bisect.bisect_right(lst, (off, 1 << 40, "")) - 1
        if i >= 0 and lst[i][0] <= off < lst[i][0] + max(lst[i][1], 4):
            return lst[i]
        return None


class Resolver:
    def __init__(self, linked, obj, linked_obj_path):
        self.linked, self.obj, self.linked_obj_path = linked, obj, linked_obj_path

    def resolve(self, sym, add, typ):
        """-> (set of addresses or None, description, local section index or None)"""
        stype = sym["st_info"]["type"]
        shndx = sym["st_shndx"]
        if typ == R_MIPS_26 and stype != "STT_SECTION":
            add = 0 if sym["st_shndx"] == "SHN_UNDEF" or sym["st_info"]["bind"] != "STB_LOCAL" else add
        if stype == "STT_SECTION" or (sym["st_info"]["bind"] == "STB_LOCAL" and not self.linked.lookup(sym.name)
                                      and isinstance(shndx, int)):
            sec = shndx
            off = add + (sym["st_value"] if stype != "STT_SECTION" else 0)
            if typ == R_MIPS_26 and stype == "STT_SECTION":
                off = add
            name = self.obj.secname(sec)
            desc = f"[{name}]+0x{off:X}"
            if name.startswith(".text") or name.startswith(".gnu.linkonce.t"):
                f = self.obj.containing_func(sec, off)
                if f:
                    addrs = self.linked.lookup(f[2])
                    if addrs:
                        return {a + off - f[0] for a in addrs}, f"{f[2]}+0x{off - f[0]:X}", None
            if self.linked_obj_path:
                base = self.linked.placement.get((self.linked_obj_path, name))
                if base is not None:
                    return {base + off}, desc, None
            return None, desc, (sec, off)
        if sym.name:
            addrs = self.linked.lookup(sym.name)
            a = add if typ != R_MIPS_26 else 0
            desc = sym.name + (f"+0x{a:X}" if a > 0 else (f"-0x{-a:X}" if a < 0 else ""))
            if addrs:
                return {x + a for x in addrs}, desc, None
            return None, desc + " (unresolved)", None
        return None, "?", None


def mask(ins, typ):
    if typ == R_MIPS_26:
        return ins & ~0x3FFFFFF
    if typ in (R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16, R_MIPS_LITERAL, R_MIPS_PC16):
        return ins & ~0xFFFF
    return ins


def gp_operand(ins):
    """Address of a retail `off(gp)` operand without a relocation, or None."""
    op = ins >> 26
    if op in MEM_OPS and (ins >> 21) & 31 == 28:
        return GP + sext16(ins)
    return None


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    tsv = None
    if "--tsv" in sys.argv:
        tsv = sys.argv[sys.argv.index("--tsv") + 1]
        args = [a for a in args if a != tsv]
    os.chdir(ROOT)
    units = json.load(open("objdiff.json"))["units"]
    linked_units = set()
    if os.path.exists(LINKED_LIST):
        for line in open(LINKED_LIST):
            f = line.split("#")[0].split()
            if f:
                linked_units.add(f[0])
    if args:
        units = [u for u in units if u["name"] in args]
    if "--linked" in sys.argv:
        units = [u for u in units if u["name"] in linked_units]
    linked = Linked()
    copies = {}             # (unit, retail name of a compiled copy) -> its compiled name
    if os.path.exists(COPY_NAMES):
        for line in open(COPY_NAMES):
            f = line.split("#")[0].split()
            if len(f) == 3:
                copies[(f[0], f[2])] = f[1]
    retail = open(RETAIL, "rb").read()

    rows = []
    stats = collections.Counter()
    skipped = []
    unresolved_retail = collections.Counter()
    for unit in units:
        tp, cp = unit.get("target_path"), unit.get("base_path")
        if not tp or not cp or not os.path.exists(tp) or not os.path.exists(cp):
            continue
        splat_obj = os.path.normpath(os.path.join("obj", "src", unit["name"] + ".cpp.o"))
        is_linked = unit["name"] in linked_units
        # A linked unit's link copy can differ from obj/current: link_obj_abs pads its jump tables to retail's
        # 16-byte boundaries, so the section offsets of the copy the link placed are the ones to resolve.
        if is_linked and os.path.exists(splat_obj):
            cp = splat_obj
        tobj, cobj = Obj(tp), Obj(cp)
        tres = Resolver(linked, tobj, None if is_linked else splat_obj)
        cres = Resolver(linked, cobj, splat_obj if is_linked else None)
        local_refs = []         # (func, off, cur (sec, offset), retail address, desc)
        for name, (tsec, toff, tsize) in tobj.funcs.items():
            if name not in cobj.funcs or not tobj.secname(tsec).startswith(".text"):
                continue
            csec, coff, csize = cobj.funcs[name]
            if not tsize or not csize:
                continue
            size = min(tsize, csize)
            # retail's symbol can include the alignment nops after the function (one word, or more where the
            # next function is 16-byte aligned)
            if tsize != csize and not (0 < tsize - csize <= 12 and
                                       all(tobj.word(tsec, toff + o) == 0 for o in range(csize, tsize, 4))):
                stats["skipped (size differs)"] += 1
                skipped.append((unit["name"], name, "size differs"))
                continue
            trefs = tobj.refs(tsec, toff, size)
            crefs = cobj.refs(csec, coff, size)
            same = True
            for o in range(0, size, 4):
                a, b = tobj.word(tsec, toff + o), cobj.word(csec, coff + o)
                if o in trefs or o in crefs:
                    t = (trefs.get(o) or crefs.get(o))[2]
                    a, b = mask(a, t), mask(b, t)
                    if o in trefs and o not in crefs or o in crefs and o not in trefs:
                        # retail raw gp operand against a compiled %gp_rel: compare the opcode part only
                        a, b = a & ~0xFFFF, b & ~0xFFFF
                if a != b:
                    same = False
                    break
            if not same:
                stats["skipped (instructions differ)"] += 1
                skipped.append((unit["name"], name, f"instruction +0x{o:X} differs"))
                continue
            stats["functions checked"] += 1
            # branches (R_MIPS_PC16: retail asm branches to global labels) only mattered for the compare above
            trefs = {o: r for o, r in trefs.items() if r[2] in DATA_TYPES}
            crefs = {o: r for o, r in crefs.items() if r[2] in DATA_TYPES}
            for o in sorted(set(trefs) | set(crefs)):
                if o in crefs:
                    caddrs, cdesc, clocal = cres.resolve(*crefs[o])
                else:
                    g = gp_operand(cobj.word(csec, coff + o))
                    caddrs, cdesc, clocal = ({g}, f"0x{g:08X} (raw gp)", None) if g else (None, "no reloc", None)
                if o in trefs:
                    taddrs, tdesc, _tl = tres.resolve(*trefs[o])
                else:
                    g = gp_operand(tobj.word(tsec, toff + o))
                    taddrs, tdesc = ({g}, f"0x{g:08X}") if g is not None else (None, "no reloc")
                stats["references"] += 1
                if taddrs is None and o in crefs and caddrs is not None and crefs[o][2] in (R_MIPS_HI16, R_MIPS_LO16):
                    # retail has a raw constant (splat didn't make it a symbol): compare that half of the address
                    imm, typ = tobj.word(tsec, toff + o) & 0xFFFF, crefs[o][2]
                    if typ == R_MIPS_HI16:
                        halves = {((x + 0x8000) >> 16) & 0xFFFF for x in caddrs}
                    else:
                        halves = {x & 0xFFFF for x in caddrs}
                    if imm in halves:
                        stats["retail raw constants (address half equal)"] += 1
                        continue
                    rows.append((unit["name"], name, o, "address",
                                 f"{cdesc} = " + ",".join(f"0x{x:08X}" for x in sorted(caddrs)),
                                 f"raw constant 0x{imm:04X} in the {'%hi' if typ == R_MIPS_HI16 else '%lo'}"))
                    continue
                if taddrs is None:
                    stats["retail unresolved"] += 1
                    unresolved_retail[(tdesc, cdesc.split("+")[0])] += 1
                    continue
                if len(taddrs) > 1:
                    stats["retail ambiguous"] += 1
                    continue
                ta = next(iter(taddrs))
                # ldl/sdl address the last byte of the doubleword, lwl/swl of the word
                back = UNALIGNED_LEFT.get(tobj.word(tsec, toff + o) >> 26, 0)
                ta -= back
                if caddrs is not None:
                    caddrs = {x - back for x in caddrs}
                if clocal is not None:
                    clocal = (clocal[0], clocal[1] - back)
                is_hi = (crefs.get(o) or trefs.get(o))[2] == R_MIPS_HI16 if (o in crefs or o in trefs) else False
                if is_hi:
                    # a %hi operand holds only the upper half, and which %lo it pairs with is ambiguous:
                    # compare the upper halves; its %lo instruction checks the full address
                    if clocal is not None:
                        continue
                    if caddrs is not None and (ta + 0x8000) >> 16 in {(x + 0x8000) >> 16 for x in caddrs}:
                        continue
                if clocal is not None:
                    local_refs.append((name, o, clocal, ta, cdesc, tdesc))
                    continue
                if caddrs is None and o not in crefs and o in trefs:
                    # splat sometimes names a constant (`li a0, 0xB4008` as %hi/%lo(D_B4008)): compare the halves
                    ins, typ = cobj.word(csec, coff + o), trefs[o][2]
                    if typ == R_MIPS_HI16 and ins & 0xFFFF == ((ta + back + 0x8000) >> 16) & 0xFFFF or \
                            typ in (R_MIPS_LO16, R_MIPS_GPREL16) and ins & 0xFFFF == (ta + back) & 0xFFFF:
                        continue
                if caddrs is None:
                    rows.append((unit["name"], name, o, "unresolved", cdesc, f"{tdesc} = 0x{ta:08X}"))
                    continue
                if ta not in caddrs and copies.get((unit["name"], cdesc.split("+")[0])) is not None and \
                        ta in linked.lookup(copies[(unit["name"], cdesc.split("+")[0])]):
                    # a call of a header inline that the compiled unit has as its own renamed copy
                    # (config/copy_names.txt) where retail calls the named copy: same body
                    stats["calls of a renamed inline copy"] += 1
                    continue
                if ta not in caddrs:
                    cs = ",".join(f"0x{x:08X}" for x in sorted(caddrs))
                    rows.append((unit["name"], name, o, "address", f"{cdesc} = {cs}", f"{tdesc} = 0x{ta:08X}"))
        rows.extend(check_local(unit["name"], cobj, cres, local_refs, retail, stats))
        tobj.fh.close()
        cobj.fh.close()

    verbose = "--verbose" in sys.argv
    out = open(tsv, "w") if tsv else None
    unresolved = collections.Counter()
    for u, f, o, kind, ours, theirs in rows:
        if out:
            out.write(f"{u}\t{f}\t0x{o:X}\t{kind}\t{ours}\t{theirs}\n")
        if kind == "unresolved" and not verbose:
            unresolved[(u, ours.split(" ")[0].split("+")[0], theirs.split(" ")[0])] += 1
            continue
        print(f"{u}  {f}  +0x{o:X}  {kind}: ours {ours}  retail {theirs}")
    for (u, ours, theirs), n in sorted(unresolved.items()):
        print(f"{u}  unresolved: ours {ours} has no address in the link (retail {theirs}) x{n}")
    if verbose:
        for u, f, why in skipped:
            print(f"skipped: {u}  {f}  {why}")
        for (tname, cname), n in unresolved_retail.most_common():
            print(f"retail operand not resolved: {tname} (ours {cname}) x{n}")
    print("--")
    for k, v in sorted(stats.items()):
        print(f"{k}: {v}")
    real = [r for r in rows if r[3] != "unresolved"]
    kinds = collections.Counter(r[3] for r in real)
    print(f"mismatches: {len(real)} in {len({(r[0], r[1]) for r in real})} functions of "
          f"{len({r[0] for r in real})} units ({', '.join(f'{k} {v}' for k, v in sorted(kinds.items()))})")
    print(f"unresolved (compiled name with no address, not compared): {len(rows) - len(real)} references")
    sys.exit(1 if real else 0)


def check_local(unit, cobj, cres, refs, retail, stats):
    """Section-relative references of a compiled object that isn't linked: compare bytes with retail.
    The compared run is the referenced object: a symbol's size, a run of relocated words (jump table), a string
    literal, else one word (a `.lit4` constant, a scalar)."""
    rows = []
    by_sec = collections.defaultdict(set)
    for _f, _o, (sec, off), _ta, _cd, _td in refs:
        by_sec[sec].add(off)
    data_rel = {}
    for sec in by_sec:
        data_rel[sec] = {r["r_offset"]: r for r in cobj.relocs.get(sec, [])}
    sym_starts, sym_size = collections.defaultdict(set), {}
    for sym in cobj.syms:
        if isinstance(sym["st_shndx"], int) and sym["st_info"]["type"] in ("STT_OBJECT", "STT_NOTYPE") and sym.name:
            sym_starts[sym["st_shndx"]].add(sym["st_value"])
            if sym["st_size"]:
                sym_size[(sym["st_shndx"], sym["st_value"])] = sym["st_size"]
    seen = {}
    for func, o, (sec, off), ta, cdesc, tdesc in refs:
        stats["local references (bytes compared)"] += 1
        key = (sec, off, ta)
        if key in seen:
            if seen[key]:
                rows.append((unit, func, o, seen[key][0], cdesc, seen[key][1]))
            continue
        name = cobj.secname(sec)
        data = cobj.data[sec]
        if name.startswith(".bss") or name.startswith(".sbss") or not data or not 0 <= off < len(data):
            seen[key] = None
            continue
        # extent of the referenced object: its symbol's size; else up to the next symbol or reference
        bounds = sorted(by_sec[sec] | sym_starts.get(sec, set()))
        i = bisect.bisect_right(bounds, off)
        end = min(bounds[i] if i < len(bounds) else len(data), len(data))
        if (sec, off) in sym_size:
            end = min(off + sym_size[(sec, off)], len(data))
        elif off in data_rel[sec]:
            p = off                     # a jump table or pointer table: the run of relocated words
            while p + 4 <= end and p in data_rel[sec]:
                p += 4
            end = p
        elif name.startswith(".rodata") and b"\0" in data[off:end] and all(
                32 <= c < 127 or c in (9, 10, 13) for c in data[off:data.index(b"\0", off)]):
            end = data.index(b"\0", off) + 1          # a string literal
        else:
            end = min(end, off + (8 if name == ".lit8" else 4))
        problem = None
        p = off
        while p < end:
            ra = ta + (p - off) - FILE_DELTA
            if ra < 0 or ra + 1 > len(retail):
                problem = "retail address outside the file"
                break
            r = data_rel[sec].get(p)
            if r is not None and p + 4 <= end:
                sym = cobj.syms[r["r_info_sym"]]
                add = struct.unpack_from("<I", data, p)[0]
                addrs, d, _l = cres.resolve(sym, add, r["r_info_type"])
                want = struct.unpack_from("<I", retail, ra)[0]
                if addrs is not None and want not in addrs:
                    problem = f"word +0x{p - off:X}: ours {d}, retail 0x{want:08X}"
                    break
                p += 4
                continue
            if data[p] != retail[ra]:
                n = min(end - p, 16)
                problem = (f"byte +0x{p - off:X}: ours {data[p:p + n].hex()} retail {retail[ra:ra + n].hex()}")
                break
            p += 1
        seen[key] = ("content", f"0x{ta:08X} ({tdesc}) {problem}") if problem else None
        if problem:
            rows.append((unit, func, o, "content", cdesc, f"0x{ta:08X} ({tdesc}) {problem}"))
    return rows


if __name__ == "__main__":
    main()
