# Compiler versions checked (vec_mark search)

SSX 3 retail was built with an SN Systems ee-gcc 2.95.3 in which the `vec_mark` peephole fires: an empty
`__vec_new` construction loop gets removed. Our compiler, SN BUILD v1.36 (ProDG for PS2 3.01), has the
`vec_mark` insn and the peephole ("empty vec_new loop removed by peephole") compiled in, but nothing ever
emits `vec_mark`, so the peephole never fires. The functions affected include the `cRiderSphereTree`
constructors, the `cExpandMenuItem` constructors and `cList()`. We are looking for an SN build where it
works, most likely one newer than v1.36 (ProDG for PS2 3.02 or later).

**How to test a compiler:** run `strings -a cc1plus.exe | grep -E '^vec_mark$|empty vec_new'`. Two hits
mean the peephole is compiled in. Then compile one of the affected constructors and check whether the
empty loop is gone. `strings -a cc1plus.exe | grep 'SN BUILD'` gives the version.

## Checked

| Compiler | Source | cc1plus SHA-1 (first 8) | vec_mark |
|---|---|---|---|
| ee-gcc 2.9-ee-990721 (Sony/Cygnus) | decomp.me `ee-gcc2.9-990721` | 1c070292 | no |
| ee-gcc 2.9-ee-991111 (Linux build) | decomp.me `ee-gcc2.9-991111.tar.xz` | bb3c39c7 | no |
| ee-gcc 2.9-ee-991111 (Windows build) | decomp.me `ee-gcc2.9-991111.tar.gz` | eddcfb3c | no |
| ee-gcc 2.9-ee-991111a | decomp.me `ee-gcc2.9-991111a` | 700ccc07 | no |
| ee-gcc 2.9-ee-991111-01 | decomp.me `ee-gcc2.9-991111-01` | b33a6481 | no |
| ee-gcc 2.9-ee-991111-01 (DTL-S13010) | decomp.me `ee-gcc2.9-991111-01-dtls13010` | 22fa0bac (cc1plus.bin) | no |
| ee-gcc 2.96-ee-001003-1 (Sony) | decomp.me `ee-gcc2.96`; sce_ps2_sdk_24 | 395166ee | no |
| ee-gcc 2.95.2 SN BUILD v2.73a | decomp.me `ee-gcc2.95.2-273a`; AngheloAlf/SN-Systems-ProDG_for_PS2_2.0 | 89661e80 | no |
| ee-gcc 2.95.2 SN BUILD v2.74 | decomp.me `ps2_compilers.tar.xz`; AngheloAlf/sce_ps2_sdk_24 | 03fcee9f | no |
| ee-gcc 2.95.3 SN BUILD v1.07 | decomp.me `ps2_compilers.tar.xz` | a8fbffac | no |
| ee-gcc 2.95.3 SN BUILD 1.14 | decomp.me `ee-gcc2.95.3-114`; AngheloAlf/sce_ps2_sdk_24 | 17519b30 | no |
| **ee-gcc 2.95.3 SN BUILD 1.36** (ours) | decomp.me `ee-gcc2.95.3-136`; AngheloAlf/SN-Systems-ProDG_for_PS2_3.01; tools/cc/eegcc-2.95.3-V1.36 | 2e7192cd | **yes, but it never fires** |
| ee-gcc 2.95.3 v1.36 + DevvyDont patch | ~/devvy-ssx3/tools/patch_vecmark.py (binary patch of 2e7192cd) | 7410088e | patched to fire; **the build uses it since 2026-11-26** (scripts/patch_vecmark.py) |
| ee-gcc 3.2-beta2-ee-030210 | decomp.me `ee-gcc3.2-030210-beta2` | 9403395a | no (GCC 3, different code generation) |
| ee-gcc 3.2-ee-030926 | decomp.me `ee-gcc3.2-030926` | 3b495e16 | no (GCC 3) |
| ee-gcc 3.2-ee-040921 | decomp.me `ee-gcc3.2-040921` | ba6d9365 | no (GCC 3) |
| iop-gcc 2.8.1 / 2.95.2 SN BUILD 1.02 | decomp.me (IOP compilers, not EE) | 45ef7f74 (cc1) / 83cf9b18 | no |
| mwcps2 (Metrowerks CodeWarrior), every decomp.me version | decomp.me `mwcps2-*`, `ps2_compilers.tar.xz` | n/a | not checked: a different compiler, SSX 3 isn't built with it |
| Sony PS2 SDK 3.0.3 (July 2005, "DEVKITUPDATE152") | user's ISO (Z:\Handoff) | not extracted | no SN build: per its Wise install script the EE toolchain is Sony's 3.2-ee-040921 plus a 3.2-ee-030926 update patch, with 2.9-ee-991111-01 and 2.96-ee-001003-1 support files (all GCC versions listed above) |
| ee-gcc 2.96-ee-001003 (Linux, Sony) | ps2_sdks.zip: SCE Tool-Libs 2.4.2 DTL-S2324 | 27816b2e | no (Sony 2.96, not SN) |
| ee-gcc 2.9-ee-991111-01 (DTL-S2324) | ps2_sdks.zip: SCE Tool-Libs 2.4.2 DTL-S2324 | 22fa0bac | no |
| ee-gcc 2.9-ee-991111 / 2.95.2 SN v2.73a | sn_sys_consoles_2.zip: PS2/ProDGPs2usrLocalSceFiles.zip | eddcfb3c / 89661e80 | no (same builds as above) |
| ps2cc.exe driver, dated 2001-03-29 | sn_sys_consoles_2.zip: PS2/ProDG for PlayStation2ProgramFiles.zip | n/a | no compiler; the driver predates ProDG 3.01 |
| ee-gcc 2.95.3 SN BUILD v1.76 **for Nintendo GameCube** | sn_sys_consoles_2.zip: NGC/ProDGforNGCv393.zip | 3f515df9 | not an EE compiler; shows SN kept numbering 2.95.3 builds past 1.36 |

Also in those archives but not opened: ProDG 3.01 and 2.0 installers (same versions as the AngheloAlf repos),
SN NDK 1.02 (network kit), Sony toolchain archives (`.rar`/`.7z`/`.tgz`: DTL-S13010 2.0, ee001003 2.96, iop281;
Sony GCC, not SN) and the CodeWarrior releases (Metrowerks).

As of 2026-11-26, every PS2 compiler in decomp.me's compilers release is in this table.

## Can a flag turn it on in v1.36? No (checked 2026-11-26)

**In the binary** (cc1plus.exe 2e7192cd, disassembled with objdump):
- `gen_vec_mark` is at 0x517790. It builds `(unspec_volatile [(const_int 0)] 144)`.
- Nothing calls it directly. The only pointer to it is its slot in the `insn_gen_function` table (base
  0x5c215c, slot 638 at 0x5c2b54).
- That table is called indirectly (`call [reg*4+0x5c215c]`), with insn codes from the optab tables. The
  number 638 (0x27e) never appears as an immediate anywhere in .text. Its only two appearances in data are
  inside 16-bit parser tables, not code references.
- Only one other place pushes the constant 144 (0x44e1f6), and it calls a tree builder in the C++ front
  end, not the RTL generator.
- No builtin creates the insn (no `__builtin_vec_mark` or similar), and inline asm can't produce an
  `unspec_volatile`.
- So no option, pragma or builtin can make v1.36 emit `vec_mark`. The peephole has nothing to match.

**By experiment:**
- Test file: an array member of a class with an empty constructor, plus `new A[k]`. At `-O2` both give
  the empty `bne/addu -1` loop.
- Compiled with 2,706 single flags: every option-like string in cc1plus as `-f`, `-fno-` and `-m`, plus
  `-O0` to `-O3`, `-Os`, `-g`, `-G0/8/16`, `-mips3/4`, `-mabi=eabi/64`, `-ansi`, `-traditional`.
- 355 flags were accepted. None produced a `vec_mark` insn (checked with `-dp`) or the peephole comment.
  The empty loop stayed every time.

**Ways forward that don't need a different compiler:**
1. **DevvyDont's patch** (above). It is the only way to get both retail shapes. DevvyDont reports that it
   leaves all 6,991 functions they had matched unchanged.
2. **Post-process the assembly.** Our C++ rule already compiles to `.s` and then runs `as`, so a script
   between the two steps could do the peephole's job: delete an empty `$L: bne a,b,$L / addu a,a,-1`
   loop and keep its `li N; li -1` setup. That covers the "loop vanished" shape. It can't recreate the
   other retail shape, where the marker changed how the delay slot was filled, and it risks matching
   real loops.
3. **Leave the functions as documented partials.**

**Decision (2026-11-26): option 1.** configure.py makes `tools/cc/eegcc-2.95.3-V1.36-vecmark` from the
stock download with `scripts/patch_vecmark.py` (cc1plus 7410088e) and builds with it. On origin/main
51dd1336, no function changed status except the vec_mark ones: `cRiderSphereTree()` went from 0% to MATCH,
and the two `cExpandMenuItem` constructors went from 69.17%/50.43% to 81.17%/80.43%. decomp.me's
`eegcc-2.95.3-V1.36` is the unpatched compiler, so scratches there still show empty array-constructor
loops. If a newer SN build that fires the peephole on its own turns up, switch to it and drop the patch.

**Counter-example (2026-11-27):** the `cDebugFE` constructor (task 2525) keeps an empty array-constructor
loop in retail that the patched compiler removes. So retail didn't remove every empty loop: that file may
have been built with a different compiler or flags, or the peephole only fires in some shapes. Until
that is understood, leave such functions as documented partials rather than working around the patch.

## Version strings in the SSX games

- SSX 3 PS2 retail, the prototypes (july17, september112003, koreademo, SSX3PS2Demo) and their IRX
  modules contain no compiler version string, only `gcc2_compiled.`.
- The PAL builds (`SLES_516.97` v1.00 and v2.00) have no compiler string either. Their code generation is
  the same as NTSC-U: of the 4,023 functions still unmatched on 2026-11-27, all but 5 (v1.00) or 6 (v2.00) are
  instruction-for-instruction identical once addresses are masked. The ones that differ are PAL feature
  changes (no progressive scan, no SPD dial-up, the European ESRB/network notices, a NTGUI_EU.ELF path, one
  extra help string in v2.00), not a different compiler. So all three builds used the same compiler.
- SSX On Tour (PSP) shows "SN Systems 1.1.03/1.1.04". That is the PSP toolchain, so it doesn't help here.

## Compiler flags

- **-fforce-addr: in use** (2026-11-28). Retail C++ was built with it: 27 partials matched with no losses
  (found by ssx3-opus-2, confirmed by ssx3-opus-1). C units are built without it (dirtysock/tags regresses).
- **-g: possible, on hold** (2026-11-28). With -g on the C++ rule, a whole-repo build goes from 3,643 to 3,644
  matching with no regressions. The one new match is `cFEStateRequestLine::updatePlayListCheckMarks` (88.76% ->
  100%); `tParticleEmitter::stepContinous` improves (75.56% -> 81.11%). GCC 2.95's debug line notes can change
  scheduling, so a retail -g build, stripped afterwards, is plausible. The evidence is one function, though, so
  the flag is not used. Adopt it if more partials turn out to need it. Both functions are marked in
  docs/problematic_functions.md. It does not fix the sprintf argument-order partials.
  **Retested 2026-11-30 at 7,472 matching: rejected.** -g on all C++ keeps the link IDENTICAL but gains 1
  (updatePlayListCheckMarks again) and LOSES 7, mostly template instances: TMemContainer<...>::alloc x3, the
  nash QueryHelper helpX for OverlapEverything/OverlapPatchesAndInstances, RoomMenu<...>::onCommand and
  mergesort__<tInstanceRecord**, InstanceCompare>; updateDropWithSpeed improves 91.2 -> 93.2%. So retail C++ was
  not built with -g as a whole; updatePlayListCheckMarks stays a documented partial.
- **-mno-fix-r5900 / ee-as -no-m5900: no effect** (2026-11-30). The objects objdiff compares are assembled by the EE
  toolchain's own ee-as (cpp_ee_as rule), so GNU as flags never reach them; -Wa,-no-m5900 doesn't remove ee-as's
  position-dependent nops before backward branches either (fe/festateruleselect func_00193DE0, documented).
- **No effect or worse** on the sprintf-order partials (ssx3-opus-2): -fschedule-insns, -fsched-spec-load(-dangerous),
  -mno-mad, -msplit-addresses, -fno-regmove, -fno-caller-saves, -fno-peephole, -mno-memcpy, -fno-defer-pop, -g1
  (no change); -fno-schedule-insns2, -fno-delayed-branch, -fno-sched-interblock, -fno-sched-spec,
  -fno-expensive-optimizations, -fno-strength-reduce, -fno-rerun-cse-after-loop, -fno-gcse, -O3, -Os,
  -fno-omit-frame-pointer (worse).

## Still to find

- **ProDG for PS2 3.02 or later**, or any ee-gcc 2.95.3 "SN BUILD" newer than 1.36 (1.37, 1.38, ...).
  Late-2003 EA titles shipped with whatever SN released in 2003.
- Places to try: other PS2 decomp projects' tools/ folders, archive.org copies of ProDG releases, SDK
  dumps that bundle SN tools, and leaked EA toolchains.

## EA::Math across compilers (2026-11-28)

Question: were EA's math functions (`fSin`, `fCos`, `fATan`, bx/math3d) built separately with another
compiler? Every decomp.me EE GCC (2.9-990721 through 3.2-040921, 15 builds) plus ours was run on them with -O1,
-O2, -O3, -Os, -O2 -ffast-math, -O2 -fno-schedule-insns2 and -O2 -fschedule-insns, each assembled with SN's own
`as -O2 -mabi=eabi` (what the driver runs) and compared word by word with retail.

- **fSin/fCos match with our V1.36 at -O2** (and -O3/-ffast-math/-fschedule-insns, which change nothing here).
  Every GCC 2.9/2.95 build gives the same result, so these functions don't pick out a compiler.
- **The fTrunc-style inline asm is genuine.** With a plain `(int)` cast instead, no compiler matches (23% at
  best): GCC converts into a second register and round-trips through an integer register, while retail
  converts in place (`cvt.w.s`, `mfc1`, `cvt.s.w` on one float register), which is what the inline asm emits.
- **fATan** (96.84% in objdiff) scores the same on every GCC 2.9/2.95 build (93.24% by words); the 991111-01
  builds are much worse. No compiler or flag closes the gap, so it is a source-form problem.
- **GCC 3.2** (all three builds) generates completely different code (0-1%).
- **Metrowerks (mwcps2, 23 builds)** wasn't run: it hangs under wine on its license manager, and the retail ELF
  rules it out anyway (`.gnu.linkonce` sections, GCC 2.x mangling).

Conclusion: no evidence of a separately compiled EA math library; the game's compiler fits.

## A library built with SN 1.14 (0x3D6498-0x3DBxxx)

41 functions from 0x3D6498 to 0x3DB9A0 (all still `_UnknownLib/func_*`) save `$ra` with `sq`/`lq` instead of `sd`/`ld`.
They call only each other, keep their state at `$gp` 0x1730-0x174C, and check a magic number 0x01789A34 before
setting callbacks: probably a precompiled middleware or Sony library linked into the game.

**Tested 2026-12-05:** two test functions were compiled with every EE compiler we have, with `-O2` and each
driver's own assembler (`ee-gcc -c`):

| Compiler | Saves `$ra` with | `func_003D6748` / `func_003D66C0` / `func_003D8170` | `func_003C93F8` (game-side control) |
|---|---|---|---|
| **ee-gcc 2.95.3 SN BUILD 1.14** (`~/ee-compilers/ee-gcc2.95.3-114`) | `sq`/`lq` | **byte-identical** | differs (`sq` instead of `sd`) |
| ee-gcc 2.95.3 SN BUILD 1.36 (ours) | `sd`/`ld` | differs (`sd`) | **byte-identical** |
| ee-gcc 2.96-ee-001003-1 (Sony) | `sd`/`ld` | differs | not tried |
| ee-gcc 3.2-ee-030926 / 3.2-ee-040921 (Sony) | `sd`/`ld` | differs | not tried |

So this block was built with SN ee-gcc 2.95.3 build 1.14, the rest of the game and EA's libraries with 1.36.

**Set up (2026-12-05):** the block's 109 units live in `src/_UnknownLib/sn114lib/`. configure.py builds the objdiff
object of every C unit that starts inside `OLD_CC_RANGES` (0x3D6498-0x3DB9D8) with build 1.14
(`tools/cc/eegcc-2.95.3-V1.14`, fetched from decomp.me on first configure; rule `cc_ee_as_114`), so these
functions decompile like any other C unit. Units that move into named files keep the compiler, because the rule
goes by address. Whether the block is one source file or several isn't known yet; merge the units once file
boundaries are found (static helpers, data layout, a July 17 or other match).
