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
# Second out-of-line copies of header inlines carry a placeholder name in their unit (config/copy_names.txt); a
# vtable emitted in that unit points at the copy, so compare it as the real name. Which unit's weak vtable is read
# first depends only on file names.
for _line in (ROOT / "config" / "copy_names.txt").read_text().splitlines():
    _fields = _line.split("#", 1)[0].split()
    if len(_fields) == 3:
        ALIASES[_fields[2]] = _fields[1]


def _vtables(obj_dir, to_section_end=False):
    """name -> (bytes, {offset: (type, target)}, label size) for every vtable a directory's objects define. With
    to_section_end the bytes run on past the label (retail labels can split a vtable or run over what follows it)."""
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
                label_size = size
                if to_section_end:
                    size = len(raw) - start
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
                    out[s.name] = (bytes(data), rel, label_size)
    return out


def identical_vtables():
    """The names of the vtables the C++ build emits with retail's bytes and relocations."""
    current, target = _vtables("obj/current"), _vtables("obj/target", to_section_end=True)
    same = set()
    for name, (data, rel, _) in current.items():
        if name not in target:
            continue
        tdata, trel, tsize = target[name]
        n = len(data)
        # retail's bytes over the C++ vtable's length; past it, retail's label may hold padding or the data that
        # follows (strings, the next label's start), but no further function slots
        # an unlabelled vtable may follow inside retail's label: it starts with the zero header and a zero delta
        next_vtable = tdata[n:n + 12] == bytes(12) and n + 12 in trel
        if tdata[:n] != data or (not next_vtable and any(n <= o < tsize for o in trel)):
            continue
        if {o: (t, f) for o, (t, f, _) in rel.items()} != {o: (t, f) for o, (t, f, _) in trel.items() if o < n}:
            continue
        same.add(name)
    return same


if __name__ == "__main__":
    cur, tgt = _vtables("obj/current"), _vtables("obj/target", to_section_end=True)
    same = identical_vtables()
    print(f"{len(tgt)} retail vtables, {len(cur)} emitted by the C++ build, {len(same)} identical")
    if "--list" in sys.argv:
        for n in sorted(set(tgt) - same):
            print("  differs" if n in cur else "  not emitted", n)
