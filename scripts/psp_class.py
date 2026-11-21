#!/usr/bin/env python3
"""Dump a class/struct/union/enum layout from the SSX On Tour PSP debug build's DWARF 1 info.

SSX On Tour (PSP) is built from the same code base as SSX 3, and its debug .prx carries full DWARF 1
type information. Layouts are usually identical on PS2 (both are 32-bit MIPS with the same ABI sizes),
but the PSP build is newer, so always confirm offsets against the PS2 assembly before relying on them.

Usage:
    python3 scripts/psp_class.py <TypeName> [<TypeName> ...]     dump the layout(s)
    python3 scripts/psp_class.py --grep <substring>               list matching type names
Options:
    --prx <path>   default: disc/pspdisc/USRDIR/old/ssxd_dvd.prx (debug build)
    --methods      also list the member functions declared in the class
"""
import os, pickle, struct, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DEFAULT_PRX = os.path.join(ROOT, "disc", "pspdisc", "USRDIR", "old", "ssxd_dvd.prx")

TAG = {0x01: "array", 0x02: "class", 0x04: "enum", 0x05: "param", 0x06: "func", 0x07: "var", 0x0D: "member",
       0x0F: "pointer", 0x10: "reference", 0x11: "cu", 0x13: "struct", 0x14: "func", 0x15: "functype",
       0x16: "typedef", 0x17: "union", 0x1C: "inherit", 0x1F: "ptrmember"}
FUND = {0x1: "char", 0x2: "signed char", 0x3: "unsigned char", 0x4: "short", 0x5: "short", 0x6: "unsigned short",
        0x7: "int", 0x8: "int", 0x9: "unsigned int", 0xA: "long", 0xB: "long", 0xC: "unsigned long",
        0xD: "void*", 0xE: "float", 0xF: "double", 0x10: "long double", 0x14: "void", 0x15: "bool",
        0x8008: "long long", 0x8108: "long long", 0x8208: "unsigned long long", 0x8010: "wchar_t",
        0xF201: "bool"}
FORM_SIZE = {0x1: 4, 0x2: 4, 0x5: 2, 0x6: 4, 0x7: 8, 0xE: 4}
AT_SIBLING, AT_LOCATION, AT_NAME, AT_NAME_STRP = 0x0012, 0x0023, 0x0038, 0x003E
AT_FUND, AT_MOD_FUND, AT_UDT, AT_MOD_UDT = 0x0055, 0x0063, 0x0072, 0x0083
AT_SUBSCR, AT_BYTE_SIZE, AT_BIT_OFFSET, AT_BIT_SIZE, AT_ELEMENTS, AT_ELEMENTS4 = 0x00A3, 0x00B6, 0x00C5, 0x00D6, 0x00F3, 0x00F4


def section(data, want):
    shoff, = struct.unpack_from("<I", data, 32)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 46)
    raw = [struct.unpack_from("<IIIIIIIIII", data, shoff + i * shentsize) for i in range(shnum)]
    stro = raw[shstrndx][4]
    for name, typ, flags, addr, off, size, *_ in raw:
        if data[stro + name:data.index(b"\0", stro + name)].decode("latin1") == want:
            return data[off:off + size]
    sys.exit(f"no {want} section")


class Dwarf:
    def __init__(self, path):
        data = open(path, "rb").read()
        self.dbg, self.strs = section(data, ".debug"), section(data, ".debug_str")
        self.cache = {}
        cache_path = path + ".typeindex"
        if os.path.exists(cache_path) and os.path.getmtime(cache_path) > os.path.getmtime(path):
            self.index = pickle.load(open(cache_path, "rb"))
        else:
            self.index = self.build_index()
            try:
                pickle.dump(self.index, open(cache_path, "wb"))
            except OSError:
                pass

    def entry(self, pos):
        if pos in self.cache:
            return self.cache[pos]
        dbg = self.dbg
        length, = struct.unpack_from("<I", dbg, pos)
        if length < 8:
            e = {"pos": pos, "end": pos + max(length, 4), "tag": None, "attrs": {}}
            self.cache[pos] = e
            return e
        end = pos + length
        tag, = struct.unpack_from("<H", dbg, pos + 4)
        p, attrs = pos + 6, {}
        while p + 2 <= end:
            attr, = struct.unpack_from("<H", dbg, p)
            p += 2
            form = attr & 0xF
            if form == 0x8:
                z = dbg.index(b"\0", p)
                attrs[attr] = dbg[p:z].decode("latin1")
                p = z + 1
            elif form == 0x3:
                n, = struct.unpack_from("<H", dbg, p)
                attrs[attr] = dbg[p + 2:p + 2 + n]
                p += 2 + n
            elif form == 0x4:
                n, = struct.unpack_from("<I", dbg, p)
                attrs[attr] = dbg[p + 4:p + 4 + n]
                p += 4 + n
            elif form in FORM_SIZE:
                sz = FORM_SIZE[form]
                attrs[attr] = int.from_bytes(dbg[p:p + sz], "little")
                p += sz
            else:
                break
        if AT_NAME_STRP in attrs:
            off = attrs.pop(AT_NAME_STRP)
            attrs[AT_NAME] = self.strs[off:self.strs.index(b"\0", off)].decode("latin1")
        e = {"pos": pos, "end": end, "tag": tag, "attrs": attrs}
        self.cache[pos] = e
        return e

    def build_index(self):
        """name -> list of entry offsets for named types (classes, structs, unions, enums, typedefs)."""
        index, pos = {}, 0
        while pos + 4 <= len(self.dbg):
            e = self.entry(pos)
            name = e["attrs"].get(AT_NAME)
            if e["tag"] in (0x02, 0x04, 0x13, 0x16, 0x17) and name:
                index.setdefault(name, []).append(pos)
            pos = e["end"]
        self.cache.clear()
        return index

    def children(self, e):
        sib = e["attrs"].get(AT_SIBLING)
        if not sib or sib <= e["end"]:
            return
        pos = e["end"]
        while pos < sib:
            c = self.entry(pos)
            if c["tag"] is None:
                pos = c["end"]
                continue
            yield c
            s = c["attrs"].get(AT_SIBLING)
            pos = s if s and s > c["end"] else c["end"]

    def type_name(self, attrs, depth=0):
        if depth > 8:
            return "?"
        if AT_FUND in attrs:
            return FUND.get(attrs[AT_FUND], f"fund_{attrs[AT_FUND]:#x}")
        if AT_UDT in attrs:
            return self.ref_name(attrs[AT_UDT], depth)
        for key, base_len in ((AT_MOD_FUND, 2), (AT_MOD_UDT, 4)):
            if key in attrs:
                blk = attrs[key]
                mods, base = blk[:-base_len], int.from_bytes(blk[-base_len:], "little")
                s = FUND.get(base, f"fund_{base:#x}") if key == AT_MOD_FUND else self.ref_name(base, depth)
                for m in reversed(mods):
                    s = {1: s + "*", 2: s + "&", 3: "const " + s, 4: "volatile " + s}.get(m, s)
                return s
        return "void"

    def ref_name(self, ref, depth):
        e = self.entry(ref)
        a, tag = e["attrs"], e["tag"]
        if AT_NAME in a:
            return a[AT_NAME]
        if tag == 0x01:  # array
            return self.type_name(self.array_elem(a), depth + 1) + self.array_dims(a)
        if tag == 0x0F:
            return self.type_name(a, depth + 1) + "*"
        if tag == 0x10:
            return self.type_name(a, depth + 1) + "&"
        if tag == 0x15:
            return "(function type)"
        if tag in (0x02, 0x13, 0x17):
            return f"<anonymous {TAG[tag]} {a.get(AT_BYTE_SIZE, 0):#x}>"
        return f"<{TAG.get(tag, hex(tag or 0))}>"

    def array_parts(self, a):
        blk, dims, p, elem = a.get(AT_SUBSCR, b""), [], 0, {}
        while p < len(blk):
            fmt = blk[p]
            p += 1
            if fmt == 0x0:  # FT_C_C: index fund type, low, high (4-byte consts)
                p += 2
                lo, hi = struct.unpack_from("<ii", blk, p)
                p += 8
                dims.append(hi - lo + 1)
            elif fmt == 0x8:  # FMT_ET: element type attribute follows
                attr, = struct.unpack_from("<H", blk, p)
                p += 2
                form = attr & 0xF
                if form == 0x3:
                    n, = struct.unpack_from("<H", blk, p)
                    elem = {attr: blk[p + 2:p + 2 + n]}
                else:
                    elem = {attr: int.from_bytes(blk[p:p + FORM_SIZE.get(form, 4)], "little")}
                break
            else:
                break
        return dims, elem

    def array_elem(self, a):
        return self.array_parts(a)[1]

    def array_dims(self, a):
        return "".join(f"[{d}]" for d in self.array_parts(a)[0])

    def best(self, name):
        """Pick the definition with the most members (forward declarations have none)."""
        cands = self.index.get(name, [])
        best, best_n = None, -1
        for pos in cands:
            e = self.entry(pos)
            n = sum(1 for _ in self.children(e))
            if n > best_n:
                best, best_n = e, n
        return best

    def dump(self, name, methods):
        e = self.best(name)
        if e is None:
            print(f"// {name}: not found")
            return
        a, tag = e["attrs"], e["tag"]
        if tag == 0x16:
            print(f"typedef {self.type_name(a)} {name};")
            return
        if tag == 0x04:
            print(f"enum {name} {{")
            blk = a.get(AT_ELEMENTS) or a.get(AT_ELEMENTS4) or b""
            vals, p = [], 0
            while p + 4 <= len(blk):
                v, = struct.unpack_from("<i", blk, p)
                z = blk.index(b"\0", p + 4)
                vals.append((v, blk[p + 4:z].decode("latin1")))
                p = z + 1
            for v, n in sorted(vals):
                print(f"    {n} = {v},")
            print("};")
            return
        kind = TAG.get(tag, "struct")
        print(f"{kind} {name} {{  // size {a.get(AT_BYTE_SIZE, 0):#x}")
        funcs = []
        for c in self.children(e):
            ca = c["attrs"]
            if c["tag"] == 0x1C:
                print(f"    // base {self.type_name(ca)} at {self.member_offset(ca):#x}")
            elif c["tag"] == 0x0D:
                t = self.type_name(ca)
                off = self.member_offset(ca)
                bits = f" : {ca[AT_BIT_SIZE]}" if AT_BIT_SIZE in ca else ""
                arr = ""
                if "[" in t:
                    t, arr = t[:t.index("[")], t[t.index("["):]
                print(f"    /* {off:#05x} */ {t} {ca.get(AT_NAME, '?')}{arr}{bits};")
            elif c["tag"] in (0x06, 0x14) and AT_NAME in ca:
                params = [f"{self.type_name(p['attrs'])} {p['attrs'].get(AT_NAME, '')}".strip()
                          for p in self.children(c) if p["tag"] == 0x05]
                funcs.append(f"{self.type_name(ca)} {ca[AT_NAME]}({', '.join(params)})")
        if methods:
            for f in funcs:
                print(f"    // {f}")
        print("};")

    @staticmethod
    def member_offset(a):
        loc = a.get(AT_LOCATION, b"")
        p, stack = 0, []
        while p < len(loc):
            op = loc[p]
            p += 1
            if op in (1, 2, 3, 4):
                stack.append(struct.unpack_from("<I", loc, p)[0])
                p += 4
            elif op == 7 and len(stack) >= 2:
                stack.append(stack.pop() + stack.pop())
            elif op == 7 and stack:
                pass
        return stack[-1] if stack else 0


def main():
    args = sys.argv[1:]
    prx = DEFAULT_PRX
    if "--prx" in args:
        i = args.index("--prx")
        prx = args[i + 1]
        del args[i:i + 2]
    methods = "--methods" in args
    args = [a for a in args if a != "--methods"]
    if not args:
        sys.exit(__doc__)
    d = Dwarf(prx)
    if args[0] == "--grep":
        for n in sorted(d.index):
            if args[1].lower() in n.lower():
                print(n)
        return
    for name in args:
        d.dump(name, methods)
        print()


if __name__ == "__main__":
    main()
