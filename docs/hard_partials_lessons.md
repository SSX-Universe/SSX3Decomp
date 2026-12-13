# Lessons for hard-to-match functions (SSX 3, EE GCC 2.95.3)

What we learnt matching the last stubborn partials: functions whose calls, loads, stores and control flow already
agree with retail, but whose registers, instruction order or stack slots don't. Gathered from the workers' notes and
the Fable compiler-dump studies of 2026-12-12 and 2026-12-13. Every lever here matched at least one real function;
the function is named so you can look at the change on main.

Status: living document. Version 2, 2026-12-13 (adds Fable D and E's lessons and the manager's levers of the day).

## 1. How to work a stuck partial

1. Read the function's row in `docs/problematic_functions.md` first, and don't repeat what's listed.
2. Check the PSP debug build. 59 of the 138 partials of 2026-12-13 exist by name in it, and it's unoptimised: one
   stack slot per local and statements in source order. Run `scripts/psp_disasm.py "<Class::method(args)>"` and
   compare its locals and statement order with our source. A local or temporary the PSP has and we don't is the
   section 3.5 case. (Not in it: the SNDSTRM*/SNDDRV*/SHAPE sound-library functions and sphTreeRLE.)
3. Classify the diff before editing anything (section 2). Most wasted attempts come from treating a code-shape
   problem as a register problem, or the reverse.
4. Count first. Compare loads, stores, calls and branches with retail. If any count differs, it's behaviour or
   shape (a missing store, an extra read, a merged arm), not allocation. Fix that before anything else.
5. For a pure register or order difference, dump the compiler's decisions (section 6) and find WHICH value took
   the register retail uses, and why. Pick the lever for that cause. Random edits rarely work: an automated search
   of about 460 random variants per function on 52 near-matches found 1 match. The dump-guided approach matched about
   one function in two on 2026-12-12 and 3 in 9 on 2026-12-13.
6. For a small leaf function where only declaration, statement or operand order is in doubt, search the orders with
   `scripts/permute_func.py` (thousands of forms per minute). It found SHAPEI_pixeloffset8 in 47 s over 8,900 orders,
   but only once the search space included the right named local: an earlier 630-form search without it failed.
7. Stop after 20-30 real attempts and write what you tried in the row. Name the cause if you found it.

A blind rewrite from the asm alone (2026-12-12, three functions) landed on the same code and the same scores as the
existing bodies. For functions above about 97%, the shape is usually right and the gap is a compiler tie; don't
start over.

## 2. Read the diff: symptom → likely cause

| What the diff shows | Usually means | Section |
|---|---|---|
| Two values swap registers; everything else identical | allocation order or a priority tie | 3 |
| A value sits one register lower/higher than retail, a register skipped | a pseudo retail has and we don't (or the reverse) | 3.5 |
| Retail uses a callee-saved (s/fs) register for a constant that never crosses a call | a user variable initialised to that constant and reused | 3.6 |
| A chain kept in one register in retail, split across two in ours (or the reverse) | a variable set once vs reassigned in place | 3.4 |
| The same instructions in a different order, same registers | scheduling: aliasing, a hoist, or a dying register pulled forward | 4 |
| Retail loads a global or static after some stores, ours before | the stores went through references | 4.2 |
| A constant `li` hoisted out of a loop in ours, in-loop in retail | loop.c's hoisting threshold | 4.4 |
| Arms merged in one build and separate in the other; a call tail shared or duplicated | cross-jumping (tail merge) | 5 |
| One field read twice in retail, once in ours | an aliasing store between the two reads | 5.2 |
| `and; or C1; or C2; or C3` in retail, one `or` in ours | bitfield stores | 5.3 |
| Stack slots rotated, code otherwise identical | spill-slot order from GCSE hashing | 3.8 |
| Operands of an add in the other order | pointer + int, or an inline accessor | 4.3 |
| A store in the `bnez` delay slot in ours, after the loop in retail | the assignment belongs after the loop | 5.4 |
| A copy (`daddu a3, v0`) at a join in retail that ours doesn't have | gcse copy propagation removed it | 3.9 |
| A near-tie swap in a call-free loop (e.g. t9/s0) | an insn that exists only before reload, like a parameter copy | 3.10 |
| One constant in two registers in retail, one register in ours | loop.c merged two hoisted constants | 4.4 |
| A copy among the loop preheader's hoisted insns | the loop body held an invariant equal to that value | 4.4 |
| `cvt.w.s` uses a different FP scratch register | reload picks it by what's live at the conversion | 4.6 |
| Block-local temps go v1,v0,v1,a0 in retail and v0,v1,v0,v1 in ours | a value written in both arms of an if/else | 5.5 |
| A field updated with adds in ours, a kept pre-add value in retail | a saved copy of the old value | 5.6 |

## 3. Register allocation

GCC 2.95 assigns registers in two passes: local-alloc for values that live inside one basic block, then
global-alloc for the rest. Most register swaps come from one of the rules below.

### 3.1 Global-alloc order
- Pseudos are allocated in descending priority: `floor_log2(refs) * refs / live_length * 10000`. Ties go to the
  lower pseudo number. The inputs are the "Register N used R times across L insns" lines in the `-dl` dump.
- Declaration order sets pseudo numbers, independently of where the variable is first assigned (manager,
  2026-12-13). To change a tie, declare all locals first and assign them later in a different order.
- GCSE temporaries always get the highest numbers, so they lose ties.
- Pass 0 of `find_reg` only reuses hard registers already in use. Of two call-crossing pseudos that don't conflict,
  the higher-priority one takes the s-register an earlier pseudo vacated; the other gets a new one.
- All call-clobbered registers count as "already used", so for a pseudo that crosses no call, pass 0 only skips
  registers preferred by lower-priority conflicting pseudos.
- A global pseudo prefers the register of the local pseudo it's computed from (the first operand). It takes the
  lowest-numbered preferred register that doesn't conflict ("preferences" lines in the `-dg` dump). A preference
  is dropped if the pseudo itself conflicts with that register.

### 3.2 Live length comes from scheduling, not the source
- Live length is counted in post-sched1 order: from the set to the death or block end, per block.
- The first scheduling pass pulls forward the instruction where a register dies, so the LAST use of a variable often
  comes out FIRST (manager, 2026-12-13).

### 3.3 Levers that change a priority without changing the code
- **Constant pseudos have doubled live length.** In local-alloc's `update_equiv_regs`, every pseudo with a
  `REG_EQUIV` note (a constant or literal load) gets its live length doubled, halving its global priority; the
  `-dl` dump shows, e.g., "4 times across 32 insns" for 16 real insns.
- **Repeated constant sets double the live length.** Each set of a pseudo to the same constant as the previous set
  doubles its live length (halves its priority). Splitting `case 0: case 4: x = -1;` into two arms, each with its own
  `x = -1; break;`, lowers x's priority. Cross-jumping merges the duplicate blocks after allocation, so the final
  layout doesn't change. **Matched cSSXAudio::BigChallengeBegin.**
- **Hoisted single-use constants.** A local set once to a constant and used once in another block is moved to just
  before its use after sched1, while an in-place literal is scheduled early by sched1. The final order is the same;
  local-alloc sees different lifetimes. Try `float k = literal;` a block, or an if/else, before its single use.
  Exactly one set and one use. **Matched cGroundMotion::step** (two constants).
- **Early return versus break.** A `return K` inside an if puts `v0 = K` before the branch, and sched1 hoists it, so
  v0 is live through the block and temps are pushed off it. If retail uses v0 for temps before a conditional return,
  the source used `break` to a shared final `return K`. **Matched cFEStateCharEquip::onWidgetMenu.**

### 3.4 Block-local or global: count the deaths
- A pseudo is block-local only if it has exactly one death. `p = f(p)` through a temp gives two deaths and sends p to
  global-alloc, which can't tie it to the temps that feed it.
- In retail's asm, a chain kept in ONE register means a variable set once (or `+=`). A pattern like
  `lh v0; sll v0; addu a0,a2,v0` or `addiu v1,a0,K; and a0,v1,m`, not tied, means a variable reassigned in place.
  **Matched PATH_addmapfile** (two pointer locals realigned in place).
- Local-alloc pads each lifetime by one insn on each side. A value born in the insn right after another dies can't
  share its register; one insn of gap can. That's why short temp chains alternate v0/v1 and the third goes to a0.
- Local-alloc orders block-local values by `floor_log2(refs) * refs / (death - birth)`, ties to the one born first;
  each takes the first free register. A two-register swap inside one block is usually a near-tie, and moving one
  insn across either lifetime's boundary flips it.

### 3.5 A register skipped means a missing (or extra) pseudo
If both of two values sit one register higher in retail (ft1/ft2 where ours has ft0/ft1), something in retail
occupies the lower register: a higher-priority pseudo that conflicts with both, a lower-priority one that prefers it,
or a block-local value overlapping both. If none of ours can play that role, retail's source has one more variable
that's coalesced away in the final code. Look for a PSP accessor, a getter returning a reference, or a temporary the
PSP code has (`scripts/psp_disasm.py` shows its locals).

The usual mechanism is global-alloc's `regs_someone_prefers`: in pass 0 a pseudo skips every register preferred by a
lower-priority pseudo that conflicts with it, unless it prefers that register itself. So retail has a pseudo that's
allocated after the affected ones, is live with them, prefers the skipped register and has no hard conflict with it.
Preferences come from `set_preference` (a destination and its first operand, when one side is a hard register or a
locally allocated pseudo) and spread through `expand_preferences` when one dies in the insn that sets the other and
they don't conflict. Read the `N preferences:` lines (`scripts/rtl_alloc.py`). A fix gives a longer-lived,
lower-priority pseudo a surviving preference for the skipped register. (Open cases: updateDropWithSpeed, where every
float pseudo that conflicts with both is live into a block whose temps already sit in ft0, so its preference is
pruned; and cMagnetModifier::intersect, with a0 unused, which may instead be a preheader-local value.)

### 3.6 A constant in a callee-saved register
A constant held in an s or fs register although it never crosses a call is a reused user variable: one initialised to
that constant, CSE'd as the constant, then reassigned and held across calls. Declare the later variable earlier with
`= 0.0f` where retail's `mtc1 zero` sits. **cOVStateHUD1P::onUpdate 98.23% → 98.69%** from this one declaration.

### 3.7 Pointer + int operand order
GCC puts the pointer first in pointer + int whatever the source says; int + int keeps the written order. If retail has
`(plus idx*size base)` and ours `(plus base idx*size)`, the base was integer-typed. **Matched cCrowdSys::MIDI_Play**
and DevvyDont's FocusCallback::operator().

### 3.8 Stack-slot order
- Spill slots go in ascending pseudo number for pseudos global-alloc left without a register.
- For GCSE PRE temporaries, the number follows hash-bucket order: hash = `(13258 + base_regno + offset) mod S`.
  S was `((n + 64) / 2) | 1` for cOverlapList but `(n / 2) | 1` for renderBigRadio, with n counted in the `-dF` dump.
  Check S against the `-dG` dump before trusting either formula.
- So slot rotations in otherwise identical code mean the insn count before GCSE, or a base pseudo number, differs; the
  statement shapes are fine. A fix needs a few surviving insns added or removed once per function, which is hard
  without changing the final code. (Open: cOverlapList gettyped/getpatchesandinstances, renderBigRadio.)
- The same hash order decides ties between two PRE temporaries that get registers (equal refs and live length):
  the lower hash gets the lower pseudo number and the earlier register. cAirPredictor::simStep (s5/s6 swapped, n = 147)
  matched at n = 154 once it used the PSP's inline accessors (`tResourceID::Invalid()` +4, `getPatchFlags()` +3). To
  find the n that is needed, compute the hashes for each S and look for retail's order; then look in the PSP debug
  call list for inline accessors the source doesn't use yet. Accessors that return a plain member of `this` add nothing.
- Short-loop nops: the EE assembler (inside ee-gcc; it builds obj/current) sometimes adds two or four nops before the
  backward branch of a long copy loop (cBELibrary::readFromData 20 insns, cRiderHandler's constructor and ~cPlayer 11
  insns). The compiler output is identical to retail's; whether the nops appear depends on how much the file has
  emitted before the loop (small test functions placed before readFromData remove them). The function's C++ is right;
  the difference is in what the unit emits earlier. `nopscan.py`-style check: all `!!` rows are blank-vs-nop.
- Ordinary spilled locals (not GCSE temporaries) get their slots in pseudo order, and a block-scope local gets its
  pseudo where its block is expanded. Declaring some of them at function scope, in a chosen order, changes the slot
  order without changing the code. cPS2GraphicsMan::DrawCharModel (two slots swapped) matched this way, but only as a
  combination a random search found: sixteen declarations at the top plus three small statement moves; all sixteen
  hoisted cleanly scored far worse. Hand-tried single hoists (six forms) had not moved it. For this symptom, run the
  random permuter instead of trying forms by hand.
- Moving a `t2Vector` local's declaration into an inner block doesn't move its slot relative to an inlined callee's
  frame, which is allocated at its first use.

### 3.9 Copies at a join and gcse copy propagation
A copy `b = a` across a join survives only if `a` or `b` is set again later in the same block. Otherwise gcse
replaces the later uses ("COPY-PROP: Replacing reg 119 in insn 129 with reg 120" in the `-dG` dump) and cse2 deletes
the copy. In retail's asm: a value computed into v0, copied at a join, and v0 reused later in that block for another
value of the same variable. Fix: one variable holds both values. **Matched _TagFileAddTagToMap** (an `offset`
variable holds the new entry's address, then the data end). A second pointer local, an inline helper,
`entry += numTags` or recomputing the address were all copy-propagated away.

### 3.10 Insns that exist only before reload
A parameter copied into a local (`unsigned char* block = src;`, then walk `block`) adds one insn in block 0 that's gone
by the final code but lengthens live ranges at allocation time. That's enough to flip a near-tie: in Swizzle4Block,
dst "used 5 times across 52 insns" (priority 1923) against the `i + 1` PRE temp's 4 across 43 (1860). Compute both
priorities first; if they're within a few percent, look for such an insn. **Matched cPS2TexMan::Swizzle4Block.**
840 forms of declaration order, index expressions and `n++` placement didn't.

PRE temporaries: `i + 1`, `j + 1` and `src + 0x40` at the ends of nested loops become gcse temps ("PRE/HOIST: end of
bb 1, insn 278, copying expression 33 to reg 172"), numbered in hash-bucket order (3.8).

## 4. Scheduling and instruction order

### 4.1 sched1 ranks
Critical path first, then (before reload only) fewer registers born, then original order. Costs: inline asm 1,
memory and constant loads 2, FP add/mul 3, div 6. sched2 has no register-weight rule, so it can undo a sched1 order
that local-alloc already used.

### 4.2 References block hoisting; pointers and struct members don't
- Stores through a reference (`float&`) block sched1 from hoisting later loads of globals or static members.
  Struct-member stores through a pointer don't. "Retail loads a global after vector or scale stores, ours before"
  means the stores went through reference accessors (the PSP t2vect `x()`/`y()` return references).
  **Matched cOVStateHUD1P::renderMissionIndicator** (setScale written through `float&` locals);
  renderUberChar 93.39% → 94.03%.
- The same for reads: a `const T&` local bound to `ptr[variable]` keeps later reads through it behind earlier stack
  stores; a `const T*` local lets sched1 hoist them. **Matched cOVStateHUD1P::renderFinishMessage.**
- In C: sched1 hoists a fixed-address global load over struct-member stores, but not over a store through
  `*(int*)&p->field`. **Used in _TagFileAddTagToMap** (judge case by case whether the cast is plausible source).

### 4.3 Inline accessors load early
In `a + f(b)`, an inline by-value accessor is expanded before operand 0, so b loads first while the add keeps its
operand order. Operands loaded in the opposite order with the same add order point to an accessor on the first-loaded
operand. **Matched renderMissionIndicator** (`at.x + vecX(centre)`).

### 4.4 Loop-invariant hoisting
loop.c hoists a single-set invariant (such as an inlined `li 56` for an array stride) when
`threshold * savings * lifetime >= real insns in the loop`; the threshold was 64 for a loop containing a call. Both
loop passes count (the second, after strength reduction, is 1-3 insns smaller). A hoisted constant with no
s-register is rematerialised by reload, and the block's local-alloc changes. Read the `-dL` dump ("Loop from A to B:
N real insns", "moved to"). Fix: get both passes to at least 65 with insns that survive (real loads and address
arithmetic; dead copies don't count). **Matched cFERider::updateModelsLoad.**

Two more loop.c behaviours:
- **combine_movables** merges two hoisted equal constants when the first scanned is as wide or wider, each is set once,
  and the later one isn't live outside the loop. The `.loop` dump shows it as "Insn 159: regno 153 ... move-insn
  matches 150". If retail keeps the two constants in separate registers, its source must make one unmergeable: live
  outside the loop, wider than SImode, or scanned before the other. `char` locals are SImode pseudos, so a char local
  doesn't keep a QImode constant apart. (Open: TagFieldSetString, where any other constant in the store gives
  retail's exact layout.)
- **load_mems** hoists a load out of a loop only if no store in the loop can alias it. A const-qualified path is
  hoisted ("Hoisted regno 226 r/o" for `descs[pool].NumBlocks`); a non-const member read next to a `char**` store
  isn't. A copy sitting among the preheader's hoisted insns in retail means the loop body held an invariant equal to
  that value. (Open: cBlockMan::init, where retail's stride is such a copy of the block size.)

### 4.6 The float-to-int conversion register
`cvt.w.s`'s FP scratch is still `(clobber (scratch:SF))` in the `-dl` dump, so reload picks it. `order_regs_for_reload`
skips registers that are fixed or live before or after the insn, then prefers ones holding no live pseudo, lowest
number first, in sched1 order. `(int)a` with one other float live gets f2, with none f1. So when retail uses `$f4`,
f0, f1 and f3 each hold a live value at the conversion in retail's source, or the conversion isn't a plain cast.
No compiler flag explains it (-g variants, -O1/-O3/-Os, no scheduling, no gcse, -mfp32 and SN 1.14 were all tried).
(Open: MIX_setlowpass, iSNDcalcvol and six conversions in SNDI_precalcaztospkrvol; solving one may solve all.)

### 4.5 Small order levers (cOVStateHUD1P::onUpdate)
- `x += cond` versus `if (cond) x++` flips the `addu` operand order.
- `a = b = K` versus `a = K; b = a` decides whether the load goes to a scratch register and is then copied.
- A float pair written twice to one stack slot means two temporaries, not one named local.

## 5. Code shape

### 5.1 Cross-jumping (tail merge)
- Cross-jumping only merges arms whose final instructions are identical, registers included. To keep an arm's
  store separate, write it with a different operand order in that arm; to get a merge, make the arms' last
  statements textually the same.
- **Reverse tail merge.** When retail shares a call tail that ours duplicates, look at how each case ends. A case
  ending `f(a, b); return;` and another reaching the same call after the switch via `break` are two copies to GCC;
  turning the early `call; return;` into `break` makes one shared call. That can change which OTHER arms merge.
  **cFEStateStats::onWidgetEvent 94.76% → 96.58%.**
- Duplicate arms that set the same constant cost nothing in the final code (they're merged after allocation), so
  they're a free allocation lever (3.3).

### 5.2 A field read twice
A field read twice in retail where ours reads it once usually means a store that may alias it sits between the two
reads in the original statement order. Move the first read, or the call that uses it, before that store.
**PATHI_queuenode 93.69% → 96.56%.**

### 5.3 Bitfields
Retail `lw; and MASK; or C1; or C2; or C3; sw` on one word, where our constant expression folds into one `or`, means
the original assigned bitfields one after another. Add a bitfield view of the word and assign the fields in retail's
order. **PATHI_serviceaction 95.81% → 96.43%.**

### 5.4 Stores around loops
A store that retail does once after a loop, but ours puts in the `bnez` delay slot, belongs after the loop in source.

### 5.5 A value written in both arms
When retail's block-local temps alternate v1,v0,v1,a0 where ours go v0,v1,v0,v1, a value we hold in a variable
across an if/else join is really written in both arms: each arm stores the result, cross-jumping merges the tails and
reorg lifts the shared load into the delay slot. **SNDSTRMI_parsedata 95.33% → 98.86%** (manager).

### 5.6 A kept pre-add value
`x += 4; x += 0xC; p = base + x; x += 0x800` on a ushort field matched only as
`ushort t = x; x += 0xC; p = base + x; x = t + 0x80C`: retail kept the pre-add value in a register and didn't re-mask.
**Matched SNDDRV_initpacketbuffer** (manager).

### 5.7 Arguments passed by value
A 16-byte tARGB passed by value is passed by pointer and copied by the callee at entry; an 8-byte t2Vector with
constructors is passed as a pointer to a caller-made temporary. Every caller copying the same arguments just before a
call means the callee takes them by value. Lead: cOVStateHUD1P::renderGlow (byte-identical in a scratch build with a
by-value signature; needs a header and symbol change).

## 6. Tools

| Tool | Use |
|---|---|
| `scripts/check_func.py <unit> <sym>` | the only proof of a MATCH; `--unit` scores the whole unit |
| `scripts/permute_func.py` | compiles hundreds of variants of one function per run (~150/s) and ranks them; for small leaf functions where only statement, declaration or operand order is in doubt. It compares gp-relative operands as text, so a target with resolved gp offsets never reaches diff 0; if every variant, including the current body, scores far off, the compare isn't working, not the source. Cut preludes at the first `INCLUDE_ASM`: VU0 inline asm in a prelude fails in plain `as` |
| `scripts/psp_disasm.py "<Class::method(args)>"` | the PSP debug build's unoptimised code for a function: one stack slot per local, statements in source order |
| `scripts/rtl_dump.sh <file> "-dS -dl -dg"` | writes GCC's per-pass RTL dumps for one unit to `rtl_dumps/` |
| `scripts/rtl_alloc.py <file> <function>` | each pseudo's refs, live length, priority, calls crossed and final register, plus global-alloc's preferences (sections 3.1-3.5) |
| `scripts/rtl_block.py <dump> <function> --block N` / `--regs P...` | one basic block in compact RTL, or every block's insns marked where given pseudos appear (sections 3.2, 3.4, 4) |
| `scripts/rtl_gcse_hash.py <file> <function>` | the insn count before GCSE, the hash bucket count, reg+const expressions in hash order and PRE's temporaries (section 3.8) |
| PSP debug build (`psp_class --methods`) | accessors, references and temporaries the PS2 source likely had |
| DevvyDont `//100%` bodies (`devvy_body.py`) | exact expression forms for functions it matched |
| confman headers (reference only) | exact float values and names for literals |

## 7. Dead ends (don't repeat)

- Random text mutations (operand swaps, statement swaps, `if (x)` ↔ `if (x != 0)`) on near-matches: 1 match in 52
  functions, about 460 tries each. They can't create the variables or forms the levers above need.
- Blind rewrites of functions above ~97%: same code, same score.
- `__builtin_fabsf` in place of the asm `fAbs` changes scheduling costs and made cGroundMotion::step worse.
- Rewriting inline accessors (setShadowOffset, setColor, SetDrawLayer) as direct member access didn't move
  renderBigRadio's instruction count (8 variants).
- A union for t2vect doesn't change rule 4.2 (identical score on renderMissionIndicator).
- updateDropWithSpeed (about 50 forms over two days): hoisting each constant into a local, a zero local, a TargetSpeed
  local, moving fastSpeed earlier, `float factor = 0.0f` without an else, if-form and `x < 0 ? 0 : x` clamps, a
  two-evaluation clamp, rampStep inline or with early returns, nested ternaries, a `range` local, the max term in its
  own local first, a sqrt local: all 98.20% or worse. The PSP getters on cChaseSetup wouldn't change the RTL. Retail
  has a real else arm in the ramp; its `= 0` only sits in a delay slot. `kph2cps(60) - kph2cps(30)` folds to the
  `kph2cps(30)` literal, which is why retail divides by the `lo` register.
- cMagnetModifier::intersect (about 16 loop forms): `!=`, unsigned or short `i`, do/while, counting down, an early
  return, walking `info++`, all worse; the PSP `t3Vector(BoundBox.MinPoint)` temporaries score the same.
- EA::Math::fATan: 1,152 declaration and assignment orders of the first branch compile to the same code; the
  scheduler orders those loads by critical path. Lead: write the kASinCoeff1 read before the first `if`.
- TagFieldSetString: char locals (merged by cse), a for-init or function-scope local (wrong register, loaded before
  the guard), a duplicated escape arm (wrong layout).
- cBlockMan::init: stride locals (propagated away); `Groups[pool].Size` as the stride (86.3%, not hoistable).

## 8. Not allowed, however well it matches

goto in C++ (C library code may keep one only if it alone matches); empty `do { } while(0)`; `volatile` casts or
variables to steer codegen; unused padding locals; register pins or asm register variables; FAKEMATCH scaffolding
(dummy variables or returns that exist only to shape registers or the stack frame); added inline asm; extern "C" in
.cpp; new `#ifndef SKIP_ASM` blocks defining asm-only D_ data. Behaviour must match retail exactly. A local that is
ordinary C++ but exists to add one instruction (cFERider::updateModelsLoad's `model`) is borderline: say so in the
submission.

## 9. Case log

| Function | Before → after | Lever |
|---|---|---|
| cSSXAudio::BigChallengeBegin | 98.40% → MATCH | duplicate constant arms (3.3) |
| cGroundMotion::step | 99.87% → MATCH | hoisted single-use constants (3.3) |
| cSpeechInstance::FindBank | 99.12% → MATCH | declaration order (3.1), found by the mutation loop |
| PATH_addmapfile | 98.66% → MATCH | reassigned-in-place locals (3.4) |
| cCrowdSys::MIDI_Play | 98.43% → MATCH | int + int operand order (3.7) |
| cOVStateHUD1P::renderMissionIndicator | 98.38% → MATCH | reference stores, inline accessors (4.2, 4.3) |
| cFEStateCharEquip::onWidgetMenu | 97.65% → MATCH | break to a shared return (3.3) |
| cFERider::updateModelsLoad | 98.47% → MATCH | loop hoisting threshold (4.4) |
| cOVStateHUD1P::renderFinishMessage | 95.50% → MATCH | const reference local (4.2) |
| cOVStateHUD1P::onUpdate | 98.23% → 99.70% | reused zero variable and small order levers (3.6, 4.5) |
| cOVStateHUD1P::renderUberChar | 93.39% → 94.03% | reference stores (4.2); by-value lead (5.7) |
| SHAPEI_pixeloffset8 | 88.4% → MATCH | all locals declared first, then assigned; found with permute_func (3.1; section 1 step 6) |
| _TagFileAddTagToMap | 91.3% → matched in test, not landed (cast store judged a matching trick) | one variable for two values keeps the copy (3.9); cast store (4.2) |
| cPS2TexMan::Swizzle4Block | 95.0% → MATCH | a local copy of src, an insn only before reload (3.10) |
| SNDDRV_initpacketbuffer | → MATCH | a kept pre-add value (5.6), manager |
| SNDSTRMI_parsedata | 95.33% → 98.86% | a value written in both arms (5.5), manager |
