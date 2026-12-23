#!/usr/bin/env python3
"""Check that every global variable has one declaration whose type matches its definition.

GCC 2.95 links `extern int* x;` against `int x[4];` without a word, and a C++ `extern int x;` against a C
`int x;`. A native toolchain where a variable's symbol encodes its type (clang/MSVC x64, SSX Universe's build)
refuses both. This script reads the SKIP_ASM build (every C/C++ unit the build compiles, preprocessed with the
host cpp in C or C++ mode and the EE compiler's predefined macros, -DSKIP_ASM -DVERSION_US) and collects every
namespace-scope variable declaration and definition, plus block-scope `extern` declarations inside functions.

Each type is normalised (whitespace, `struct`/`class` keywords, simple typedefs, `const` placement, integer
spellings, `[]` vs `[N]`) and compared:

  TYPE      a declaration's type differs from the definition (or, with no definition, from another
            declaration): array vs pointer, element type, inner bounds, enum vs int, bool vs int, ...
  CONST     const on one side only
  LINKAGE   C linkage on one side, C++ on the other (a .c unit, or an extern "C" block/prefix)
  INTERNAL  a const definition in a .cpp that doesn't see an extern declaration, so it has internal linkage,
            while another unit declares it extern
  BOUND     `T x[]` against `T x[N]` (not an error; the header should give the full bound) -- only with -v
  MULTI     declared in more than one file, e.g. a header plus local externs in .cpp files
  LOCAL     defined in C/C++, but other units declare it only by local externs in .cpp/.c files (no header)
  UNCHECKED the defining unit sees no declaration of it, while other units declare it

Usage:
    python3 scripts/decl_check.py                  report (problems first, then counts)
    python3 scripts/decl_check.py --summary        counts only
    python3 scripts/decl_check.py --only TYPE,CONST,LINKAGE,INTERNAL
    python3 scripts/decl_check.py --name gMedalsInfo   everything known about one variable
    python3 scripts/decl_check.py -v               also BOUND notes
Needs build.ninja (python3 configure.py -a) to know which units are compiled. Exit status 1 if any TYPE,
CONST, LINKAGE or INTERNAL problem is found.
"""
import argparse
import os
import re
import subprocess
import sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))

EE_DEFINES = ("__mips64 __MIPSEL__ __MIPSEL __mips_single_float R5900 __mips__ MIPSEL __R5900__ _R5900 "
              "__mips_eabi mips ___mips __OPTIMIZE__ _MIPSEL ___mips__ __R5900 _mips").split()
EE_VALUED = {"__mips": "3", "__GNUC__": "2", "__GNUC_MINOR__": "95", "__SIZE_TYPE__": "unsigned",
             "__PTRDIFF_TYPE__": "int", "__LONG_MAX__": "9223372036854775807L", "__WCHAR_TYPE__": "int"}
INCLUDES = ["-Iinclude", "-Isrc", "-isystem", "include/sdk/ee", "-isystem", "include/gcc"]

TOKEN_RE = re.compile(r'''
    (?P<ws>\s+)
  | (?P<str>"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*')
  | (?P<num>\.?\d(?:[eEpP][+-]|[\w.])*)
  | (?P<id>[A-Za-z_$][\w$]*)
  | (?P<op>::|->\*?|\.\.\.|<<=|>>=|<<|>>|[-+*/%&|^!=<>]=|&&|\|\||\+\+|--|[{}()\[\];,<>=*&~!?:.+\-/%|^#])
''', re.X)

STORAGE = {"extern", "static", "inline", "virtual", "explicit", "register", "mutable", "friend", "auto"}
CV = {"const", "volatile"}
TAGS = {"struct", "class", "union", "enum", "typename"}
INT_WORDS = {"unsigned", "signed", "short", "long", "int", "char"}


def preprocess(path):
    is_c = path.endswith(".c")
    cmd = ["cpp", "-undef", "-nostdinc", "-x", "c" if is_c else "c++", "-DSKIP_ASM", "-DVERSION_US"]
    cmd += ["-D" + d for d in EE_DEFINES] + ["-D%s=%s" % kv for kv in EE_VALUED.items()]
    if not is_c:
        cmd += ["-U__cplusplus", "-D__cplusplus=1", "-D__GNUG__=2"]
    cmd += INCLUDES + [path]
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, errors="replace")
    return r.stdout


def tokenize(text):
    """Tokens as (kind, value, file, line); line markers set file/line."""
    toks = []
    cur_file, cur_line = "?", 1
    for raw in text.split("\n"):
        if raw.startswith("# ") or raw.startswith("#line"):
            m = re.match(r'#(?:line)?\s*(\d+)\s+"([^"]*)"', raw)
            if m:
                cur_line, cur_file = int(m.group(1)), os.path.normpath(m.group(2))
            continue
        if raw.startswith("#"):          # #pragma etc.
            cur_line += 1
            continue
        pos = 0
        while pos < len(raw):
            m = TOKEN_RE.match(raw, pos)
            if not m:
                pos += 1
                continue
            pos = m.end()
            kind = m.lastgroup
            if kind == "ws":
                continue
            toks.append((kind, m.group(kind), cur_file, cur_line))
        cur_line += 1
    return toks


def matching(toks, i, open_, close):
    """Index of the token closing the bracket at toks[i]."""
    depth = 0
    for j in range(i, len(toks)):
        v = toks[j][1]
        if v == open_:
            depth += 1
        elif v == close:
            depth -= 1
            if depth == 0:
                return j
    return len(toks) - 1


def split_top(seq, sep):
    """Split a token list at `sep` tokens outside (), [], {} and template <>."""
    parts, cur, depth = [], [], 0
    for t in seq:
        v = t[1]
        if v in "([{":
            depth += 1
        elif v in ")]}":
            depth -= 1
        if v == sep and depth == 0:
            parts.append(cur)
            cur = []
        else:
            cur.append(t)
    parts.append(cur)
    return parts


def eval_dim(toks):
    s = " ".join(t[1] for t in toks)
    s2 = re.sub(r"(\d)[uUlL]+\b", r"\1", s)
    if re.fullmatch(r"[\d\s+\-*/()xXa-fA-F<>]*", s2):
        try:
            return str(int(eval(s2.replace("/", "//"))))
        except Exception:
            pass
    return s


class Entry:
    __slots__ = ("name", "kind", "type", "const", "clink", "file", "line", "unit", "internal", "inblock")

    def __init__(self, **kw):
        for k, v in kw.items():
            setattr(self, k, v)

    @property
    def where(self):
        return "%s:%d" % (self.file, self.line)


class Unit:
    def __init__(self, path):
        self.path = path
        self.is_c = path.endswith(".c")
        self.typedefs = {}
        self.entries = []
        self.seen_extern = {}        # name -> C linkage of its first declaration so far (const and C linkage carry over)

    # ---- types -------------------------------------------------------------
    def base_type(self, spec):
        words = [t[1] for t in spec if t[1] not in STORAGE and t[1] not in TAGS and t[1] not in CV]
        words = [w for w in words if w != '"C"']
        const = any(t[1] == "const" for t in spec)
        if words and all(w in INT_WORDS for w in words):
            ws = sorted(words)
            unsigned = "unsigned" in ws
            if "char" in ws:
                b = "unsigned char" if unsigned else ("signed char" if "signed" in ws else "char")
            elif "short" in ws:
                b = "unsigned short" if unsigned else "short"
            elif ws.count("long") >= 2:
                b = "unsigned long long" if unsigned else "long long"
            elif "long" in ws:
                b = "unsigned long" if unsigned else "long"
            else:
                b = "unsigned int" if unsigned else "int"
            return b, const
        b = " ".join(words)
        b = re.sub(r"\s*::\s*", "::", b)
        b = re.sub(r"\s*([<>,])\s*", r"\1", b)
        return b, const

    def resolve(self, base, const, ptrs, arrays, depth=0):
        """Expand a typedef'd base: returns (base, const, ptrs, arrays)."""
        if depth < 8 and base in self.typedefs:
            tbase, tconst, tptrs, tarrays = self.typedefs[base]
            # the declarator's own pointers apply to the typedef'd type; const on the typedef name applies to it
            if const and tptrs:
                tptrs = tptrs[:-1] + [tptrs[-1] + "c"]
                const = False
            elif const:
                tconst = True
            if tarrays and ptrs:
                return base, const, ptrs, arrays   # pointer to typedef'd array: leave as is
            return self.resolve(tbase, tconst or const, tptrs + ptrs, arrays + tarrays, depth + 1)
        return base, const, ptrs, arrays

    def declarator(self, toks):
        """Parse a declarator: (name, ptrs, arrays, fnsig) or None for a function declaration."""
        ptrs = []
        i = 0
        while i < len(toks) and toks[i][1] in ("*", "&", "const", "volatile"):
            v = toks[i][1]
            if v in ("*", "&"):
                ptrs.append(v)
            elif v == "const" and ptrs:
                ptrs[-1] += "c"
            i += 1
        rest = toks[i:]
        if not rest:
            return None
        fnsig = None
        if rest[0][1] == "(":
            # (*name)(params) or (*name[N])(params)
            j = matching(rest, 0, "(", ")")
            inner = rest[1:j]
            after = rest[j + 1:]
            sub = self.declarator(inner)
            if sub is None or not after or after[0][1] != "(":
                return None
            name, iptrs, iarr, _ = sub
            k = matching(after, 0, "(", ")")
            fnsig = "fn(" + ",".join(self.param_type(p) for p in split_top(after[1:k], ",")) + ")"
            return name, ptrs, iarr, (fnsig, iptrs)
        # qualified name
        name_toks = []
        while rest and (rest[0][0] == "id" or rest[0][1] == "::") and rest[0][1] not in CV:
            name_toks.append(rest[0][1])
            rest = rest[1:]
        if not name_toks:
            return None
        name = "".join(name_toks)
        arrays = []
        while rest and rest[0][1] == "[":
            j = matching(rest, 0, "[", "]")
            arrays.append(eval_dim(rest[1:j]) if j > 1 else "")
            rest = rest[j + 1:]
        if rest and rest[0][1] == "(":
            return None          # function declaration (or a constructor-style definition, missed)
        return name, ptrs, arrays, fnsig

    def param_type(self, p):
        """A function-pointer parameter's type without its name."""
        words = [t[1] for t in p]
        if len(words) >= 2 and p[-1][0] == "id" and words[-1] not in INT_WORDS | CV | {"void", "float", "double", "bool"} \
                and words[-2] not in TAGS:
            words = words[:-1]
        return " ".join(words).replace(" *", "*")

    def type_string(self, spec, decl):
        base, const = self.base_type(spec)
        name, ptrs, arrays, fnsig = decl
        if fnsig:
            sig, iptrs = fnsig
            base, const, ptrs2, _ = self.resolve(base, const, list(ptrs), [])
            ret = base + ("" if not const else " const") + "".join(ptrs2)
            s = "(%s %s)" % (ret, sig) + "".join(iptrs)
            top_const = bool(iptrs) and iptrs[-1].endswith("c")
            return s, arrays, top_const
        base, const, ptrs, arrays = self.resolve(base, const, list(ptrs), list(arrays))
        # top-level constness: of the object itself
        if ptrs:
            top_const = ptrs[-1].endswith("c")
        else:
            top_const = const
        s = base + (" const" if const and ptrs else "") + "".join(ptrs)
        return s, arrays, top_const

    # ---- walking -----------------------------------------------------------
    def walk(self, toks):
        i, n = 0, len(toks)
        scope = []        # entries: ("ns", name) / ("C",) / ("other",)
        stmt = []
        while i < n:
            kind, v, f, ln = toks[i]
            at_file_scope = all(s[0] in ("ns", "C") for s in scope)
            if not at_file_scope:
                i += 1
                continue
            if v == "}":
                if scope:
                    scope.pop()
                stmt = []
                i += 1
                continue
            if v == "namespace" and not stmt:
                j = i + 1
                nm = ""
                while toks[j][1] != "{" and toks[j][1] != ";" and toks[j][1] != "=":
                    nm += toks[j][1]
                    j += 1
                if toks[j][1] == "{":
                    scope.append(("ns", nm))
                    i = j + 1
                    continue
            if v == "extern" and not stmt and i + 2 < n and toks[i + 1][1] in ('"C"', '"C++"') and toks[i + 2][1] == "{":
                scope.append(("C",) if toks[i + 1][1] == '"C"' else ("ns", ""))
                i += 3
                continue
            if v == ";":
                self.statement(stmt, scope)
                stmt = []
                i += 1
                continue
            if v == "{":
                # class/enum body inside a declaration, an initializer, or a function body
                prev = stmt[-1][1] if stmt else ""
                is_init = "=" in [t[1] for t in stmt]
                tag_body = any(t[1] in ("struct", "class", "union", "enum") for t in stmt) and not any(
                    t[1] == "(" for t in stmt)
                j = matching(toks, i, "{", "}")
                if is_init or tag_body:
                    stmt.append((kind, "{...}", f, ln))
                    i = j + 1
                    continue
                if prev == ")" or prev in ("const",) or (stmt and stmt[0][1] == "template"):
                    # function body: scan it for block-scope externs, then drop the statement
                    self.block_externs(toks[i + 1:j], scope)
                    stmt = []
                    i = j + 1
                    continue
                # anything else (e.g. `asm` blocks): skip
                stmt = []
                i = j + 1
                continue
            stmt.append(toks[i])
            i += 1

    def block_externs(self, body, scope):
        k = 0
        start = True
        while k < len(body):
            v = body[k][1]
            if start and v == "extern" and (k + 1 < len(body) and body[k + 1][1] != '"C"'):
                j = k
                while j < len(body) and body[j][1] != ";":
                    j += 1
                self.statement(body[k:j], scope, inblock=True)
                k = j + 1
                start = True
                continue
            start = v in (";", "{", "}")
            k += 1

    def statement(self, stmt, scope, inblock=False):
        if not stmt:
            return
        words = [t[1] for t in stmt]
        if words[0] in ("template", "using", "asm", "__asm__", "friend", "static_assert"):
            return
        clink = self.is_c or any(s[0] == "C" for s in scope)
        if words[0] == "extern" and len(words) > 1 and words[1] in ('"C"', '"C++"'):
            clink = words[1] == '"C"'
        nsname = "::".join(s[1] for s in scope if s[0] == "ns" and s[1])
        if "typedef" in words:
            self.typedef(stmt)
            return
        if "operator" in words:
            return
        # attributes
        clean = []
        k = 0
        while k < len(stmt):
            if stmt[k][1] in ("__attribute__", "__attribute"):
                k += 1
                if k < len(stmt) and stmt[k][1] == "(":
                    k = matching(stmt, k, "(", ")") + 1
                continue
            clean.append(stmt[k])
            k += 1
        stmt = clean
        # split decl-specifiers from the first declarator: specifiers are the leading run of
        # keywords/type names; the declarator starts at the last identifier before a declarator char
        parts = split_top(stmt, ",")
        first = parts[0]
        # cut initializer
        def cut_init(p):
            for idx, t in enumerate(p):
                if t[1] == "=":
                    return p[:idx], True
            return p, False
        first, finit = cut_init(first)
        # find the split point: index of the declarator's start
        spec_end = None
        for idx, t in enumerate(first):
            if t[1] in ("*", "&", "("):
                spec_end = idx
                break
        if spec_end is None:
            # no pointer: last identifier (with :: qualification and [..]) is the name
            idx = len(first)
            while idx > 0 and first[idx - 1][1] == "]":
                idx = max(i2 for i2 in range(idx) if first[i2][1] == "[")
            idx -= 1
            while idx > 0 and first[idx - 1][1] == "::":
                idx -= 2
            spec_end = idx
        spec = first[:spec_end]
        if not spec or all(t[1] in STORAGE or t[1] in CV or t[1] == '"C"' for t in spec):
            return          # constructor/destructor/conversion or no type
        swords = [t[1] for t in spec]
        if "static" in swords and not inblock:
            return
        is_extern = "extern" in swords
        decls = [(first[spec_end:], finit)] + [cut_init(p) for p in parts[1:]]
        for dtoks, has_init in decls:
            d = self.declarator(dtoks)
            if d is None:
                continue
            name = d[0]
            if "::" in name and not name.startswith("::"):
                continue       # static data member definition: checked by the compiler
            if nsname:
                name = nsname + "::" + name
            tstr, arrays, top_const = self.type_string(spec, d)
            kind = "decl" if (is_extern and not has_init) else "def"
            if d[0] in self.seen_extern and not inblock and not (words[0] == "extern" and words[1:2] == ['"C++"']):
                clink = clink or self.seen_extern[d[0]]     # a later declaration keeps the first one's linkage
            internal = False
            if kind == "def" and top_const and not self.is_c and not clink and not is_extern \
                    and d[0] not in self.seen_extern and not inblock:
                internal = True
            if kind == "decl" and d[0] not in self.seen_extern:
                self.seen_extern[d[0]] = clink
            f, ln = dtoks[0][2], dtoks[0][3]
            self.entries.append(Entry(name=name, kind=kind, type=(tstr, tuple(arrays)), const=top_const,
                                      clink=clink, file=f, line=ln, unit=self.path, internal=internal,
                                      inblock=inblock))

    def typedef(self, stmt):
        toks = [t for t in stmt if t[1] != "typedef"]
        if any(t[1] == "{...}" for t in toks):
            # typedef struct {...} Name;  -> Name is its own type
            k = [i for i, t in enumerate(toks) if t[1] == "{...}"][-1]
            for p in split_top(toks[k + 1:], ","):
                d = self.declarator(p) if p else None
                if d and not d[1] and not d[2]:
                    tag = [t[1] for t in toks[:k] if t[0] == "id" and t[1] not in TAGS and t[1] not in CV]
                    if tag and tag[-1] != d[0]:
                        self.typedefs[d[0]] = (tag[-1], False, [], [])
            return
        parts = split_top(toks, ",")
        first = parts[0]
        spec_end = None
        for idx, t in enumerate(first):
            if t[1] in ("*", "&", "("):
                spec_end = idx
                break
        if spec_end is None:
            idx = len(first)
            while idx > 0 and first[idx - 1][1] == "]":
                idx = max(i2 for i2 in range(idx) if first[i2][1] == "[")
            spec_end = idx - 1
        spec = first[:spec_end]
        if not spec:
            return
        for p in [first[spec_end:]] + parts[1:]:
            d = self.declarator(p)
            if not d or d[3]:
                continue
            name, ptrs, arrays, _ = d
            base, const = self.base_type(spec)
            if base == name:
                continue
            base, const, ptrs, arrays = self.resolve(base, const, list(ptrs), list(arrays))
            self.typedefs[name] = (base, const, ptrs, arrays)


def compiled_units():
    """Source files the build compiles with -DSKIP_ASM (from build.ninja)."""
    units = set()
    with open(os.path.join(ROOT, "build.ninja")) as f:
        for line in f:
            if line.startswith("build ") and "obj/current/" in line.split(":")[0]:
                for w in line.split(":", 1)[1].split():
                    if w.startswith("src/") and (w.endswith(".cpp") or w.endswith(".c")):
                        units.add(w)
    return sorted(units)


def analyse(units_entries):
    byname = defaultdict(list)
    for entries in units_entries:
        for e in entries:
            byname[e.name].append(e)
    return byname


def type_text(e):
    t, arrays = e.type
    if e.const and not t.endswith("c") and "const" not in t.split("*")[0].split():
        t = "const " + t
    return t + "".join("[%s]" % a for a in arrays) + (" (C)" if e.clink else "")


def problems(byname, verbose=False):
    out = defaultdict(list)       # category -> [(name, text)]
    for name, es in sorted(byname.items()):
        defs = [e for e in es if e.kind == "def"]
        decls = [e for e in es if e.kind == "decl"]
        if not decls:
            continue
        defn = defs[0] if defs else None
        locs = sorted({(e.file, e.line) for e in decls})
        ref = defn or decls[0]
        ref_t, ref_a = ref.type
        seen = set()
        for e in decls:
            if e is ref:
                continue
            t, a = e.type
            key = (e.file, e.line)
            if key in seen:
                continue
            seen.add(key)
            what = "def %s at %s" % (type_text(ref), ref.where) if defn else "decl %s at %s" % (type_text(ref), ref.where)
            if t != ref_t or len(a) != len(ref_a) or any(x != y for x, y in zip(a[1:], ref_a[1:])):
                out["TYPE"].append((name, "decl %s at %s vs %s" % (type_text(e), e.where, what)))
            elif a and ref_a and a[0] != ref_a[0]:
                if a[0] and ref_a[0]:
                    out["TYPE"].append((name, "decl %s at %s vs %s" % (type_text(e), e.where, what)))
                elif verbose:
                    out["BOUND"].append((name, "decl %s at %s vs %s" % (type_text(e), e.where, what)))
            if e.const != ref.const:
                out["CONST"].append((name, "decl %s at %s vs %s" % (type_text(e), e.where, what)))
            if e.clink != ref.clink:
                out["LINKAGE"].append((name, "decl %s at %s vs %s" % (type_text(e), e.where, what)))
        if defn and defn.internal and any(e.unit != defn.unit for e in decls):
            out["INTERNAL"].append((name, "const def at %s has internal linkage (no extern seen in %s)" % (
                defn.where, defn.unit)))
        foreign = [e for e in decls if not defn or e.unit != defn.unit]
        if len({l[0] for l in locs}) > 1:
            out["MULTI"].append((name, "; ".join("%s:%d" % l for l in locs)))
        if defn and foreign and all(not e.file.endswith(".h") for e in foreign):
            out["LOCAL"].append((name, "only local externs: " + "; ".join(sorted({e.where for e in foreign}))))
        if defn and foreign and not any(e.unit == defn.unit for e in decls):
            out["UNCHECKED"].append((name, "def at %s not checked by any declaration" % defn.where))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--summary", action="store_true")
    ap.add_argument("--only", default="")
    ap.add_argument("--name", action="append", default=[])
    ap.add_argument("-v", "--verbose", action="store_true")
    ap.add_argument("-j", type=int, default=8)
    args = ap.parse_args()

    units = compiled_units()

    def run(path):
        u = Unit(path)
        u.walk(tokenize(preprocess(path)))
        return u.entries

    with ThreadPoolExecutor(args.j) as ex:
        results = list(ex.map(run, units))
    byname = analyse(results)

    if args.name:
        for nm in args.name:
            seen = set()
            for e in byname.get(nm, []):
                k = (e.kind, e.file, e.line, type_text(e))
                if k in seen:
                    continue
                seen.add(k)
                print("%s %-4s %-40s %s%s" % (nm, e.kind, type_text(e), e.where, " internal" if e.internal else ""))
        return 0

    out = problems(byname, args.verbose)
    order = ["TYPE", "CONST", "LINKAGE", "INTERNAL", "BOUND", "MULTI", "LOCAL", "UNCHECKED"]
    only = set(args.only.split(",")) if args.only else set(order)
    if not args.summary:
        for cat in order:
            if cat not in only:
                continue
            for name, text in out.get(cat, []):
                print("%-9s %s: %s" % (cat, name, text))
    for cat in order:
        if cat in out:
            print("%-9s %d entries, %d names" % (cat, len(out[cat]), len({n for n, _ in out[cat]})))
    print("variables seen: %d in %d units" % (len(byname), len(units)))
    return 1 if any(out.get(c) for c in ("TYPE", "CONST", "LINKAGE", "INTERNAL")) else 0


if __name__ == "__main__":
    sys.exit(main())
