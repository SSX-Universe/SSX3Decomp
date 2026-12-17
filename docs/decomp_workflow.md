# Decompiling functions: step-by-step workflow

This is the procedure for turning `INCLUDE_ASM` stubs into matching C++. It is written so that a person or an
AI agent can follow it without prior context.

## Goals

- **The PS2 binary is the target.** A function is done when EE GCC 2.95.3 compiles your C++ to the same
  instructions as retail `SLUS_207.72`, checked with objdiff. Nothing else counts as matching.
- **It is C++, written the way the original programmers wrote it.** That means real classes with
  member functions, constructors and destructors, `this`, enums, `bool`, and member names.
  Do not write C-style `func(int* param_1)` or pointer arithmetic on raw offsets. Do not use `extern "C"`.
  Someone tracing calls through `src/` should be able to read it like source code.
- **Keep the linked ELF byte-identical.** The `INCLUDE_ASM` line stays in place, and the C++ goes
  under `#ifdef SKIP_ASM` directly below it. The full build links the assembly. The `-o` build compiles the
  C++ into `obj/current` so objdiff can compare it.

## Tools

All commands run inside WSL from the repo root, with `. venv/bin/activate`.

| Command | What it does |
|---|---|
| `python3 scripts/find_candidates.py [max_insns] [path filter]` | Lists named functions in `src/` that have no C++ yet, smallest first. |
| `python3 scripts/psp_class.py [--methods] <Type>...` | Prints a class, struct, enum or typedef from the PSP debug build's DWARF: member names, types and offsets, bases and declared methods. `--grep <text>` searches type names. |
| `python3 scripts/psp_disasm.py "<Class::method(args)>"` | Disassembles a function from the **unoptimised** PSP debug build. `--grep <text>` searches the map. |
| `python3 scripts/rename_symbol.py <address> <name> ...` | Renames functions in `symbol_addrs.txt` (or adds them) and updates the matching `INCLUDE_ASM` lines in `src/`. `--file` reads address/name pairs from a file. |
| `python3 scripts/check_func.py <unit> <mangled symbol>` | Rebuilds one unit and diffs one function with objdiff. It prints `MATCH`, or a side-by-side listing with the differing rows marked `!!`. |
| `python3 scripts/check_func.py --unit <unit>` | Rebuilds one unit and prints one line per decompiled function (`MATCH` or its percentage). Run it after editing a shared header to catch regressions in the neighbours. |
| `python3 scripts/check_strings.py [unit ...]` | Compares every string literal of the decompiled functions with the retail string it replaces (objdiff counts a renamed data symbol as a match and never compares bytes). It also compares member-function pointer constants (`check_pmfs.py`): a pmf such as a MONITOR_Create callback must name the same function as the retail D_ constant. `check_func.py` runs the same checks per function and reports a wrong literal or pmf as a non-match. |
| `python3 scripts/data_reloc_check.py [unit ...]` | Whole-build data-reference check, after a dual build. check_func and objdiff don't compare the targets of data relocations, so a function can be `Matching` while it loads the wrong global. This resolves every relocation of each matching function (compiled object and retail asm) to an address and reports each instruction where they differ (`address`), where the compiled bytes of a string, jump table, `.lit4` constant or static differ from retail's (`content`), or where the compiled name has no address in the link (`unresolved`: mostly vtables that retail only has as a `D_` label). `--linked` limits it to units in config/linked_cxx.txt, `--tsv F` writes the rows. Run it before adding a unit to the link list (docs/notes/unit_link.md). |
| `asm/nonmatchings/<unit>/<symbol>.s` | The retail assembly of a function. Splat writes it only for functions listed in a `.cpp` file's `INCLUDE_ASM` lines. |
| `disc_psp/USRDIR/old/ssxd_dvd.map` | The PSP debug map: every function with its demangled name, address and size. |
| `python3 scripts/propose_splits.py [--apply]` | Places functions still in `asm` segments (or one-function `_Unknown` stubs) into real source files on evidence (class name, the file's own `.rodata`/`.lit4` constants, callers, lying between functions of one file) and writes the reasons to `docs/split_proposals.txt`. `--apply` edits the yaml and `.cpp` files. Run `python3 configure.py -c -o` **first** (it reads `asm/`), then `scripts/verify_build.sh` after. Re-run it after naming more functions: new names give it more evidence. |
| `python3 scripts/psp_global_names.py [--names-file F]` | Proposes PSP names for unnamed globals: a PS2 address gets a PSP variable's name when every shared function that uses the variable on the PSP refers to that address. See [data_sections.md](data_sections.md). |
| `python3 scripts/carve_asm_unknown.py [--apply]` | Gives every game function still in an `asm` segment its own `_Unknown/` unit, so the task server offers it. Run `python3 configure.py -c` first, then again after, and verify_build.sh. propose_splits.py later moves the stubs into real files. |
| `python3 scripts/devvy_body.py <symbol\|0xADDR>` | Prints the DevvyDont/ssx3 body for a function: a near-complete matching decomp of the same executable in C style. Use it as the structural reference to port; rewrite it with our names and classes (see `docs/reference/README.md`). |
| `python3 scripts/vtable_slots.py <class\|0xVTABLE>` | Prints a retail vtable's slots in order (slot N is the load from vtable + N*8), named from the current `symbol_addrs.txt`: the order to declare a class's virtual functions in. `--has <symbol>` lists every vtable and slot that holds a function. |
| `python3 scripts/psp_callee_names.py` | Names unnamed PS2 callees by aligning the call sequence of each PS2 function with its PSP counterpart (asserts and inline calls dropped). Prints proposals; check size ratios before applying with `rename_symbol.py --file`. |
| `python3 scripts/proto_linkonce.py` | Matches retail functions to the **July 17 prototype's** `.gnu.linkonce` section names (inline functions emitted out of line: getters, setters, destructors) and writes `docs/proto_linkonce_matches.txt`. `--vtables <Class>` dumps a prototype class's vtable slots, naming the inline ones. |

### The July 17 prototype's section names

`disc_july17/SLUS_207.72` has no symbol table, but its 3,600 section headers survived. Each inline function
that was emitted out of line has a `.gnu.linkonce.t.<mangled name>` section, and each vtable a
`.gnu.linkonce.d._vt$<class>` section. They name PS2-only classes the PSP build doesn't have (for example
`cPadDevice` and `cPS2PadDevice`) and give vtable slot order. `readelf -S -W disc_july17/SLUS_207.72 | grep
<text>` searches them. The matches in `proto_linkonce_matches.txt` marked unique are already applied; the
ambiguous ones (short functions found in several places) need the surrounding code to place.

### What the PSP build is good for

SSX On Tour (PSP) shares SSX 3's code base, and its debug `.prx` carries full DWARF type information.

- **Names.** It shows which class and method a PS2 function is. The map is demangled, so you write the
  GCC 2.95 mangled name yourself (see below).
- **Layouts.** It gives real member names and offsets. Polymorphic classes use the same GCC 2.x layout
  on both builds: the vtable pointer comes after the members of the first class that declares virtuals.
  For example, `cMenuItem` has its vtable pointer at 0x10 and `cMenu` at 0x12C.
- **Statement order.** The debug build is compiled with `-O0`, so its code follows the source statement
  by statement. When the scheduled PS2 code doesn't make the order obvious, write the statements in the
  PSP order. It also shows calls to inline helpers that the PS2 build folded away. For example,
  `cMenuSys::init` calls `setFont(0)`.

Treat the PSP build as a lead, not as truth. It is newer than the PS2 build. It has asserts (`bxFailAssert`)
that retail PS2 compiles out, and it has some PSP-only code. A few PSP-derived names in `symbol_addrs.txt`
are wrong. For example, the functions labelled `cIntMenuItem::zeroValue/input` use `cCharMenuItem`'s layout.
**When the PSP build and the PS2 assembly disagree, the PS2 assembly wins.**

## Procedure

### 1. Pick a group of related functions

Run `find_candidates.py` and pick a **class**, not scattered functions. Methods of one class share a
header, and small accessors are quick wins that pin down the layout. Look at neighbouring `func_XXXXXXXX`
stubs in the same file too. The PS2 functions of one class sit together, and the PSP map lists the same
class's methods with sizes, which usually identifies them.

### 2. Gather facts before writing code

1. Read the PS2 assembly of every function you will write. `asm/nonmatchings/<unit>/<name>.s`
   is the source of truth.
2. Dump the class layouts: `psp_class.py --methods cFoo cBar`. Check each offset the PS2 code touches
   against the dump.
3. Get exact signatures: `psp_disasm.py --grep "cFoo::"`. Parameter types come from the demangled map
   names.
4. For any virtual call (`lw vptr; lh delta,N(vt); lw fn,N+4(vt); jalr`), work out the slot. The vtable
   has 8-byte entries, and slot 0 (offset 0) is reserved, so offset `N` is the `N/8`-th virtual function
   in declaration order, counting from 1. Declare the virtuals in the order the DWARF method list gives
   them, and confirm the slots against the PS2 code.
5. If the statement order is unclear, read the PSP debug disassembly with `psp_disasm.py`.

### 3. Name the functions

Give every function you write, and every function it calls, its real mangled name in
`config/symbol_addrs.txt`, with `python3 scripts/rename_symbol.py <address> <name>` (it places each new entry
next to the one with the nearest lower address). A call to a function that is still named `func_XXXXXXXX` will not match, because objdiff
compares relocation symbol names.

GCC 2.95 mangling, in short:

| Kind | Mangled form | Example |
|---|---|---|
| Method | `name__<len><Class><params>` | `getFocus__5cMenu`, `activate__8cMenuSysi` |
| Const method | `name__C<len><Class><params>` | `getMissionID__C19cBEMissionInterfacei` |
| Constructor | `__<len><Class><params>` | `__8cMenuSys`, `__16cReplayFrameList` |
| Destructor | `_$_<len><Class>` | `_$_8cMenuSys` |
| Plain function | `name__F<params>` | `GetHashValue32__FPc` |

- Basic types: `v` void, `b` bool, `c` char, `i` int, `Ui` unsigned int, `f` float, `P` pointer,
  `R` reference, `C` const.
- Class types are written as `<len><Name>`, for example `P8cMenuSys`.
- A repeated type is written `T<n>` (once) or `N<count><n>` (several times in a row), where `n` is the
  1-based index of the earlier parameter. For example, `textPreRender__9cMenuItemPCcN21` is
  `cMenuItem::textPreRender(const char*, const char*, const char*)`.
- Global `operator new` and `operator delete` are `__builtin_new` and `__builtin_delete`. A destructor's
  `delete this` calls `__builtin_delete`.

Library functions (SND, SPCH, realcore, shape, memcard) that the PSP and July 17 builds don't name can take
their names and files from other EA games' symbol tables: see
[notes/ea_symbol_sources.md](notes/ea_symbol_sources.md), "How to do a library naming and split pass".

`scripts/rename_symbol.py` does both edits: the `symbol_addrs.txt` entry and the matching `INCLUDE_ASM(...)` lines.
Then run `python3 configure.py -c -o` so splat regenerates `asm/nonmatchings` under the new names.

### 4. Write the header

Each `src/<dir>/<file>.cpp` gets a `src/<dir>/<file>.h` with the real class definitions:

- members in offset order, with offset comments (`/* 0x48 */ tMenuKeys Key;`), and a comment marking where
  the vtable pointer sits;
- enums with their real enumerator names (from `psp_class.py`);
- forward declarations for classes you don't need the inside of;
- one-line inline accessors where the PSP debug build has them as separate inline functions (they are in
  the high `0x43xxxx`–`0x44xxxx` range of the PSP map);
- comments only for things a reader can't see in the code, such as what a list's Head and Tail mean, or
  which parts of the layout are still unconfirmed.

If a stub header for the class already exists (for example in `src/_Unknown/`), point its users at the
real header and delete the stub.

### 5. Write the function

In the `.cpp` file:

```cpp
#include "common.h"
#include "util/menu.h"

INCLUDE_ASM("util/menu", onGainFocus__5cMenuP8cMenuSys);
#ifdef SKIP_ASM
void cMenu::onGainFocus(cMenuSys* menuSys)
{
    MenuSys = menuSys;

    // Items may have been removed since this menu was last open.
    if (FocusItem >= NumItems) {
        FocusItem = NumItems - 1;
    }

    Items[FocusItem]->gainFocus(MIGF_FromOutside);
    checkFocus();
}
#endif
```

Style (the full rules are in [style_guide.md](style_guide.md)):

- Use real names everywhere. Rename parameters from the DWARF or the map; if a name is unknown, pick a
  descriptive one, never `param_1`.
- Use enum constants instead of numbers when an enum exists (`kIS_MenuLeft`, not `0x3E`).
- Use `0` for null pointers (this is pre-C++11 code; GCC 2.95 has no `nullptr`).
- Use 4-space indents and put braces on their own line for functions.

### 6. Check, then iterate

```sh
python3 configure.py -a         # after symbol or INCLUDE_ASM changes (incremental)
python3 scripts/check_func.py util/menu onGainFocus__5cMenuP8cMenuSys
```

- `MATCH`: done.
- `MATCH (only the trailing alignment nop differs)` also counts as done. The retail symbol size includes the
  `nop` that pads to the next 8-byte boundary; the compiled function's size doesn't.
- `MATCH (static data not linked yet: D_0048DAF8 = pad.9)` also counts as done. The instructions are
  identical, but your C++ defines data, such as a function-static table or a string literal, that retail
  still references as a `D_` symbol from the unsplit data sections. Check by eye that your data has the
  same contents as the `D_` symbol (`grep -n "glabel D_0048DAF8" -A20 asm/data/*.s`).
- A `$gp` difference (retail `-0x2e2c(gp)`, yours `[.lit4](gp)`) also counts as done, as long as the value
  is the same: your float constants land in `.lit4` and are reached through `$gp` like retail's. Check the
  retail value at `0x004A30F0` plus the offset.
- Otherwise, read the `!!` rows:
  - **Same instructions in a different order (stores, loads):** reorder the source statements. Check the
    PSP debug disassembly for the original order.
  - **Missing or extra register moves, or a different `s` register:** change how values are held. Use a
    temporary, or the reverse, or reorder the conditions.
  - **Call target is a `func_` name, or a different name:** fix `symbol_addrs.txt` and the declaration.
  - **Different vtable offset:** the virtual declaration order is wrong.
  - **`daddu` vs `addu`, `bnel`/`beql` branch likelies, `$gp` loads:** these come from the compiler. Don't
    hand-tune them; change the C++ until GCC produces them.
  - **Ours is shorter because GCC merged two identical tails (cross-jumping) that retail keeps apart:**
    - Tails that end in a call (`...; jal f; b end` twice): GCC puts an invisible nop after a call that is
      directly followed by a label, and never merges through it. `if (x) f(x);` followed by more statements
      has that label. So the code that looks shared "after the switch" in retail is really written at the end
      of each case (after the `if`), and GCC merged only that part. Move it into the cases.
    - What a tail may merge with is decided by the statement written LAST before the join. If the last case
      of a switch (or the last arm of an if/else) ends with `x = N;`, every other `x = M; break;` shares that
      store. Retail keeping one store per case means the last case ends with something else: swap its
      if/else arms. In the same way a function whose last statement is `return -1;` pulls every other
      `return -1` to the end; retail keeping the first one in place means the function ends with another
      return.
    - Cases that end `...; callback(); b end` with `v0 = 0` in the delay slot, next to cases that set
      `*state = 2` and return their own value: the calling cases `break`, and a `return 0;` follows the
      switch.
    - One reset shared by every arm (`mode = 0;` after the if/else chain) keeps the arms' call tails apart;
      a reset written inside each arm lets them merge.
  - **Blocks in another order after a `switch`:** the block right after the compare tree is the first case
    in the source. Write the cases in retail's block order.
  - **One `jr ra` in retail where ours has several (or the reverse), in a function without a stack frame:**
    one `return result;` at the end, with `result` set in every branch, gives one; a `return` in each branch
    gives one each.
  - **Retail copies a loaded pointer into a second and third register** (`daddu t1, a0, zero`): the source
    reads the member again at each use (`mpTable[i]` every time) instead of keeping it in a local.
  - **`sltiu` in a switch's compare tree:** the switch expression is unsigned.
  - **An if/else arm sits after the other arm in retail:** it is the `else`. Invert the condition.
  - **A store retail does early among several independent stores:** the scheduler pulls forward the store
    in which a register dies, so that store is the LAST user of its constant in the source (`a = -1; ...;
    b = -1;` puts `b`'s store first). The others keep source order.
  - **Retail loads the same byte twice, or loads it once and copies the register:** a store sits between
    the two reads. Compute, clamp and store one value before reading for the next.
  - **Index register added to the base (`addu idx, idx, base`) with an offset past the struct:** a constant
    is added to the index (`table[i + 3].Value`), not to the column.
  - **Two identical callback tails that retail keeps apart, with the load before the store
    (`lw cb; li 1; sw`):** those cases end `callback(); return 0;` while the rest `break`. Written that way
    twice, the later copy jumps back into the earlier one.
  - **Function-pointer call where the table pointer sits in `v0` and the function in `v1`** (the other
    calls have them the other way round): that pointer's return type is wrong. A `void` callback and one
    that returns a value allocate differently even when the result is unused.
  - **A value read once (`*size`) lands in a different register in each case:** every case has its own
    variable. One variable shared by several cases is one pseudo for the whole function and gets a register
    none of them can use locally (`a4`), and it also moves the registers of its neighbours.
  - **`a0 = 0` on a failure path that passes `error`:** the call is written again inside the `error == 0`
    arm, where GCC knows the value (`if (error == 0) { if (ok) {...; break;} fail(error); return r(); }
    fail(error); return r();`).
  - **Retail reloads a global pointer after a store where ours keeps it in a register (or the reverse):**
    GCC 2.95 assumes a store to a struct member through a pointer cannot change a plain global, so
    `entry->field = x;` leaves `_Data` cached. A store that is not a member access (`memcpy(&entry->field,
    src, 4)`, a cast pointer, `p[3] = x` on an `int*`) forces the reload.

  Don't give up on readability to force a match. If a function only matches with unnatural code, leave it at
  its best readable version and note the percentage above it (`// 97.5%: register swap in the loop`).

  For a near-match whose logic already agrees, read [hard_partials_lessons.md](hard_partials_lessons.md) (symptoms
  and levers) and [gcc_internals.md](gcc_internals.md) (the compiler rules behind them, and which dump shows each).

  If 10 attempts in a row make no progress, stop and follow "When a function won't match" in
  [AGENTS.md](../AGENTS.md): record the function in [problematic_functions.md](problematic_functions.md).
  Keep the readable version only if it behaves the same as the original. If it doesn't, comment it out with
  notes and replace it with a correct literal version.

### 7. Verify the whole build

Before finishing a batch:

```sh
scripts/verify_build.sh     # incremental build of everything, then compare with retail (prints IDENTICAL)
```

Re-run `check_func.py` on functions that already matched, if your header changes could affect them (for
example, when you replace a stub header they included).

## Things that bite

- **Never set `gp_value` in `config/ssx3_us.yaml`.** The old EE assembler rejects `%gp_rel`, and the build
  breaks.
- **`$` in symbol names.** Destructors (`_$_8cMenuSys`) have `$` in their names. Quote them in shell
  commands (`'_$_8cMenuSys'`). If a command passes through another shell layer, such as `wsl.exe` from
  Windows, escape the `$` too.
- **Two assemblers.** `INCLUDE_ASM` objects are assembled with binutils `as`; the compiled C++ in
  `obj/current` uses EE GCC's own assembler, as retail did. This is already set up in `configure.py`;
  don't change it.
- **`-fno-exceptions`** is required. Without it every C++ object grows a `.data` frame table and the ELF
  stops matching.
- **`build.ninja` has no header dependencies.** After changing only a header, touch the `.cpp` files that
  include it before running `ninja`. `check_func.py` always rebuilds the object it checks.
- **Classes returned by value:** a class with a declared copy constructor or destructor (such as `cBXString`)
  is returned through a hidden pointer. Declare its constructors in the header, or calls that return it
  won't match.
- **EA math helpers are inline asm.** `fSqrt`, `fAbs`, `fMin`, `fMax` and the float truncation in `fFloor`/
  `fCeil` compile to single FPU instructions (`sqrt.s`, `abs.s`, `min.s`, `max.s`, `cvt.w.s`+`cvt.s.w`). See
  `include/eamath.h`; plain C (`sqrtf`, ternaries, `(float)(int)x`) produces different code.
- **Empty array-constructor loops** (an array member or `new T[n]` of a class with an empty constructor):
  the build compiler is SN V1.36 patched to fire its `vec_mark` peephole (scripts/patch_vecmark.py), as
  EA's compiler did. Retail then keeps only the loop's `li N; li -1` setup. decomp.me's compiler isn't
  patched, so its scratches still show the loop; trust `check_func.py`. See docs/notes/compiler_versions.md.
- **Most EA libraries are built with -G0** (shape/cmn, realcore/, snd/, netgame/). They address their globals
  and strings absolutely (lui/addiu), never through $gp. DirtySock (dirtysock/) and the library at
  0x003D6000-0x003DBFFF do use $gp and keep the default; `_UnknownLib` units get no -G0, so place a unit in its
  library's folder before decompiling code that reads its globals. configure.py's `UNIT_CFLAGS` adds
  `-G0` to those units' obj/current objects. Write plain
  globals and strings there, without section attributes. The linked build uses their asm, so it doesn't change.
- **An empty delay slot after a call, or a `beql`/`bnel` where you get `beqz`/`bnez`, can mean a `volatile`
  member.** The delay-slot pass never moves a volatile read into a slot, and once it has passed one it takes
  nothing after it either. So a call whose argument is a volatile read keeps a `nop` in its slot
  (`lw a0, 4(s0); jal f; nop`), and a branch whose fall-through starts with a volatile read cannot borrow from
  the fall-through; it takes the target's first instruction with a branch-likely instead (`beql v0, zero` with
  `li v0, -8` in the slot). The SND stream's two handles (`tUnknownSndStream` +0x0 and +0x4) are volatile for this
  reason, and so are the cPS2ExecutionMan thread flags. Check that the functions that already match still do
  after marking a member volatile.
- **A dead constant load after a compare means a duplicated switch arm.** `li v0, 2; bne v1, v0, L` with a dead
  `li v0, 3` in the delay slot is what is left of a `case 3:` whose body is the same code as `default:`: the
  two arms are only merged by the last jump pass, which deletes the compare's branch but not its constant. Write
  both arms out in full (`case 2: ... case 3: <B> default: <B>`); a `case 3:` that falls into `default:` loses
  the load. Likewise, when retail joins two calls into one `jal` after an if/else, the statements after the
  call are written in both arms (`f(a); n++;` / `f(b); n++;`), not once after the join.
- **An instruction sitting right at a join label was written in both branches.** When retail has `x << 10`
  (or a store, or a call) as the first instruction after an if/else and your build schedules it somewhere else,
  the statement is part of both arms in the source and the last jump pass merged the two copies after
  scheduling. `llSFIOCalculateSaveSize` is `if (n & 0x3FF) kb = ((n >> 10) + 1) << 10; else kb = (n >> 10) << 10;`,
  not a rounded count shifted once afterwards.
- **A pointer increment in the loop branch's delay slot means the source indexes** (`data[i] ^= key`), and the
  compiler made the pointer itself; a `*p++` in the source is incremented where it is used. A `return x;`
  whose copy sits in the delay slot of the test before it, with a bare `jr ra; nop` at the end, is an early
  `if (...) return x;`, not the last statement of the function.
- **A constant loaded into `v1` right before its only use was declared in another basic block.** When a local
  is set once to a constant and used once in a different basic block, local-alloc moves the load next to the
  use (`addiu v1, zero, 0x7A; sw v1, ...`). Declared in the same block as its use and live across a call, it
  sits in a saved register instead (`addiu s2, zero, 0x6C` at the top). `cSSXAudio::TurboOn` declares
  `int loopPatch = 122;` before the `if` whose body uses it; the other sound events declare `int patch`
  inside the block.
- **Save and sync records.** Retail calls the real `memcpy` when the size is in an `int` local
  (`int n = sizeof(x); memcpy(out, x, n); out += n;`); a constant size gives the inline block copy with the
  runtime `or/andi 7` alignment test, and so does a struct assignment through a typed pointer
  (`sync->raceDB = cBELibrary::raceDB;`), which is how `cBENetworkInterface::getSyncData` reads. A member read
  through `lui %hi(sym+off)` is `memcpy(dst, &arr[i].member, sizeof(member))`. A value written to the record and
  used again afterwards is one `int` local stored into the record, not a re-read of the record's field.
- **`daddu a1, v0, zero` before a virtual call** after `getThis()` is one interface pointer local assigned
  several times; `lw v1, 0xC(v0)` straight away is `X::getThis()->discard()`.
- **A pointer-to-member constant used twice** is written out twice (`&cSSXAudio::TurboUseCheck` in both calls):
  CSE keeps the 8-byte value in a saved register. A local of the pointer-to-member type goes to the stack.
- **`bc1t; li v0, 1; li v0, 0; bnel v0`** (a compare turned into a bool and tested again) is an inline bool
  accessor (`rider->isPastFinishLine()`), not the bare comparison.
- **A call in a min/max macro argument keeps the tests as branches.** `SNDOPTS_MAX(SNDOPTS_MIN(x, 127), 64)`
  on a plain `int` folds to min/max and becomes two conditional moves. With an inline accessor call in the
  argument (`(int)(rider->getAudioSpeed_0_to_1() * 127.0f)`) the compiler can't fold it, and the nested
  `slti; beqz; slti; bnez` tests stay, as in `cSSXAudio::Lift`.
- **Two calls to the same getter with a load after the first** (`jal getAI; jal getAI; lw s0, 0x7C(v0)` in the
  second call's delay slot) is a value read into a local before the second call
  (`int n = getAI()->getNumPlayers(); n += getAI()->NumberOfComputersAllocated;`); one expression keeps the
  first pointer instead.
- **Two compares against the bounds of a range mean nested ifs.** `a >= 4 && a < 9` folds to one unsigned
  range test (`addiu -4; sltiu 5`). When retail keeps two `slti`, write `if (a >= 4) { if (a < 9) {`. A
  `switch` whose cases are a run of values compiles to the same folded test.
- **A value computed in a branch's delay slot may have been computed before the test in the source.** When a
  temporary sits in an argument register (`a2`, `f12`) instead of `v1`, declare it before the `if`:
  `int total = totalUbers + numUbers; if (totalUbers < 4 && total >= 4)` matched `cSSXAudio::LandedUberTrick`
  where the sum written inside the condition did not.
- **A constant kept in a register and ORed (`ori a3, zero, 0x8100` ... `or a0, v1, a3`) was added in the
  source.** `x | 0x8100` compiles to `ori` with the immediate. `x + 0x8100` doesn't fit `addiu`, so the
  constant goes into a register, and combine then turns the add into an `or` when the two operands share no
  bits (`SFIOStringToShiftJIS`).
- **A result that lands in the register of the variable it was computed from was assigned back to it.**
  `c = (c >> 8) | ((c & 0xFF) << 8); sjis[i++] = c;` and `c &= 0xFF;` before a search loop matched the two
  SFIO Shift-JIS converters; the same expressions used directly took a new register.
- **Two `addu`s forming addresses off the same array base with their operands in opposite orders
  (`addu a0, s1, v1` and `addu v1, v1, s1`) are separate element pointers in the source.** Give each element
  its own pointer local (`tQuadTreeNode* last = &nodes[m_numNodes + 0x3FF]; last->... = 0;`) instead of
  indexing the array in each statement (`cQuadTree::func_002C17D0`, `func_002C18E8`).
- **A loop that exits through a shared return keeps the tested value; `return x` inside it does not.**
  `if (state == 0) return state;` compiles to `return 0` on its own path. Retail's `beqzl` into the common
  return came from a `break` in a guarded `do`/`while` (`cUIStateStack::pop`).
- **Check where each branch goes, not only which instructions differ.** check_func flags a branch whose
  target differs even when its mnemonic and registers agree. A conditional branch that skips less (or more)
  than ours means a statement is on the other side of the closing brace: `cRider::cleanupAfterPutAt` calls
  `eventReset()` after the `if (reset)` block, `cFEStateLobbyMenu::onCreateScreen` makes its last call inside
  `if (mpScreen)`, and `cGameComm::func_002583A8` tests the broadband flag after the ping block. The other
  signs are a different instruction in the delay slot or a global loaded later than ours.
- **A constant that retail keeps in a register for a compare and conditional move is a local.** `slt v0, a0, v1;
  movn v1, a0, v0` with `li a0, 10` (ours `slti` + `movz`) came from `int last = 10;` declared before the
  branch and `if (last < index) index = last;` (`cBEStatInterface::shouldCelebrateTrick`).
- **Conditional moves between two constants with the wrong polarity: return from each branch.**
  `if (leap) return 29; return 28;` gives retail's `movn`; a `days` local or a ternary gives the opposite
  (`cConsoleConfig::numberOfDays`, `cFEStateCreateStep2::func_001BB9B0`).
- **A switch whose exit test is `sltiu x, N + 1` straight after `beq x, N` has an empty lower case.**
  `case 4: break;` before `case 5:` gives it (`cFEStateBonusMaterial::onWidgetEvent`).
- **Two branches that share a tail but keep the object pointer in another saved register have their own
  locals and their own tails.** Declare the pointer inside each branch and end each with the shared calls and
  its own `return`; the compiler merges the tails (`cFEStateCreateStep2::func_001BBAC8`).
- **An argument register set to 0 before a call that takes no such argument is an unused parameter.** Retail
  passes 0 in a1 to `cGameLoadScreen::loadTexture`, so it is `loadTexture(int)`.
- **A flag built with `li r,1; move x,r; movz x,zero,test` where ours has `sltu`: write the flag from false.**
  `bool alive = false; if (Type != 1) { alive = true; }` keeps the conditional move and shares the register
  holding 1 with later uses; `bool alive = true; if (Type == 1) { alive = false; }` folds into `sltu`
  (cBoostNode::update). It does not help when the 1 has no other use.
- **A loop bound written `i <= 29` and `i < 30` compile differently.** With `<=` GCC counted
  `cSSXAudio::ResetAttachedSounds`' loop down; with `i < 30` it steps the byte offset as retail does. Try both.
- **When only the order of independent stores differs, script every permutation of the statements.** The 24
  orders of four stores took one run and two of them match (`cBENetworkInterface::func_0014EB08`).
- **The order of the stores after a `new` says what the constructor does.** The scheduler is free to reorder
  the stores to the new object and the store of its pointer, and the order it picks depends on where each was
  written. `cBERewardInterface::getThis` has `bIsActive = false`, the vtable pointer, then `instance`: the
  constructor leaves bIsActive alone and getThis sets it after the `new`. With the member set in the
  constructor the `instance` store comes first.
- **A result that comes from an inlined base-class function must be written as that call, not as its value.**
  `cUIState::onWidgetMenu` is inline in the original header and only returns 0x101
  (`defaultWidgetMenuResult()` here). A handler written with a literal `return 0x101;` gets the result in the
  wrong register or an extra return block; `if (event == 6 && flag) return defaultWidgetMenuResult(); return 0;`
  matches. Seven `onWidgetMenu` handlers stuck at 63-88% matched this way. When a small function differs only
  in which register holds its result, look for an inline that could have produced the value.
- **Static initialisers get random names.** GCC 2.95 names a unit's initialiser
  `__static_initialization_and_destruction_0` and its stubs `_GLOBAL_$I$`/`$D$<file><random>`, so objdiff
  can't pair them with retail's `func_` placeholders. To decompile one, add a line `<unit> <initialiser>
  <$I stub> <$D stub>` to `config/static_inits.txt` and rerun `configure.py -a`. That unit's `obj/current`
  object is then compiled with `scripts/rename_static_init.py`, which gives the three symbols the retail names.
  Write `-` for a stub the unit's retail code doesn't have: no `$D` stub when nothing needs destroying (e.g.
  units whose only statics are cfm_sav.h's), and an `_Unknown` initialiser's `$I` stub sitting in another
  `_Unknown` file until the split.
  Units without a line build exactly as before, and the linked ELF never changes. Shared file statics (such as
  `src/confman/cfm_sav.h`'s colours) are defined only under `SKIP_ASM`.
  Every unit that includes such a header has its own copy of each static, at its own address, but a name can
  have only one address in symbol_addrs.txt. So scripts/match_rules.py pairs each file static (a mangled
  `_N<file>$name`) with the retail address it meets as `%hi/%lo(D_XXXXXXXX)` in the same function. Retail
  rows where splat left that address raw (`lui rd, 0xNN`, `0xNNNN(reg)`, `op rd, rs, 0xNNNN`) are accepted
  when the value is that address. A different address still fails. The rule covers only these file statics.
  Two headers hold such statics: `src/confman/cfm_sav.h` the colours (cfm_sav::*), and
  `worldpainter/worldpainterquery.h` kNullNameField and the kWPR_* region types. A unit's initialiser sets
  them up in the order the unit includes the two headers (most units retail colours first, some region types
  first, some have only the colours), so match that order with the unit's includes.
- **Calls to identical inline copies.** GCC emits a `#pragma implementation` inline once per unit that uses it,
  so retail can hold several byte-identical copies (e.g. the five cFont varargs `textf` copies). Only one can
  carry the name, so retail may call `func_001DC990` where your C++ calls `textf__5cFontffPCce`.
  scripts/match_rules.py accepts that call when docs/proto_linkonce_matches.txt lists both addresses in the same
  group of identical copies. Nothing else counts, and you don't need to write anything special for it (user approved).
- **Inline copies.** A stub that is only an out-of-line copy of a header inline goes in its own unit under
  `src/inline/`, named `inline/<header>_<address>`, with `#pragma implementation "<header>"` at the top (under
  `SKIP_ASM`, above the includes) and `#pragma interface` in the header. src/inline/README.md explains why.
  A unit that also has real member functions isn't one of these: it belongs to a real file.
- **`bool` is 4 bytes** with this compiler (loads and stores of `bool` members are `lw`/`sw`).
- **Inline virtual functions are emitted at the end of the translation unit** that emits the vtable. That's
  why some small methods, such as `cMenuItem::zeroValue`, sit after the rest of a file's code.
- **Implicit destructors can't be written by hand.** A destructor that only tail-calls the base's (`jal
  _$_9cMenuItem` with `a0`/`a1` untouched, no vtable store) is the one the compiler generates for a class that
  declares none. It's emitted in the unit that emits the class's vtable. Writing `~X() {}` adds a vtable
  store, so leave such `_Unknown` stubs until the class's file is known, then let the class go without a
  declared destructor.
- **No string literals in inline functions in shared headers.** GCC 2.95 emits the literal into `.rodata` in
  every file that includes the header, even where the inline is never called, so the linked ELF shifts (a
  `worldcache.h` inline with `"BxStream SHAREDMEM"` moved it by 244,754 bytes). Declare the inline in the
  header and define it in the one `.cpp` that uses it, under `#ifdef SKIP_ASM`.
- **The g++ `<?` and `>?` operators** (min and max) sometimes match where `fMin`/`fMax` from `eamath.h` don't:
  those are inline asm the scheduler can't move. Use the operator with a comment saying so.
- **`volatile` is a last resort.** Use it to force a local into a stack slot only after the natural forms
  (taking its address, passing it by reference, a struct copy) fail; comment it and list the function in
  docs/problematic_functions.md so a later pass can look for the real form.
- **A jump table needs dense cases.** If retail switches through a jump table and ours compiles to a compare tree,
  list the empty cases explicitly (`case 0x13: case 0x15: break;`): GCC only builds a table when the cases fill
  the range densely enough.
- **`for (;;)` and `while (true)` compile differently.** GCC 2.95 lays the loops out differently (one gets
  an entry jump to its test, the other doesn't). If a loop's blocks are in the wrong order, try the other
  form; this took `cInputMapParser::readToken` from 93% to 99.7%.
- **Loop shape decides what gets hoisted.** If the target loads a constant (such as an error string's
  address) inside a loop and yours hoists it into a saved register, the original loop had a different
  shape. Try putting a `readChar()`-style call in each branch, an `if (ok) {...} else break;` exit, or an
  `error()` call after the loop. See `skipCComment` and `skipCppComment` in `input/inputparse.cpp`.
- **Association matters.** `a * 10 + c - '0'` and `a * 10 + (c - '0')` give different instruction order.

## Record what you learn

- Add the new names to `config/symbol_addrs.txt` (step 3).
- If you find a wrong PSP-derived name, fix it in `symbol_addrs.txt` and say why in a comment next to it.
- Write notes about what a function or object does in [`notes/`](notes/), in the file for its
  `src/` directory.
