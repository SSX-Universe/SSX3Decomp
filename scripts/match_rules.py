"""Shared rules for deciding whether a decompiled function matches, from objdiff's JSON diff output.

Used by check_func.py (one function) and matching_report.py (every function).

A function matches when objdiff reports 100%, or when the only differences are:
  - the trailing nop that pads the retail function to an 8-byte boundary (part of the retail symbol's
    size but not of the compiled function's), or
  - the name of a data symbol: retail code still refers to unsplit data as D_XXXXXXXX (or jtbl_/lit_),
    while the C++ defines that data itself (a static table, a string literal, a vtable), or
  - a $gp-relative operand: retail shows a raw offset such as -0x2e2c(gp) (a .lit4 float constant or a
    small global), the C++ a section reference such as [.lit4](gp). The values are not compared, so
    check them by hand (the retail address is 0x004A30F0 plus the offset). The same goes for a $gp-relative
    immediate (`addiu v1, gp, 0x1ce0` vs. `addiu v1, gp, %gp_rel(symbol)`), the address of a small-data object.
  - a vtable reference written the same on both sides (`%hi(_vt$7cCamera)`): retail's is a symbol of the
    asm data, the C++'s its own vtable, which objdiff counts as different symbols.
  - a call written the same on both sides (`jal reset__10cPIDFilterf`): when the C++ unit emits its own copy
    of the called inline (#pragma implementation), objdiff counts the call's target as a different symbol
    from retail's, although symbol names are unique and the call is the same. Only a jal/j whose operand is
    one named symbol counts (no section references or offsets); the copy itself is checked as its own
    function.
  - a %lo immediate that splat left raw in the retail asm (it reuses an earlier %hi register, e.g.
    `addiu v0, a2, 0x2168`), where the C++ has `%lo(symbol)`: accepted only when the low 16 bits of the
    symbol's address in config/symbol_addrs.txt equal the immediate, so the linked code is identical.
  - two spellings of one address (`%lo(cBELibrary::missionInfo+0xC28)` against `%lo(D_0043FA88-0x50)`):
    compared by resolved address.
  - the same for a raw `lui rd, 0xNN` against `lui rd, %hi(symbol)`: accepted when 0xNN is the symbol's
    carry-adjusted high half (splat leaves a %hi raw when two branch paths share one lui).
"""
import re

VT_REF = re.compile(r"%(?:hi|lo)\(_vt\$[\w$]+\)")
# a call to one named function symbol (not a section, label or offset)
SAME_CALL = re.compile(r"^\s*(?:jal|j)\s+[A-Za-z_$][\w$]*\s*$")
DATA_SYM = re.compile(r"\b(?:D|jtbl|lit|literal)_[0-9A-Fa-f]{8}\b")


def rows(sym):
    out = []
    for r in sym.get("instructions", []):
        ins = r.get("instruction")
        out.append((ins["formatted"] if ins else "", r.get("diff_kind", "")))
    return out


GP_RAW = re.compile(r"-?0x[0-9a-fA-F]+\(gp\)")
# The C++ side of a $gp-relative operand: a section reference ([.lit4]+0x8(gp)) or, for a named small-data
# global such as cBXString::EmptyString, %gp_rel(symbol)(gp).
GP_SECTION = re.compile(r"(\[\.[a-z0-9]+\](\+0x[0-9a-fA-F]+)?|%gp_rel\([^)]*\))\(gp\)")
# The same as an immediate (the address of a small-data object: `addiu v1, gp, 0x1ce0` in retail,
# `addiu v1, gp, %gp_rel(symbol)` in the C++).
GP_RAW_IMM = re.compile(r"\bgp, -?0x[0-9a-fA-F]+\b")
GP_SECTION_IMM = re.compile(r"\bgp, (\[\.[a-z0-9]+\](\+0x[0-9a-fA-F]+)?|%gp_rel\([^)]*\))")


OWN_SECTION_REF = re.compile(r"%(?:hi|lo)\(\[\.[a-z0-9.]+\]")
RETAIL_NAMED_DATA = re.compile(r"%(?:hi|lo)\(([A-Za-z_$][\w$]*)(?:[+-]0x[0-9a-fA-F]+)?\)")


LO_SYM = re.compile(r"%lo\(([A-Za-z_$][\w$]*)([+-]0x[0-9a-fA-F]+)?\)")
HI_SYM = re.compile(r"%hi\(([A-Za-z_$][\w$]*)([+-]0x[0-9a-fA-F]+)?\)")
RAW_IMM_END = re.compile(r"(-?0x[0-9a-fA-F]+)$")
_sym_addrs = None


def _symbol_address(name):
    global _sym_addrs
    if _sym_addrs is None:
        import os
        _sym_addrs = {}
        cfg = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "config")
        for fname in ("symbol_addrs.txt", "undefined_syms_auto.txt"):
            try:
                for line in open(os.path.join(cfg, fname)):
                    m = re.match(r"\s*(\S+)\s*=\s*(0x[0-9A-Fa-f]+);", line)
                    if m:
                        _sym_addrs.setdefault(m.group(1), int(m.group(2), 16))
            except OSError:
                pass
    return _sym_addrs.get(name)


def _same_raw_lo(a, b):
    """`op rd, rs, 0xNNNN` on one side against `op rd, rs, %lo(symbol[+off])` on the other with the same low 16
    bits (splat leaves some retail %lo raw, and names some retail constants as symbols, e.g. D_108EC)."""
    if LO_SYM.search(a) and not LO_SYM.search(b):
        a, b = b, a
    m = LO_SYM.search(b)
    r = RAW_IMM_END.search(a.strip())
    if not m or not r or a[:r.start()].strip() != b[:m.start()].strip():
        return False
    addr = _symbol_address(m.group(1))
    if addr is None:
        return False
    if m.group(2):
        addr += int(m.group(2), 16)
    return (int(r.group(1), 16) & 0xFFFF) == (addr & 0xFFFF)


def _same_raw_hi(a, b):
    """`lui rd, 0xNN` on one side against `lui rd, %hi(symbol[+off])` on the other, where 0xNN is the symbol's
    carry-adjusted high half ((address + 0x8000) >> 16). splat leaves a %hi raw when one lui is shared by
    two branch paths and it can't pair it with a %lo."""
    if HI_SYM.search(a) and not HI_SYM.search(b):
        a, b = b, a
    m = HI_SYM.search(b)
    r = RAW_IMM_END.search(a.strip())
    if not m or not r or not a.strip().startswith("lui") or a[:r.start()].strip() != b[:m.start()].strip():
        return False
    addr = _symbol_address(m.group(1))
    if addr is None:
        return False
    if m.group(2):
        addr += int(m.group(2), 16)
    return (int(r.group(1), 16) & 0xFFFF) == (((addr + 0x8000) >> 16) & 0xFFFF)


SYM_OPERAND = re.compile(r"%(hi|lo)\(([A-Za-z_$][\w$:]*)([+-]0x[0-9a-fA-F]+)?\)")


def _resolve(name, off):
    """A symbol operand's address: objdiff prints static members demangled (cBELibrary::missionInfo), which GCC
    2.95 mangles as _10cBELibrary$missionInfo."""
    if "::" in name:
        cls, member = name.rsplit("::", 1)
        if "::" in cls:
            return None
        name = f"_{len(cls)}{cls}${member}"
    addr = _symbol_address(name)
    if addr is None:
        m = re.fullmatch(r"(?:D|lit|jtbl)_([0-9A-Fa-f]{8})", name)   # a splat placeholder is its own address
        if not m:
            return None
        addr = int(m.group(1), 16)
    return addr + (int(off, 16) if off else 0)


def _same_address(a, b):
    """The same instruction with two spellings of one address on the two sides, e.g. retail
    %lo(cBELibrary::missionInfo+0xC28) against %lo(D_0043FA88-0x50): compared by resolved address (the %hi
    by its carry-adjusted high half, the %lo by its low 16 bits)."""
    ma, mb = SYM_OPERAND.search(a), SYM_OPERAND.search(b)
    if not ma or not mb or ma.group(1) != mb.group(1):
        return False
    if a[:ma.start()].strip() != b[:mb.start()].strip() or a[ma.end():].strip() != b[mb.end():].strip():
        return False
    x, y = _resolve(ma.group(2), ma.group(3)), _resolve(mb.group(2), mb.group(3))
    if x is None or y is None:
        return False
    if ma.group(1) == "hi":
        return ((x + 0x8000) >> 16) & 0xFFFF == ((y + 0x8000) >> 16) & 0xFFFF
    return x & 0xFFFF == y & 0xFFFF


def _strip_syms(text):
    # $gp-relative operands: retail shows a raw offset, the C++ a section reference or %gp_rel(symbol).
    text = GP_SECTION.sub("gpsym(gp)", text)
    text = GP_SECTION_IMM.sub("gp, gpsym", text)
    text = GP_RAW_IMM.sub("gp, gpsym", text)
    text = re.sub(r"%(hi|lo|gp_rel)\([^)]*\)", r"%\1(sym)", text)
    return GP_RAW.sub("gpsym(gp)", text)


def compare(left, right):
    """left = retail symbol, right = compiled symbol (objdiff JSON). Returns (matched, percent, notes)."""
    pct = left.get("match_percent") or 0.0
    if right is None:
        return False, pct, []
    lr, rr = rows(left), rows(right)
    data_renames = set()

    def same_but_data_name(i):
        if i >= len(lr) or i >= len(rr):
            return False
        a, b = lr[i][0], rr[i][0]
        if a != b and _same_address(a, b):
            data_renames.add((SYM_OPERAND.search(a).group(0), SYM_OPERAND.search(b).group(0)))
            return True
        if _same_raw_hi(a, b):
            raw, sym = (a, b) if HI_SYM.search(b) else (b, a)
            data_renames.add((RAW_IMM_END.search(raw.strip()).group(1), HI_SYM.search(sym).group(0)))
            return True
        if _same_raw_lo(a, b):
            raw, sym = (a, b) if LO_SYM.search(b) else (b, a)
            data_renames.add((RAW_IMM_END.search(raw.strip()).group(1), LO_SYM.search(sym).group(0)))
            return True
        # the same vtable name on both sides: retail's _vt$ is a symbol of the asm data, the C++'s its own
        # (weak) vtable, so objdiff flags the row although the linked code is identical
        if a == b and VT_REF.search(a):
            return True
        # the same call on both sides, flagged only because the C++ object has its own copy of the callee
        if a == b and SAME_CALL.match(a):
            return True
        # retail names an object the C++ defines itself (or points inside a sized named object, splat's
        # name+0xNN) while the C++ refers to a section of its own object: a data rename like D_
        own_data = bool(OWN_SECTION_REF.search(b)) and bool(RETAIL_NAMED_DATA.search(a))
        if a == b or not (DATA_SYM.search(a) or GP_RAW.search(a) or GP_RAW_IMM.search(a) or own_data) \
                or _strip_syms(a) != _strip_syms(b):
            return False
        if own_data and not DATA_SYM.search(a):
            data_renames.add((RETAIL_NAMED_DATA.search(a).group(0), OWN_SECTION_REF.search(b).group(0) + "]"))
        elif DATA_SYM.search(a):
            m = re.search(r"%(?:hi|lo|gp_rel)\(([^)]*)\)", b)
            data_renames.add((DATA_SYM.search(a).group(0), m.group(1) if m else "?"))
        elif GP_RAW.search(a):
            m = GP_SECTION.search(b)
            data_renames.add((GP_RAW.search(a).group(0), m.group(0) if m else "?"))
        else:
            m = GP_SECTION_IMM.search(b)
            data_renames.add((GP_RAW_IMM.search(a).group(0), m.group(0) if m else "?"))
        return True

    def is_padding(i):
        return all(lr[j][0].strip() in ("nop", "") and (j >= len(rr) or not rr[j][0].strip())
                   for j in range(i, len(lr)))

    first_diff = next((i for i in range(max(len(lr), len(rr)))
                       if ((i < len(lr) and lr[i][1]) or (i < len(rr) and rr[i][1])) and not same_but_data_name(i)),
                      None)
    padded = pct < 100.0 and first_diff is not None and len(rr) <= len(lr) and is_padding(first_diff)
    # objdiff sometimes reports 0% without marking any row (seen for inline copies emitted with #pragma
    # implementation): then compare the rows themselves, allowing the trailing alignment nop.
    if first_diff is None and len(rr) < len(lr) and is_padding(len(rr)):
        padded = True
    matched = pct >= 100.0 or padded or (first_diff is None and len(lr) == len(rr))
    notes = []
    if padded:
        notes.append("only the trailing alignment nop differs")
    if matched and data_renames:
        notes.append("static data not linked yet: " + ", ".join(f"{t} = {c}" for t, c in sorted(data_renames)))
    return matched, pct, notes
