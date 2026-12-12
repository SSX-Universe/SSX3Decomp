#!/usr/bin/env python3
"""Compiles many source variants of one function in a single compiler run, outside the build tree, and compares
each with the retail code. For leaf functions where only the statement, declaration or operand order is in doubt.

Write a small driver next to your notes (not in the repo):

    import sys; sys.path.insert(0, "scripts"); import permute_func as perm
    variants = [("name", "int FN(int x, int y) {\n ... \n}\n"), ...]   # FN is replaced per variant
    scored, target = perm.run("obj/target/shpgetoffset.o", "SHAPEI_pixeloffset16", variants, prelude='#include "shape.h"')
    perm.show(target, scored[0][2])          # scored is sorted, best first; a diff of 0 is a byte-for-byte candidate

About 150 variants compile per second. A diff of 0 here still has to be confirmed with scripts/check_func.py."""
import subprocess, re, os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CC = ROOT + "/tools/cc/eegcc-2.95.3-V1.36-vecmark"
HERE = os.path.join(ROOT, "rtl_dumps")
os.makedirs(HERE, exist_ok=True)

def disasm(obj):
    out = subprocess.run(["mips-linux-gnu-objdump", "-d", "-r", "-z", "-M", "gpr-names=n32", obj], capture_output=True, text=True).stdout
    funcs = {}; cur = None
    for l in out.split("\n"):
        m = re.match(r"^[0-9a-f]+ <(.+)>:$", l)
        if m: cur = m.group(1); funcs[cur] = []; continue
        m = re.match(r"^\s*([0-9a-f]+):\s+([0-9a-f]{8})\s+(.*)$", l)
        if m and cur is not None:
            funcs[cur].append(m.group(3).strip()); continue
        m = re.match(r"^\s*[0-9a-f]+: (R_MIPS\S+)\s+(.*)$", l)
        if m and cur is not None and funcs[cur]:
            funcs[cur][-1] += "  {" + m.group(1) + "}"
    return funcs

def norm(lines):
    L = [re.sub(r"\s+", " ", re.sub(r"<[^>]*>", "", x)).strip() for x in lines]
    # branch targets: keep relative by replacing absolute hex target with offset from function start is hard; strip trailing nops only
    while L and L[-1] == "nop": L.pop()
    return L

def rel(lines):
    """make branch targets function-relative (objdump prints absolute addresses within the section)"""
    return lines

def run(target_obj, symbol, variants, prelude="", lang="c++", cflags="", batch=400, quiet=False):
    tf = disasm(target_obj)
    if symbol not in tf: raise SystemExit("no symbol " + symbol + " in target; have " + ", ".join(list(tf)[:20]))
    results = []
    for b0 in range(0, len(variants), batch):
        chunk = variants[b0:b0 + batch]
        ext = ".cpp" if lang == "c++" else ".c"
        src = os.path.join(HERE, "perm_tmp" + ext)
        with open(src, "w") as f:
            f.write(prelude + "\n")
            for i, (name, body) in enumerate(chunk):
                f.write(body.replace("FN", "pv_%d" % (b0 + i)) + "\n")
        x = ["-xc++", "-fno-exceptions", "-fno-rtti", "-fforce-addr"] if lang == "c++" else []
        cmd = ["wine", CC + "/bin/ee-gcc2953.exe"] + x + ["-c", "-I" + ROOT + "/include", "-I" + ROOT + "/src", "-isystem", ROOT + "/include/sdk/ee", "-isystem", ROOT + "/include/gcc", "-B" + CC + "/lib/gcc-lib/ee/2.95.3/", "-O2", "-DVERSION_US", "-DSKIP_ASM"] + cflags.split() + [src, "-S", "-o", src + ".s"]
        env = dict(os.environ, WINEPREFIX=os.environ.get("WINEPREFIX", os.path.expanduser("~/.wine-pool/" + os.path.basename(ROOT))), WINEDEBUG="-all")
        r = subprocess.run(cmd, capture_output=True, text=True, env=env, cwd=HERE)
        if r.returncode != 0 or not os.path.exists(src + ".s"):
            print("COMPILE FAILED", r.stderr[-1500:]); return results
        r = subprocess.run(["mips-linux-gnu-as", "-no-pad-sections", "-EL", "-march=5900", "-mabi=eabi", "-I" + ROOT + "/include", src + ".s", "-o", src + ".o"], capture_output=True, text=True)
        if r.returncode != 0: print("AS FAILED", r.stderr[-800:]); return results
        of = disasm(src + ".o")
        for i, (name, body) in enumerate(chunk):
            key = [k for k in of if k.startswith("pv_%d__" % (b0 + i)) or k == "pv_%d" % (b0 + i)]
            if not key: continue
            results.append((name, of[key[0]]))
        os.remove(src + ".s")
    # compare; branch targets are absolute, so compare with targets rewritten relative to function start
    def relz(lines):
        out = []
        base = None
        for l in lines:
            out.append(l)
        return out
    T = norm(tf[symbol])
    def strip_addr(L):
        # replace branch target absolute hex (last operand of b* insns) with relative index: need addresses; approximate by removing them
        return [re.sub(r"^(b\w*|j|jal)(\s.*?)?\b[0-9a-f]{2,8}$", lambda m: m.group(1) + (m.group(2) or " "), x) for x in L]
    Ts = strip_addr(T)
    scored = []
    for name, lines in results:
        Ls = strip_addr(norm(lines))
        import difflib
        d = 0 if Ls == Ts else max(1, int(round((1 - difflib.SequenceMatcher(None, Ls, Ts, autojunk=False).ratio()) * 100)))
        scored.append((d, name, Ls))
    scored.sort(key=lambda z: z[0])
    if not quiet:
        print("target insns:", len(Ts), " variants:", len(scored))
        for d, name, Ls in scored[:8]:
            print("  diff %3d  len %3d  %s" % (d, len(Ls), name))
    return scored, Ts

def show(Ts, Ls):
    n = max(len(Ts), len(Ls))
    for i in range(n):
        a = Ts[i] if i < len(Ts) else ""; b = Ls[i] if i < len(Ls) else ""
        print("%s %-34s | %s" % ("  " if a == b else "!!", a, b))
