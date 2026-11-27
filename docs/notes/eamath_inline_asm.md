# EA math and inline asm: report (2026-11-28)

What we know about EA's math code on the PS2, how our inline asm stands, what a sweep of every available compiler
showed, and how DevvyDont's SSX 3 decomp handles the same code.

## 1. The functions

EA's math lives in `EA::Math` (names from the PSP debug map). On the PS2, five of the functions are real
(out-of-line) functions sitting together at 0x31BE50-0x31C350. The rest are inline in `include/eamath.h`.

| Function | PS2 address | State | Source of the name |
|---|---|---|---|
| `fSinCos(float, float&, float&)` | 0x0031BE50 | **matches** (2026-11-28) | PSP map; same registers on the EE ($f12, $a0, $a1) |
| `fSin(float)` | 0x0031BF60 | **matches** | PSP map |
| `fCos(float)` | 0x0031C040 | **matches** (2026-11-28) | PSP map |
| `fASin(float)` | 0x0031C128 | 96.31%, same behaviour (fATan's delay-slot issue) | PSP map; arcsine body (±1/√2 split, fATan's polynomial) |
| `fATan(float)` | 0x0031C228 | 96.84%, same behaviour | PSP map |

Inline on the PS2 (in `eamath.h`): `fAbs`, `fSqrt`, `fTrunc`, `fFloor`, `fCeil`, `fMin`, `fMax`, `fExp`, `fLog`,
`fPow`, `fATan2`, plus the global helpers `minradian`, `deg2rad`, `rateslide` and `bracket`. The PSP has
`fACos`, but no PS2 copy has been found.

**File (settled 2026-11-28):** they are part of `bx/math3d.cpp`, 0x31B088-0x31C350. The July 17 prototype's
assert strings for `math3d.cpp` and its `math3d.h` sit in the copies of 0x31B9B0, 0x31BB30 and 0x31BCB0, directly
before the same five math functions in the same order. The PSP map has the same run in its bx object: `det2x2`,
`det3x3`, `det4x4`, `adjoint`, then EA::Math. The unit was split as `scripter/nismenu` before (wrong) and starts
after `bx/ps2main`'s last function (0x31B008, which calls LoadExecPS2). DevvyDont's decomp keeps these functions at
the end of `bx/ps2main`.

## 2. Our inline asm

All of it is in the two shared math headers, as the 2026-11-27 ruling allows. It is listed as unconfirmed in
`docs/problematic_functions.md`.

| Header | Blocks | What |
|---|---|---|
| `include/eamath.h` | 5 | `fAbs` (abs.s), `fSqrt` (sqrt.s), `fTrunc` (cvt.w.s + cvt.s.w), `fMin` (min.s), `fMax` (max.s) |
| `include/vector.h` | 13 | VU0 vector operators: `-`, `+`, `*` (scale), `/`, `+=`, `-=`, `*=`, length (`~`), dot (`*`), matrix copy and scale, and more |
| `src/bx/math3d.cpp` | 2 | the truncation inside fSin/fCos (`cvt.w.s`, `mfc1`, `cvt.s.w` on one register) |

### Evidence each one is real

- **The fSin/fCos truncation is confirmed.** Written as a plain `(int)` cast, no compiler reproduces it (23% at
  best). GCC converts into a second register and copies the value back through an integer register. Retail
  converts in place on one float register, which only the asm form emits.
- **`fAbs`, `fSqrt`, `fMin`, `fMax`:** GCC 2.95 has no way to emit `abs.s`, `sqrt.s`, `min.s` or `max.s` from
  plain C at -O2 (no builtins, and `fabsf` calls the library). Retail uses them inline all over the game, so they
  must come from asm or an intrinsic in EA's header.
- **The VU0 operators:** retail is full of `lqc2`/`vmul`/`sqc2` sequences that GCC 2.95 cannot generate. They have
  to be asm.
- **The `"memory"` clobber on the VU0 scale (new 2026-11-28).** Retail re-reads memory after `operator*(t4Vector,
  float)`. With a `"memory"` clobber on that operator, cWipeoutMotion::throwRider matches, and a full matching
  diff showed no other function changed. initSpringNodes went from 80.98% to 83.17%. The same clobber on
  `operator-` gained nothing and lowered initSpringNodes, so it stays off there. `volatile` together with the
  clobber cost three matches, so `operator*` is not volatile.

## 3. The compiler sweep (could EA's math be a separately compiled library?)

fSin, fCos and fATan were compiled with every EE GCC available on decomp.me (2.9-990721, 991111 and its variants,
2.95.2 SN v2.73a/v2.74, 2.95.3 SN v1.07/v1.14/v1.36, 2.96, and all three 3.2 builds) plus our patched v1.36, each
with -O1, -O2, -O3, -Os, -O2 -ffast-math, -O2 -fno-schedule-insns2 and -O2 -fschedule-insns. Everything was
assembled with SN's own `as -O2 -mabi=eabi` and compared word by word with retail.

- **fSin/fCos:** 100% on every GCC 2.9/2.95 build at -O2/-O3. They don't single out a compiler, but ours fits.
- **The truncation:** a plain-cast version matches on no compiler (see above).
- **fATan:** the same 93.24% (word score) on every 2.9/2.95 build, and no flag set improves it. The gap is in how
  the source is written.
- **GCC 3.2:** completely different code (0-1%).
- **Metrowerks** (23 mwcps2 builds): not run. It hangs under wine on its license manager, and the retail ELF rules
  it out anyway (`.gnu.linkonce` sections, GCC 2.x mangling).

**Conclusion:** no sign of a separately compiled math library. The game's compiler (SN v1.36 family) fits, and
the inline asm is part of EA's source rather than a workaround. The downloaded compilers were deleted after the
test; decomp.me's `decompme/compilers` releases can supply them again.

## 4. DevvyDont's decomp

DevvyDont's decomp (`~/devvy-ssx3`, reference only) does the same thing in substance but organises it differently.

- **The math functions themselves aren't decompiled:** fSinCos, fSin, fCos and fATan are still `INCLUDE_ASM` in
  `bx/ps2main`. They call 0x31BE50 `fSinCos` too, declared `extern "C"` with pointer arguments; ours has the PSP's
  C++ signature.
- **Inline asm everywhere, not in shared headers:** about 609 source files contain asm blocks, often written fresh
  per file and sometimes per function (helpers named after an address, such as `vu0ScaleMemWM_136DE0`). Their
  truncation is the same `cvt.w.s` / `cvt.s.w` pair we have in `fTrunc`, copied into each file that needs it.
- **`"memory"` clobbers on nearly all VU0 blocks** (about 1,160). That is what got them throwRider and
  initSpringNodes at 100%, and it led to our `operator*` change. Their initSpringNodes uses per-function helpers
  with `.set noreorder` and the clobber on both subtract and add. Ours shares one header, so we could only keep
  the clobber where it helps everywhere.
- **No deg2rad helper:** they write the factor as a literal, `0.01745329424738884f` (63 uses), which is exactly
  our `deg2rad` constant, 3.141593f / 180.

**Takeaways:**
- Our approach (one set of shared math headers, PSP names, C++ signatures) is the more faithful structure.
- Theirs proves the memory-clobber behaviour.
- The two decomps agree on every constant and instruction sequence checked here.

## 5. Still open

- fATan at 96.84%: scheduling in the `x < -1` branch.
- initSpringNodes at 83.17%: one register still shifted.
- getInvertScale (93.92%) and getOffAxisScale (98.08%): float register allocation.
- The rest of math3d: the matrix inverse (0x31B6C8), 0x31B748/0x31B7A8, the two slerps (0x31B9B0, 0x31BB30) and
  0x31BCB0 are unnamed; the PSP keeps them inline.
- fASin at 96.31%: the same delay-slot load order as fATan, in its first branch. Solving one should solve both.
