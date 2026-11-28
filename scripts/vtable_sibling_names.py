"""python3 scripts/vtable_sibling_names.py   proposals on stdout: address, new name, current name, vtable count.
Apply only the ones whose function is in exactly one vtable (a shared one may belong to an unnamed base).

Name func_ vtable slots from sibling PS2 vtables.
For each named vtable _vt$<len><Class> (whole-class vtables only), list its slots. Two vtables are relatives when
they agree (by method name) on >= MINAGREE named slots at the same positions and disagree on none.
A func_ at slot s of vtable V gets method name m if every relative's slot s that is named says m.
Owner class: the vtable V; a func_ that sits in several named vtables is only named if all of them give the same
method and it is proposed for the class with the fewest slots (the most basic)."""
import re, struct, sys, collections
sys.path.insert(0, 'scripts')
import vtable_slots as vs
MINAGREE = 4
data = open(vs.ELF, 'rb').read()
by_addr, by_name = vs.symbols()
vts = {}
for n, a in by_name.items():
    m = re.fullmatch(r'_vt\$(\d+)(\w+)', n)
    if m and len(m.group(2)) == int(m.group(1)):
        vts[m.group(2)] = [fn for _, _, fn in vs.slots(data, a)]
def meth(sym):
    if sym is None or sym.startswith('func_') or sym.startswith('__pure'): return None
    m = re.match(r'(_\$_|[A-Za-z_]\w*?)__C?\d', sym)
    return m.group(1) if m else None
def suffix(sym):
    m = re.match(r'([A-Za-z_]\w*?)__(C?)(\d+)', sym)
    if not m: return None
    n = int(m.group(3)); rest = sym[m.end():]
    return m.group(1), m.group(2), rest[n:]
names = {c: [by_addr.get(fn) for fn in sl] for c, sl in vts.items()}
rel = collections.defaultdict(list)
cl = list(vts)
for i, a in enumerate(cl):
    for b in cl[i+1:]:
        na, nb = names[a], names[b]
        agree = dis = 0
        for x, y in zip(na, nb):
            mx, my = meth(x), meth(y)
            if mx and my:
                if mx == my: agree += 1
                else: dis += 1
        if agree >= MINAGREE and dis == 0:
            rel[a].append(b); rel[b].append(a)
props = collections.defaultdict(set)   # fn -> {(class, newname)}
for c, sl in vts.items():
    for s, fn in enumerate(sl):
        cur = by_addr.get(fn)
        if cur is not None and not cur.startswith('func_'): continue
        cands = set()
        for r in rel[c]:
            if s < len(names[r]):
                y = names[r][s]
                if meth(y) and meth(y) != '_$_': cands.add(y)
        ms = {meth(y) for y in cands}
        if len(ms) != 1: continue
        sfx = {suffix(y)[1:] for y in cands if suffix(y)}
        if len(sfx) != 1: continue
        const, args = sfx.pop()
        new = f"{ms.pop()}__{const}{len(c)}{c}{args}"
        props[fn].add((len(sl), c, new))
for fn, ps in sorted(props.items()):
    ps = sorted(ps)
    mset = {p[2].split('__')[0] for p in ps}
    if len(mset) != 1: continue
    cur = by_addr.get(fn, f'func_{fn:08X}')
    print(f"0x{fn:08X}\t{ps[0][2]}\t{cur}\t{len(ps)} vtables")
