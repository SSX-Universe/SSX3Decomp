"""Which vtables the C++ build emits identically to retail.

A vtable is compiler output from its class declaration: it is emitted (weak, in a .gnu.linkonce section, where the
class's #pragma implementation is) whatever its constructor's state. It counts as matched when the C++ build's
copy (obj/current) has the same bytes and the same relocation targets as retail's (obj/target, from the asm piece).

Usage: python3 scripts/vtable_check.py [--list]
"""
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

ROOT = Path(__file__).resolve().parent.parent

# retail names a few runtime functions with placeholders; the C++ build calls them by their real names
ALIASES = {"func_00411530": "__pure_virtual"}


def _vtables(obj_dir):
    """name -> (bytes, {offset: (type, target)}) for every vtable a directory's objects define."""
    out = {}
    for path in sorted((ROOT / obj_dir).glob("*.o")):
        with open(path, "rb") as f:
            elf = ELFFile(f)
            symtab = elf.get_section_by_name(".symtab")
            if symtab is None:
                continue
            syms = list(symtab.iter_symbols())
            wanted = [s for s in syms if s.name.startswith(("_vt$", "_vt.")) and s["st_shndx"] not in ("SHN_UNDEF", "SHN_ABS")
                      and s["st_info"]["type"] in ("STT_OBJECT", "STT_NOTYPE") and s["st_size"] > 0]
            if not wanted:
                continue
            # function symbols by (section, offset), to name a relocation against a section symbol (MIPS REL: the
            # addend is the word in the data)
            at = {}
            for s in syms:
                if s.name and s["st_info"]["type"] in ("STT_FUNC", "STT_NOTYPE", "STT_OBJECT") and isinstance(s["st_shndx"], int):
                    key = (s["st_shndx"], s["st_value"])
                    if key not in at or s["st_info"]["bind"] == "STB_GLOBAL":
                        at[key] = s.name
            relocs = {}
            for sec in elf.iter_sections():
                if isinstance(sec, RelocationSection):
                    relocs.setdefault(sec["sh_info"], []).append(sec)
            for s in wanted:
                sec = elf.get_section(s["st_shndx"])
                start, size = s["st_value"], s["st_size"]
                raw = sec.data()
                data = bytearray(raw[start:start + size])
                rel = {}
                for rsec in relocs.get(s["st_shndx"], ()):
                    for r in rsec.iter_relocations():
                        off = r["r_offset"]
                        if not start <= off < start + size:
                            continue
                        sym = syms[r["r_info_sym"]]
                        name = sym.name
                        if sym["st_info"]["type"] == "STT_SECTION" or not name:
                            addend = int.from_bytes(raw[off:off + 4], "little") if not r.is_RELA() else r["r_addend"]
                            name = at.get((sym["st_shndx"], addend), "%s+%#x" % (elf.get_section(sym["st_shndx"]).name, addend))
                        rel[off - start] = (r["r_info_type"], ALIASES.get(name, name), None)
                        data[off - start:off - start + 4] = bytes(4)  # the relocated word: compared by target
                if s.name not in out or s["st_info"]["bind"] == "STB_GLOBAL":
                    out[s.name] = (bytes(data), rel)
    return out


def identical_vtables():
    """The names of the vtables the C++ build emits with retail's bytes and relocations."""
    current, target = _vtables("obj/current"), _vtables("obj/target")
    same = set()
    for name, (data, rel) in current.items():
        if name not in target:
            continue
        tdata, trel = target[name]
        if tdata[:len(data)] != data or any(tdata[len(data):]):  # retail's label may run over trailing padding
            continue
        if {o: (t, n) for o, (t, n, _) in rel.items()} != {o: (t, n) for o, (t, n, _) in trel.items()}:
            continue
        same.add(name)
    return same


if __name__ == "__main__":
    cur, tgt = _vtables("obj/current"), _vtables("obj/target")
    same = identical_vtables()
    print(f"{len(tgt)} retail vtables, {len(cur)} emitted by the C++ build, {len(same)} identical")
    if "--list" in sys.argv:
        for n in sorted(set(tgt) - same):
            print("  differs" if n in cur else "  not emitted", n)
