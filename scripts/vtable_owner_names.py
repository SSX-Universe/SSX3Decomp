"""python3 scripts/vtable_owner_names.py   proposals on stdout: D_ address, _vt$ name, which of ctor/dtor agree.

Propose _vt$ names for unnamed vtables from named constructors/destructors.
A destructor's first stored vtable and a constructor's last stored vtable is the class's own one
(base constructors run first; destructors reset their own vtable before calling the base's).
Only stores through the function's this register (a0 or the register a0 was copied to) count."""
import re, glob, os, collections, sys
sys.path.insert(0, 'scripts')
import vtable_slots as vs
by_addr, by_name = vs.symbols()
props = collections.defaultdict(set)
byclass = collections.defaultdict(set)
for p in glob.glob('asm/nonmatchings/*/*/*.s') + glob.glob('asm/nonmatchings/*/*/*/*.s'):
    sym = os.path.basename(p)[:-2]
    m = re.match(r'(__|_\$_)(\d+)(\w+)', sym)
    if not m: continue
    n = int(m.group(2)); cls = m.group(3)[:n]
    if len(m.group(3)) < n: continue
    kind = 'dtor' if m.group(1) == '_$_' else 'ctor'
    lines = [l for l in open(p, errors='replace') if '/* ' in l]
    thisregs = {'$a0'}
    regval = {}
    stores = []
    for l in lines:
        ins = l.split('*/', 1)[1].strip()
        mm = re.match(r'daddu\s+(\$\w+), \$a0, \$zero', ins)
        if mm: thisregs.add(mm.group(1))
        mm = re.match(r'addiu\s+(\$\w+), \$\w+, %lo\((D_[0-9A-F]{8}|_vt\$\w+)\)', ins)
        if mm: regval[mm.group(1)] = mm.group(2)
        mm = re.match(r'sw\s+(\$\w+), (0x[0-9A-F]+|0)\((\$\w+)\)', ins)
        if mm and mm.group(1) in regval and mm.group(3) in thisregs:
            stores.append((regval[mm.group(1)], mm.group(2)))
    if not stores: continue
    own = stores[0] if kind == 'dtor' else stores[-1]
    single = len({o for _, o in stores}) == 1
    props[own[0]].add((cls, kind, single))
    byclass[cls].add((kind, own[0]))
for vt, owners in sorted(props.items()):
    if not vt.startswith('D_'): continue
    classes = {c for c, k, s in owners}
    if len(classes) != 1: continue
    c = classes.pop()
    if f'_vt${len(c)}{c}' in by_name: continue
    if len({v for k, v in byclass[c]}) != 1: continue      # ctor and dtor disagree
    kinds = {k for _, k, s in owners}
    if not (all(s for _, _, s in owners) or kinds == {'ctor', 'dtor'}): continue
    if c[0] not in 'c': continue                             # t2Vector etc.: not a class with a vtable
    print(vt, f'_vt${len(c)}{c}', sorted(kinds))
