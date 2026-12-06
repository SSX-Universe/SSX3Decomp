#!/usr/bin/env python3
"""Print a class's vtable from the PSP debug build (run from the repo root).

    python3 scripts/psp_vtable.py <class> [shift]

The PSP map lists "<class> virtual table" symbols; the entries are read from ssxd_dvd.prx (8 bytes each: a
delta word, then the function pointer, as in the PS2's GCC 2.95 vtables). The map address is usually not the
table's first entry and the offset differs per class (often -48 entries, +22 for the tWPInGameData classes):
pass `shift` (in entries) and line the output up against `scripts/vtable_slots.py <class>` on slots that
already have names. Name a PS2 slot only when the named slots on both sides of it agree with the PSP table.
"""
import struct,re,sys,bisect
P='disc_psp/USRDIR/old/ssxd_dvd.prx'; M='disc_psp/USRDIR/old/ssxd_dvd.map'
d=open(P,'rb').read()
phoff,=struct.unpack_from('<I',d,0x1c); phentsize,phnum=struct.unpack_from('<HH',d,0x2a)
segs=[]
for i in range(phnum):
    t,off,va,pa,fs,ms=struct.unpack_from('<6I',d,phoff+i*phentsize)
    if t==1: segs.append((va,off,fs))
def rd(a):
    for va,off,fs in segs:
        if va<=a<va+fs: return struct.unpack_from('<I',d,off+a-va)[0]
funcs={};vts={}
for l in open(M,errors='ignore'):
    m=re.match(r'\s*([0-9a-f]{8}) ([0-9a-f]{8})\s+\d+\s+(\S.*)$',l)
    if not m: continue
    a=int(m.group(1),16);n=m.group(3).strip()
    if n.endswith(' virtual table'): vts[n[:-14]]=(a,int(m.group(2),16))
    elif '(' in n and a not in funcs: funcs[a]=n
def table(cls):
    a,sz=vts[cls]
    return [funcs.get(rd(a+i),hex(rd(a+i) or 0)) for i in range(0,sz,4)]
if __name__=="__main__":
    sh=int(sys.argv[2]) if len(sys.argv)>2 else 0
    a,sz=vts[sys.argv[1]]
    for i in range(sz//8):
        p=rd(a+sh*8+8*i+4)
        print(i,funcs.get(p,hex(p or 0)))
    sys.exit()
    for i,n in enumerate(table(sys.argv[1])): print(i,n)
