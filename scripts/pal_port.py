#!/usr/bin/env python3
"""Port the NTSC-U splat config and symbols to a PAL executable.

The PAL builds (SLES_516.97 v1.00 and v2.00) are the same code as NTSC-U, built with the same compiler, with a
few functions changed and everything after them shifted. This script finds where each NTSC function and data
symbol landed in a PAL executable and writes that version's splat config and symbol file:

    python3 scripts/pal_port.py eu100      writes config/eu100/ssx3_eu100.yaml and config/eu100/symbol_addrs.txt
    python3 scripts/pal_port.py eu200      the same for v2.00

How addresses are mapped:
  - Code: each NTSC function (from the NTSC link, out/SLUS_207.72.elf, so run a full NTSC link first) is looked
    up in the PAL .text by its instruction words with addresses masked out (jal targets and 16-bit immediates).
    A function that isn't found word for word is placed between its neighbours and reported: those are the
    functions PAL changed.
  - Data: the matched function pairs give address pairs, from lui/%lo pairs, $gp offsets and jal targets.
    A data address with no direct reference takes the shift of the closest referenced address below it.
  - Data symbols get a size (to the next symbol, at most NTSC's: the next label in NTSC's asm/), so a data word
    that only looks like a pointer can't split a symbol in the PAL split.
  - config/<version>/port_overrides.txt covers the rest: changed functions to place, version-only functions, data
    and units, and splat attributes (see read_overrides).
Needs the NTSC link (out/SLUS_207.72.elf) and NTSC's splat output (asm/) from a regular NTSC configure.
The NTSC config stays the source of truth: rerun this after changing config/ssx3_us.yaml or symbol_addrs.txt.
The PAL builds link every unit from its INCLUDE_ASM build, so a config/linked_cxx.txt unit's asm build (data
under `#ifndef SKIP_ASM`, INCLUDE_RODATA) must still give retail's bytes even though NTSC links its C++.
"""
import bisect, difflib, os, re, struct, subprocess, sys
from collections import Counter, defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NTSC_EXE = os.path.join(ROOT, "disc", "SLUS_207.72")
NTSC_ELF = os.path.join(ROOT, "out", "SLUS_207.72.elf")
VERSIONS = {
    "eu100": ("disc_pal_v100/SLES_516.97", "SSX 3 (2003) (Europe) (v1.00)", "5cdfcd1c0265f438b8f89f7551fdfa718ea84525"),
    "eu200": ("disc_pal_v200/SLES_516.97", "SSX 3 (2003) (Europe) (v2.00)", "fa2abfc5acbf3a10094901f0908b5e64e2960485"),
}


class Exe:
    def __init__(self, path):
        self.data = open(path, "rb").read()
        self.sections = []                     # (name, vaddr, offset, size, type)
        out = subprocess.check_output(["mips-linux-gnu-readelf", "-SW", path], text=True)
        for line in out.splitlines():
            m = re.match(r"\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9a-f]{8})\s+([0-9a-f]{6})\s+([0-9a-f]{6})", line)
            if m and m.group(1) != "NULL":
                self.sections.append((m.group(1), int(m.group(3), 16), int(m.group(4), 16), int(m.group(5), 16),
                                      m.group(2)))
        self.by_name = {s[0]: s for s in self.sections}

    def section_of(self, vaddr):
        for s in self.sections:
            if s[1] and s[1] <= vaddr < s[1] + max(s[3], 1):
                return s
        return None

    def words(self, name):
        _n, va, off, size, _t = self.by_name[name]
        return va, list(struct.unpack_from(f"<{size // 4}I", self.data, off))

    def vram_to_rom(self, vaddr):
        s = self.section_of(vaddr)
        if s is None or s[4] == "NOBITS":
            return None
        return s[2] + vaddr - s[1]


def mask(w):
    op = w >> 26
    if op in (2, 3):                           # j / jal
        return w & 0xFC000000
    if op in (0, 0x1C, 0x10, 0x11, 0x12, 0x13):  # special, mmi, cop0-2: no address fields
        return w
    if op in (4, 5, 6, 7, 1, 0x14, 0x15, 0x16, 0x17):  # branches: relative offsets stay the same
        return w
    return w & 0xFFFF0000


def sext(x):
    return x - 0x10000 if x & 0x8000 else x


KNOWN = set()                              # names config/symbol_addrs.txt or the source give the NTSC split
ABSOLUTE = set()                           # names the NTSC link defines only as linker PROVIDEs (nm type A)
CODE_ADDRS = set()                         # addresses of compiled or asm functions (nm t, T, W, V)


def ntsc_symbols():
    out = subprocess.check_output(["mips-linux-gnu-nm", "-n", NTSC_ELF], text=True)
    syms = []
    for line in out.splitlines():
        p = line.split()
        # Local symbols are the compilers' gcc2_compiled. markers, and statics of config/linked_cxx.txt units that
        # may sit off their retail address (.bss). Those units' inline copies are weak (W, V), and retail addresses
        # their C++ refers to are PROVIDEd by the linker script (A; skip splat's own absolute ones like main_BSS_SIZE).
        if len(p) == 3 and (p[1] in "TDBWV" or p[1] == "A" and 0x100000 <= int(p[0], 16) < 0x2000000):
            syms.append((int(p[0], 16), p[2]))
            if p[1] == "A":
                ABSOLUTE.add(p[2])
        if len(p) == 3 and p[1] in "tTWV":
            CODE_ADDRS.add(int(p[0], 16))
    # A linked_cxx.txt unit's object has no symbol for the retail labels its INCLUDE_ASM/INCLUDE_RODATA lines name
    # (its strings and tables are the compiler's local labels), but the PAL asm build needs them: take them from
    # config/symbol_addrs.txt, and splat's address names (D_0045A600, jtbl_, func_) from the include lines.
    have = {n for _a, n in syms}
    KNOWN.update(re.findall(r"^\s*(\S+)\s*=", open(os.path.join(ROOT, "config", "symbol_addrs.txt"),
                                                    encoding="utf-8").read(), flags=re.M))
    extra = {}
    for line in open(os.path.join(ROOT, "config", "symbol_addrs.txt"), encoding="utf-8"):
        m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", line)
        if m and m.group(1) not in have:
            extra[m.group(1)] = int(m.group(2), 16)
    for root, _d, files in os.walk(os.path.join(ROOT, "src")):
        for f in files:
            if f.endswith((".cpp", ".c")):
                text = open(os.path.join(root, f), encoding="utf-8", errors="replace").read()
                for n, a in re.findall(r"INCLUDE_(?:ASM|RODATA)\([^,]+,\s*((?:D|jtbl|func)_([0-9A-F]{8}))\)", text):
                    if n not in have:
                        extra[n] = int(a, 16)
                # Data the C++ defines under `#ifndef SKIP_ASM` with splat's name (`char D_004A1358[] = "spc";`):
                # a linked unit's compiled object keeps it as a local literal, but the PAL asm build defines it.
                for n, a in re.findall(r"\b(D_([0-9A-F]{8}))\s*(?:\[[^\]]*\])*\s*=", text):
                    if n not in have:
                        extra[n] = int(a, 16)
                KNOWN.update(re.findall(r"\b(?:D|jtbl|func)_[0-9A-F]{8}\b", text))
    for n, a in linked_asm_labels().items():
        if n not in have:
            extra.setdefault(n, a)
    # A linked unit's static-init stub keeps GCC's `_GLOBAL_$I$<file>` name next to the retail name the link gives
    # it (scripts/rename_static_init.py); the INCLUDE_ASM lines use the retail name, so drop GCC's.
    named = {a for a, n in syms if not n.startswith("_GLOBAL_$")}
    syms = [(a, n) for a, n in syms if not (n.startswith("_GLOBAL_$") and a in named)]
    taken = {a for a, _n in syms}            # an address the ELF already names keeps that name
    return sorted(syms + [(a, n) for n, a in extra.items() if a not in taken])


def linked_asm_labels():
    """The data labels the INCLUDE_ASM build of each config/linked_cxx.txt unit defines (NTSC's asm/: its functions'
    files, with the jump tables and literals splat moved into them, and its extracted data files), as {name: addr}.
    NTSC links the unit's compiled object, which keeps those local (a jump table, a lit4 float) or doesn't have
    them, so the NTSC ELF lacks them; configure.py PROVIDEs only the ones other asm refers to. The PAL builds link
    the unit's asm build, and splat's split of it depends on these labels: without jtbl_004700C0, D_00470098 runs on
    over the jump table and splat moves the string into onGainTransition's file. This is the label scan of
    configure.py's linked_cxx_asm_symbols, data labels (dlabel) only: function names are in the ELF, and an inner
    code label would become a function boundary here."""
    label = re.compile(r"\s*dlabel\s+([A-Za-z_][\w$]*)\s*$")
    where = re.compile(r"\s*/\*\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s")
    path = os.path.join(ROOT, "config", "linked_cxx.txt")
    units = [l.split("#")[0].strip() for l in open(path, encoding="utf-8")] if os.path.exists(path) else []
    out = {}
    for unit in filter(None, units):
        folder, stem = os.path.split(unit)
        files = [os.path.join(ROOT, "asm", "nonmatchings", unit, f)
                 for f in sorted(os.listdir(os.path.join(ROOT, "asm", "nonmatchings", unit)))
                 if f.endswith(".s")] if os.path.isdir(os.path.join(ROOT, "asm", "nonmatchings", unit)) else []
        ddir = os.path.join(ROOT, "asm", "data", folder)
        if os.path.isdir(ddir):
            files += [os.path.join(ddir, f) for f in sorted(os.listdir(ddir))
                      if f.startswith(stem + ".") and f.endswith(".s")]
        for p in files:
            lines = open(p, encoding="utf-8", errors="replace").read().split("\n")
            for i, line in enumerate(lines):
                m = label.match(line)
                if not m:
                    continue
                for nxt in lines[i + 1:i + 6]:
                    w = where.match(nxt)
                    if w:
                        out.setdefault(m.group(1), int(w.group(1), 16))
                        break
    return out


def ntsc_asm_names():
    """NTSC's splat output (asm/, from the NTSC configure): the sorted addresses of its data labels, and every
    name it defines or refers to."""
    out, names = set(), set()
    ref = re.compile(r"(?:%(?:hi|lo|gp_rel)\(|\.word |dlabel |glabel |jlabel |jal\s+|\bj\s+)([A-Za-z_$][\w$.]*)")
    for root, _d, files in os.walk(os.path.join(ROOT, "asm")):
        for f in files:
            if f.endswith(".s"):
                text = open(os.path.join(root, f), encoding="utf-8", errors="replace").read()
                out.update(int(a, 16) for a in re.findall(r"dlabel \S+\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})", text))
                names.update(ref.findall(text))
    return sorted(out), names


def gp_value(exe):
    va, words = exe.words(".text")
    i = (0x100148 - va) // 4
    hi, lo = words[i] & 0xFFFF, words[i + 5] & 0xFFFF
    return (hi << 16) + sext(lo)


def map_code(ntsc, pal, funcs):
    """funcs: sorted NTSC function start addresses in .text. Returns {ntsc_addr: pal_addr} for matched ones."""
    nva, nw = ntsc.words(".text")
    pva, pw = pal.words(".text")
    nm = [mask(w) for w in nw]
    pm = [mask(w) for w in pw]
    index = defaultdict(list)                  # first 4 masked words -> PAL word indices
    for i in range(len(pm) - 3):
        index[tuple(pm[i:i + 4])].append(i)
    ends = funcs[1:] + [nva + len(nw) * 4]
    WINDOW = 0x8000                            # PAL code never moves further than this from NTSC

    def same(i, j, k):
        return 0 <= j and j + k <= len(pm) and pm[j:j + k] == nm[i:i + k]

    # Pass 1: functions of 8+ words, searched near the running shift. Small functions are too common (stubs,
    # thunks) to place on their own.
    matched, delta = {}, 0
    for start, end in zip(funcs, ends):
        i, k = (start - nva) // 4, (end - start) // 4
        if k < 8:
            continue
        for j in sorted((j for j in index.get(tuple(nm[i:i + 4]), []) if abs((j - i) * 4) <= WINDOW),
                        key=lambda j: abs((j - i) * 4 - delta)):
            if same(i, j, k):
                delta = (j - i) * 4
                matched[start] = pva + j * 4
                break
    # Functions keep their order in PAL, so drop matches that break it (a duplicate body found elsewhere):
    # keep the longest run of matches whose PAL addresses increase with the NTSC ones.
    size = dict(zip(funcs, (e - s for s, e in zip(funcs, ends))))
    order = sorted(matched)
    tails, tail_idx, parent = [], [], [None] * len(order)   # tails[L]: least PAL end of a chain of length L+1
    for n, s in enumerate(order):
        p = matched[s]
        t = bisect.bisect_right(tails, p)                  # chains whose last match ends at or before p
        parent[n] = tail_idx[t - 1] if t else None
        e = p + size[s]
        if t == len(tails):
            tails.append(e), tail_idx.append(n)
        elif e < tails[t]:
            tails[t], tail_idx[t] = e, n
    keep, n = set(), tail_idx[-1] if tail_idx else None
    while n is not None:
        keep.add(order[n])
        n = parent[n]
    matched = {s: p for s, p in matched.items() if s in keep}
    # Pass 2: small functions, at the shift of the closest matched function before or after them, as long as
    # that fits between the two.
    big = sorted(matched)
    unmatched, placed_end = [], pva
    for start, end in zip(funcs, ends):
        if start in matched:
            placed_end = matched[start] + size[start]
            continue
        i, k = (start - nva) // 4, (end - start) // 4
        if k <= 0:
            continue
        b = bisect.bisect_left(big, start)
        lo = max(placed_end, matched[big[b - 1]] + size[big[b - 1]] if b > 0 else pva)
        hi = matched[big[b]] if b < len(big) else pva + len(pw) * 4
        shifts = []
        if b > 0:
            shifts.append(matched[big[b - 1]] - big[b - 1])
        if b < len(big):
            shifts.append(matched[big[b]] - big[b])
        for d in shifts:
            if lo <= start + d and start + d + k * 4 <= hi and same(i, i + d // 4, k):
                matched[start] = start + d
                placed_end = start + d + k * 4
                break
        else:
            unmatched.append((start, end))
    return matched, unmatched


def address_pairs(ntsc, pal, matched, funcs, gp_n, gp_p):
    nva, nw = ntsc.words(".text")
    pva, pw = pal.words(".text")
    votes = defaultdict(Counter)
    ends = dict(zip(funcs, funcs[1:] + [nva + len(nw) * 4]))
    for start, pstart in matched.items():
        i, j, k = (start - nva) // 4, (pstart - pva) // 4, (ends[start] - start) // 4
        hin, hip = {}, {}
        for a, b in zip(nw[i:i + k], pw[j:j + k]):
            op, rs, rt = a >> 26, (a >> 21) & 31, (a >> 16) & 31
            if op == 3:
                votes[((a & 0x3FFFFFF) << 2)][((b & 0x3FFFFFF) << 2)] += 1
            elif op == 0x0F:                    # lui
                hin[rt], hip[rt] = (a & 0xFFFF) << 16, (b & 0xFFFF) << 16
            elif op in (0x09, 0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x28, 0x29, 0x2B, 0x31, 0x35, 0x37, 0x39,
                        0x3D, 0x3F, 0x1E, 0x1F):
                if rs == 28:
                    votes[gp_n + sext(a & 0xFFFF)][gp_p + sext(b & 0xFFFF)] += 1
                elif rs in hin:
                    votes[hin[rs] + sext(a & 0xFFFF)][hip[rs] + sext(b & 0xFFFF)] += 1
                if op == 0x09 or op in (0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x37):
                    hin.pop(rt, None), hip.pop(rt, None)
    pairs = {}
    for n, c in votes.items():
        p, cnt = c.most_common(1)[0]
        pairs[n] = p
    return pairs


def section_words(exe, name):
    _n, va, off, size, _t = exe.by_name[name]
    return va, list(struct.unpack_from(f"<{size // 4}I", exe.data, off))


def content_blocks(ntsc, pal, name, code_ptr):
    """Align a data section of the two builds by content. Pointers into code are compared through the code
    map (so two vtables with the same layout still differ); other pointers are masked, since all data moved.
    Returns [(ntsc_addr, pal_addr, length)] of the matching runs."""
    nva, nw = section_words(ntsc, name)
    pva, pw = section_words(pal, name)
    text = ntsc.by_name[".text"]
    ptext = pal.by_name[".text"]
    MASK = 0xDEADBEEF

    def norm(w, is_ntsc):
        lo, size = (text[1], text[3]) if is_ntsc else (ptext[1], ptext[3])
        if lo <= w < lo + size:
            return (code_ptr(w) or MASK - 1) if is_ntsc else w
        return MASK if 0x100000 <= w < 0x02000000 else w

    a = [norm(w, True) for w in nw]
    b = [norm(w, False) for w in pw]
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    return [(nva + i * 4, pva + j * 4, n * 4) for i, j, n in sm.get_matching_blocks() if n]


class Mapper:
    CONTENT = (".data", ".rodata", ".lit4", ".sdata", ".gcc_except_table")

    def __init__(self, ntsc, pal, code, pairs, code_ptr):
        self.ntsc, self.pal = ntsc, pal
        text = ntsc.by_name[".text"]
        in_text = lambda a: text[1] <= a < text[1] + text[3]
        import hashlib, json
        key = hashlib.sha1(ntsc.data + pal.data + b"v2").hexdigest()[:16]
        cache = os.path.join(ROOT, "build", f"pal_port_blocks_{key}.json")
        if os.path.exists(cache):
            self.blocks = [tuple(b) for b in json.load(open(cache))]
        else:                                  # the diff takes a few minutes, so it is kept in build/
            self.blocks = []
            for name in self.CONTENT:
                if name in ntsc.by_name and name in pal.by_name:
                    self.blocks += content_blocks(ntsc, pal, name, code_ptr)
            os.makedirs(os.path.dirname(cache), exist_ok=True)
            json.dump(self.blocks, open(cache, "w"))
        self.blocks.sort()
        self.unsure = set()
        self.block_keys = [b[0] for b in self.blocks]
        # Code is mapped from matched functions only, initialised data by content; the lui/%lo pairs are left
        # for .sbss/.bss, which have no content.
        data = sorted((n, p) for n, p in pairs.items() if not in_text(n) and ntsc.section_of(n)
                      and pal.section_of(p) and ntsc.section_of(n)[0] == pal.section_of(p)[0]
                      and ntsc.section_of(n)[0] not in self.CONTENT)
        self.points = sorted(self.monotonic(data) + list(code.items()))
        self.keys = [p[0] for p in self.points]

    REMOVED = object()

    def content(self, addr):
        """PAL address of NTSC data, REMOVED when PAL deleted it, None when there's nothing to go on."""
        i = bisect.bisect_right(self.block_keys, addr) - 1
        if i < 0:
            return None
        n, p, length = self.blocks[i]
        sec = self.ntsc.section_of(addr)
        if self.ntsc.section_of(n) != sec:
            return None
        if addr < n + length:
            return p + (addr - n)
        # Between two matching runs: data PAL changed. If PAL's side of the gap is empty, it was deleted; if
        # both sides are the same size, it was changed in place; otherwise keep it at the start of the gap
        # only if it starts the gap, and report the rest.
        if i + 1 < len(self.blocks) and self.ntsc.section_of(self.blocks[i + 1][0]) == sec:
            gap_n, gap_p = self.blocks[i + 1][0] - (n + length), self.blocks[i + 1][1] - (p + length)
        else:
            gap_n = gap_p = None
        if gap_p == 0:
            return self.REMOVED
        if gap_n == gap_p or addr == n + length:
            return p + length + (addr - n - length)
        self.unsure.add(addr)
        return p + length + min(addr - n - length, max(gap_p - 4, 0))

    @staticmethod
    def monotonic(points):
        """The longest run of (ntsc, pal) pairs in which both addresses increase. Data keeps its order between
        versions, so a pair out of line comes from a misread lui/%lo pair."""
        tails, idx, parent = [], [], [None] * len(points)
        for n, (_a, p) in enumerate(points):
            t = bisect.bisect_left(tails, p)
            parent[n] = idx[t - 1] if t else None
            if t == len(tails):
                tails.append(p), idx.append(n)
            else:
                tails[t], idx[t] = p, n
        keep, n = [], idx[-1] if idx else None
        while n is not None:
            keep.append(points[n])
            n = parent[n]
        return keep[::-1]

    def __call__(self, addr):
        sec = self.ntsc.section_of(addr)
        if sec is None:
            # Padding between two sections (splat's lit4 entry runs to .sdata): keep the distance from the end of
            # the section before it. Left as is, the NTSC address would name some other PAL datum.
            below = [s for s in self.ntsc.sections if s[1] and s[1] + s[3] <= addr < s[1] + s[3] + 0x100]
            if below:
                s = max(below, key=lambda s: s[1])
                end = self(s[1] + s[3] - 4)
                if end is not None:
                    return end + 4 + addr - (s[1] + s[3])
        if sec is not None and sec[0] in self.CONTENT:
            p = self.content(addr)
            if p is self.REMOVED:
                return None
            if p is not None:
                return p
        i = bisect.bisect_right(self.keys, addr) - 1
        while i >= 0:
            n, p = self.points[i]
            if self.ntsc.section_of(n) == sec:
                return p + (addr - n)
            if sec is not None and n < sec[1]:
                break
            i -= 1
        if sec is not None:                    # nothing referenced yet in this section: map by section start
            psec = self.pal.by_name.get(sec[0])
            if psec:
                return psec[1] + addr - sec[1]
        return addr


MARKER = re.compile(r"_(ROM_START|ROM_END|VRAM|VRAM_END|DATA_START|DATA_END|DATA_SIZE|TEXT_START|TEXT_END|TEXT_SIZE|"
                    r"RODATA_START|RODATA_END|RODATA_SIZE|BSS_START|BSS_END|BSS_SIZE|s)$")


def read_overrides(ver):
    """config/<ver>/port_overrides.txt, for what the automatic mapping can't do:
      `name = 0xADDR`        places an NTSC function, or adds a version-only function (`func_`-less names and
                             `func_EU_` are code) or datum (a name starting with `D_`);
      `name = removed`       drops an NTSC function;
      `name += attr ...`     appends splat attributes to the symbol's line (`can_reference:False` on data splat
                             would otherwise read as pointers);
      `segment = 0xADDR type path`  inserts a yaml subsegment at that address (a unit only this version has).
    Returns ({name: addr or None}, {name: attrs}, [(addr, type, path)])."""
    path = os.path.join(ROOT, "config", ver, "port_overrides.txt")
    out, attrs, segments = {}, {}, []
    if os.path.exists(path):
        for line in open(path, encoding="utf-8"):
            line = line.split("//")[0].strip()
            if not line:
                continue
            if "+=" in line:
                name, val = (x.strip() for x in line.split("+=", 1))
                attrs[name] = (attrs.get(name, "") + " " + val).strip()
                continue
            name, val = (x.strip() for x in line.split("=", 1))
            if name == "segment":
                addr, typ, unit = val.split()
                segments.append((int(addr, 16), typ, unit))
            else:
                out[name] = None if val == "removed" else int(val, 16)
    return out, attrs, segments


def place_changed(funcs, code, unmatched, names, overrides, ends):
    """Give each unmatched NTSC function a PAL address (or None if PAL removed it). A gap holding one NTSC
    function is that function, changed in place; a gap PAL emptied is removed code; anything else must be
    in the overrides file. Returns ({ntsc_addr: pal_addr or None}, [problems])."""
    placed, problems = {}, []
    um = {s for s, _e in unmatched}
    size = dict(zip(funcs, (e - s for s, e in zip(funcs, ends))))
    i = 0
    while i < len(funcs):
        if funcs[i] not in um:
            i += 1
            continue
        j = i
        while j < len(funcs) and funcs[j] in um:
            j += 1
        group = funcs[i:j]
        prev = funcs[i - 1]
        pstart = code[prev] + size[prev]
        pend = code[funcs[j]] if j < len(funcs) else None
        for f in group:
            if names[f] in overrides:
                placed[f] = overrides[names[f]]
        rest = [f for f in group if f not in placed]
        if rest:
            if pend == pstart:
                for f in rest:
                    placed[f] = None
            elif len(group) == 1:
                placed[group[0]] = pstart
            else:
                problems.append(f"PAL {pstart:08X}-{pend:08X}: place " + ", ".join(names[f] for f in rest))
        i = j
    return placed, problems


def pal_only_gaps(funcs, code, placed, ends, pal):
    """PAL code that no NTSC function was mapped to (new functions or padding), as (start, end) ranges."""
    size = dict(zip(funcs, (e - s for s, e in zip(funcs, ends))))
    starts = sorted([(p, s) for s, p in code.items()] + [(p, s) for s, p in placed.items() if p is not None])
    gaps = []
    for (p, s), (q, _t) in zip(starts, starts[1:]):
        end = p + size[s] if s in code else None
        if end is not None and end < q:
            gaps.append((end, q))
    return gaps


def main():
    ver = sys.argv[1] if len(sys.argv) > 1 else "eu100"
    write = "--write" in sys.argv
    pal_path, title, sha = VERSIONS[ver]
    ntsc, pal = Exe(NTSC_EXE), Exe(os.path.join(ROOT, pal_path))
    syms = ntsc_symbols()
    names = {}
    for a, n in syms:
        names.setdefault(a, n)
    tva, tw = ntsc.words(".text")
    tend = tva + len(tw) * 4
    # A PROVIDEd name in .text with no function at its address is a label inside one (func_003CCA38, the inner
    # entry of hand-written decodexac; D_ DMA-call targets): not a function boundary. Data labels keep their name,
    # inner func_ labels are left to splat (a declared symbol would split the function in the PAL asm).
    real = {a for a, n in syms if n not in ABSOLUTE or a in CODE_ADDRS}
    syms = [(a, n) for a, n in syms if not (tva <= a < tend and a not in real and n.startswith("func_"))]
    funcs = sorted({a for a, n in syms if tva <= a < tend and a in real})
    ends = funcs[1:] + [tend]
    code, unmatched = map_code(ntsc, pal, funcs)
    gp_n, gp_p = gp_value(ntsc), gp_value(pal)
    pairs = address_pairs(ntsc, pal, code, funcs, gp_n, gp_p)
    overrides, override_attrs, new_segments = read_overrides(ver)
    # An override wins over the automatic match: two small functions with the same masked words (prepause and
    # postpause differ only in their jal target) can be matched the wrong way round.
    for f in funcs:
        if names[f] in overrides and f in code:
            del code[f]
            unmatched.append((f, ends[funcs.index(f)]))
    unmatched.sort()
    placed, problems = place_changed(funcs, code, unmatched, names, overrides, ends)

    def code_ptr(a):
        f = funcs[bisect.bisect_right(funcs, a) - 1]
        base = code.get(f, placed.get(f))
        return None if base is None else base + (a - f)

    mapper = Mapper(ntsc, pal, code, pairs, code_ptr)
    print(f"{ver}: {len(code)}/{len(funcs)} code symbols matched word for word, {len(unmatched)} changed "
          f"({sum(1 for v in placed.values() if v is None)} removed in PAL); gp {gp_n:#x} -> {gp_p:#x}")
    for s, _e in unmatched:
        p = placed.get(s, "?")
        print(f"  changed: {s:08X} {names[s]:<50} -> " + ("removed" if p is None else p if p == "?" else f"{p:08X}"))
    pal_only = {n: a for n, a in overrides.items() if a is not None and n not in set(names.values())}
    for start, end in pal_only_gaps(funcs, code, placed, ends, pal):
        known = [n for n, a in pal_only.items() if start <= a < end]
        print(f"  PAL-only code {start:08X}-{end:08X} ({end - start:#x})" + (f": {', '.join(known)}" if known else ""))
    for p in problems:
        print("  NEEDS OVERRIDE:", p)

    def map_addr(a):
        if tva <= a < tend:
            f = funcs[bisect.bisect_right(funcs, a) - 1]
            base = code.get(f, placed.get(f))
            return None if base is None else base + (a - f)
        return mapper(a)

    removed_data = [n for a, n in syms if not tva <= a < tend and not MARKER.search(n) and mapper(a) is None]
    used = set()
    for root, _d, files in os.walk(os.path.join(ROOT, "src")):
        for f in files:
            if f.endswith((".cpp", ".c")):
                prev = ""
                for line in open(os.path.join(root, f), encoding="utf-8", errors="replace"):
                    m = re.match(r"\s*INCLUDE_(?:ASM|RODATA)\([^,]+,\s*(\w+)\)", line)
                    if m and not (prev.startswith("#if") and "VERSION_" in prev):   # guarded ones are already handled
                        used.add(m.group(1))
                    if line.strip():
                        prev = line.strip()
    removed_funcs = [names[s] for s, p in placed.items() if p is None]
    print(f"  removed data: {len(removed_data)} symbols; changed-size data symbols: {len(mapper.unsure)}")
    for n in removed_data + removed_funcs:
        if n in used:
            print(f"  NEEDS #if VERSION_US: {n} is removed in PAL but the source includes it")
    for a in sorted(mapper.unsure):
        print(f"  unsure data placement: {names.get(a, hex(a))}")

    if not write:
        return ver, title, sha, ntsc, pal, mapper, code, unmatched
    if problems:
        sys.exit("not writing: add the overrides above first")
    outdir = os.path.join(ROOT, "config", ver)
    os.makedirs(outdir, exist_ok=True)

    # Symbols: every NTSC symbol (named or splat's auto names, which the source refers to) at its PAL address.
    attrs = {}
    for line in open(os.path.join(ROOT, "config", "symbol_addrs.txt"), encoding="utf-8"):
        m = re.match(r"\s*(\S+)\s*=\s*0x[0-9A-Fa-f]+\s*;(.*)$", line)
        if m:
            attrs[m.group(1)] = m.group(2).strip()
    changed = {names[s] for s, _e in unmatched}
    ntsc_addr = {n: a for a, n in syms}
    out, seen, seen_addr = [], set(), set()
    # A data name only the compiled code of a config/linked_cxx.txt unit has (a vtable in .gnu.linkonce.d, a C++
    # static) wasn't a symbol of NTSC's split: in the PAL split it would cut the asm data around it short (the
    # INCLUDE_RODATA that holds it in NTSC has no line for it). Data names stay only if NTSC's split knew them.
    labels, asm_names = ntsc_asm_names()
    known = asm_names | KNOWN
    for a, n in syms:
        if not tva <= a < tend and n not in known:
            continue
        # (lcxx.L<address>: the case labels scripts/asm_keep.py gives a kept function's jump table, a code label)
        if MARKER.search(n) or n in seen or n.startswith((".", "lcxx.")):
            continue
        p = map_addr(a)
        if n in overrides and not tva <= a < tend:     # data the content diff placed wrongly
            p = overrides[n]
        if p is None or p in seen_addr:
            continue
        seen.add(n), seen_addr.add(p)
        extra = attrs.get(n, "//type:func" if tva <= a < tend and a in set(funcs) else "")
        if n in changed:
            extra = re.sub(r"\s*size:0x[0-9A-Fa-f]+", "", extra)
        out.append((p, f"{n} = 0x{p:08X}; {extra}".rstrip()))
    for n, a in pal_only.items():
        out.append((a, f"{n} = 0x{a:08X};" + ("" if n.startswith("D_") else " //type:func")))
    out.sort()
    # Every data symbol gets its size, up to the next symbol. Splat makes a symbol wherever a data word or a
    # lui/%lo pair seems to point, and a word that isn't a pointer ("DBG\0" in be/belibrary's .data is 0x00474244)
    # hits a different place in each version: in NTSC it was the start of a symbol anyway, in PAL it splits one
    # and the rest of it is lost. A sized symbol keeps such an address inside it (the reference becomes sym + n).
    # The size is never more than the NTSC one, to the next label of NTSC's splat output (asm/): a jump table
    # splat moved into a function's asm has no symbol here, and swallowing it would move the string before it
    # into that function's file too.
    sized = (".data", ".rodata", ".sdata", ".lit4", ".lit8", ".gcc_except_table")
    for i, (a, line) in enumerate(out):
        sec = pal.section_of(a)
        if "type:func" in line or "size:" in line or sec is None or sec[0] not in sized or i + 1 == len(out):
            continue
        nxt = out[i + 1][0]
        if not (nxt > a and pal.section_of(nxt) == sec):
            continue
        size = nxt - a
        n = ntsc_addr.get(line.split(" =", 1)[0])
        if n is not None:
            j = bisect.bisect_right(labels, n)
            if j < len(labels):
                size = min(size, labels[j] - n)
        out[i] = (a, line + (" " if "//" in line else " //") + f"size:0x{size:X}")
    for i, (a, line) in enumerate(out):
        n = line.split(" =", 1)[0]
        if n in override_attrs:
            out[i] = (a, line + (" " if "//" in line else " //") + override_attrs[n])
    with open(os.path.join(outdir, "symbol_addrs.txt"), "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(line for _a, line in out) + "\n")

    # Splat config: the NTSC one with every file offset moved to the PAL address of the same place.
    def map_rom(rom):
        s = next((s for s in ntsc.sections if s[4] != "NOBITS" and s[1] and s[2] <= rom < s[2] + s[3]), None)
        if s is None:
            # Sections without an address (the .DVP.overlay VU microcode after .bss): the same-named PAL section.
            s = next((s for s in ntsc.sections if s[4] != "NOBITS" and not s[1] and s[2] <= rom < s[2] + s[3]), None)
            p = s and pal.by_name.get(s[0])
            return None if not p else p[2] + rom - s[2]
        p = map_addr(s[1] + rom - s[2])
        return None if p is None else pal.vram_to_rom(p)

    yaml = open(os.path.join(ROOT, "config", "ssx3_us.yaml"), encoding="utf-8").read()
    yaml = yaml.replace("name: SSX 3 (2003) (USA)", f"name: {title}")
    yaml = re.sub(r"sha1: \w+", f"sha1: {sha}", yaml, count=1)
    b = f"build/{ver}"
    for key, val in (("basename", "SLES_516.97"), ("target_path", pal_path), ("elf_path", f"{b}/SLES_516.97"),
                     ("base_path", "../../"), ("asm_path", f"{b}/asm"), ("build_path", f"{b}/obj"),
                     ("undefined_funcs_auto_path", f"{b}/undefined_funcs_auto.txt"),
                     ("undefined_syms_auto_path", f"{b}/undefined_syms_auto.txt"),
                     ("symbol_addrs_path", f"[ config/{ver}/symbol_addrs.txt, config/lib_symbol_addrs.txt ]")):
        yaml, n = re.subn(rf"^(\s+){key}: .*$", rf"\g<1>{key}: {val}", yaml, count=1, flags=re.M)
        assert n, key
    # Splat's own names for PAL addresses get a prefix, so they can't clash with the NTSC names the source uses.
    # Binary pieces (the DNAS import table's textbin) go under build/<version>/ too: in the shared assets/ the last
    # version configured would overwrite the others'.
    yaml = yaml.replace("  extensions_path:", f"  ld_script_path: {b}/SLES_516.97.ld\n  cache_path: {b}/.splache\n"
                                                f"  asset_path: {b}/assets\n"
                                                f"  symbol_name_format: {ver.upper()}_$VRAM\n"
                                                f"  symbol_name_format_no_rom: {ver.upper()}_$VRAM_$SEG\n"
                                                f"  extensions_path:", 1)
    # A file whose first symbols PAL removed starts at the first place before the next file's start that PAL kept.
    starts = sorted(int(x, 16) for x in re.findall(r"^\s*- \[0x([0-9A-Fa-f]+)", yaml, flags=re.M))

    def map_start(rom):
        end = starts[bisect.bisect_right(starts, rom)] if rom < starts[-1] else rom + 4
        for r in range(rom, end, 4):
            new = map_rom(r)
            if new is not None:
                return new
        return None

    lines, prev_rom, prev_ntsc, dropped = [], -1, -1, []
    for line in yaml.split("\n"):
        m = re.match(r"^(\s*- \[)0x([0-9A-Fa-f]+)(.*)$", line)
        if m:
            rom = int(m.group(2), 16)
            if m.group(3) == "]":                          # end of the file
                line = f"{m.group(1)}0x{len(pal.data):X}]"
            elif rom >= 0x1000:
                new = map_start(rom)
                # Two files at one NTSC offset (one of them empty) stay together; any other collision is dropped.
                if new is None or (new < prev_rom or new == prev_rom and rom != prev_ntsc) \
                        and not line.rstrip().endswith("bss]"):
                    dropped.append(line.strip() + ("" if new is None else f"  (-> 0x{new:x})"))
                    continue
                line = f"{m.group(1)}0x{new:x}{m.group(3)}"
                prev_rom, prev_ntsc = new, rom
        lines.append(line)
    # Units only this version has (port_overrides `segment =`), after the last entry that starts before them.
    for vram, typ, unit in new_segments:
        rom = pal.vram_to_rom(vram)
        at = max(i for i, l in enumerate(lines) if (m := re.match(r"^\s*- \[0x([0-9A-Fa-f]+),", l))
                 and int(m.group(1), 16) <= rom)
        indent = re.match(r"^(\s*)", lines[at]).group(1)
        lines.insert(at + 1, f"{indent}- [0x{rom:x}, {typ}, {unit}]  # {ver} only (port_overrides.txt)")
    with open(os.path.join(outdir, f"ssx3_{ver}.yaml"), "w", encoding="utf-8", newline="\n") as fh:
        fh.write(f"# Generated by scripts/pal_port.py {ver} --write from config/ssx3_us.yaml. Don't edit by hand.\n"
                 + "\n".join(lines))
    print(f"wrote config/{ver}/ssx3_{ver}.yaml ({len(dropped)} subsegments dropped) and symbol_addrs.txt ({len(out)})")
    for d in dropped:
        print("  dropped:", d)


if __name__ == "__main__":
    main()
