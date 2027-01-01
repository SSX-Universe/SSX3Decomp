# Lessons for hard-to-match functions (SSX 3, EE GCC 2.95.3)

What we learnt matching the last stubborn partials: functions whose calls, loads, stores and control flow already
agree with retail, but whose registers, instruction order or stack slots don't. Gathered from the workers' notes and
the Fable compiler-dump studies of 2026-12-12 and 2026-12-13. Every lever here matched at least one real function;
the function is named so you can look at the change on main.

For the compiler rules behind these levers (loop hoisting budget, strength reduction, loop reversal, allocation
priority, CSE, scheduling, delay slots, cross-jumping), read [gcc_internals.md](gcc_internals.md).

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
| Retail forms `&local` (`addiu reg, sp, off`) early, ours in the call delay slot | `const T&` bound to a returned temporary | 4.2 |
| Operands of an add in the other order | pointer + int, or an inline accessor | 4.3 |
| A store in the `bnez` delay slot in ours, after the loop in retail | the assignment belongs after the loop | 5.4 |
| A copy (`daddu a3, v0`) at a join in retail that ours doesn't have | gcse copy propagation removed it | 3.9 |
| A near-tie swap in a call-free loop (e.g. t9/s0) | an insn that exists only before reload, like a parameter copy | 3.10 |
| Stores of a zero vector but no `x - 0.0f` in retail, or `x - 0.0f` left in ours | the unit may have been built with `-ffast-math` (seen only in render/bxshadow; not decided, see its entry in problematic_functions.md) | - |
| 1.0f shares a dead loop variable's register, and odd literals such as 0.00066688895f | the variable is set again after the loop (`minZ = 1.0f; maxZ = 3000.0f;`) and the formula is folded: 2/2999 | - |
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
- **A qualified call to an inline base-class handler** (`cFEStateNet::onWidgetPair(pair, event)`, which is only
  `return 0x101;`) instead of the literal keeps an arm's argument copies alive until flow, so jump1 doesn't
  if-convert it and the arm stays separate; jump2 cross-jumps it later. **Matched cFEStateLobbyMenu::onWidgetPair
  (86.36%).** When retail has a return arm that looks redundant, check whether the arm calls the base class.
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
lower-priority pseudo a surviving preference for the skipped register. In updateDropWithSpeed, the PSP build keeps the
crouch result at sp+0x4C separately from the input parameter. With the cChaseSetup getters and rampStep,
using a separate crouch local followed by boost and lift locals matched retail. Assigning the same
expression to the crouchDrop parameter instead left the constants one register low.
In cMagnetModifier::intersect the unused a0 may instead be a preheader-local value.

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
  without changing the final code. (Open: renderBigRadio.)
- **cOverlapList::getpatchesandinstances and gettyped matched 2026-12-15.** The PSP callback bodies
  walk each cell with Cell::getinsidehead (which calls NodeList::gethead) and Node::getnextnode.
  Restoring those inlines in OverlapPatchesCallback and OverlapTypedCallback fixed the order of the
  four octant spills. In gettyped, invalidating numpatches before numinstances fixed the final stores.
- The same hash order decides ties between two PRE temporaries that get registers (equal refs and live length):
  the lower hash gets the lower pseudo number and the earlier register. cAirPredictor::simStep (s5/s6 swapped, n = 147)
  matched at n = 154 once it used the PSP's inline accessors (`tResourceID::Invalid()` +4, `getPatchFlags()` +3). To
  find the n that is needed, compute the hashes for each S and look for retail's order; then look in the PSP debug
  call list for inline accessors the source doesn't use yet. Accessors that return a plain member of `this` add nothing.
- **Library templates count too (LobbyMan::onauthentication, 2026-12-18).** Its spill slots needed S = 155 against our
  153 (n 305). list's `_M_create_node` (src/bx/bxlist.h) built the element with a bare placement new; SGI STL calls
  `construct(&node->_M_data, value)`. That one inline level with a `const T&` parameter adds about two insns per
  push_back before GCSE (n 311, S 155) and the function matched, with no other unit changed. So when n is a few insns
  short, compare the STL/EA helper templates the function inlines with SGI's (construct, destroy,
  uninitialized_copy, copy) before touching the function body.
- **A string literal's label number is part of the hash too.** `*$LCn` SYMBOL_REFs hash by their name, so a function
  in a unity unit (online/all_in_one_network) can tie differently when our separate unit numbers its literals
  differently (BuddyMan::onReceiveMessage: one extra literal earlier in the file gives MATCH). That waits for the unit
  to be rebuilt as retail's unity file; don't spend attempts on it.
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
- **Scalar locals vs local arrays:** A local array (`int columns[13]`) is 16-byte aligned and placed with address-taken
  locals before any block locals. If retail places N contiguous ints at a 4-byte-aligned offset AFTER every inner
  block's address-taken locals, they were N separate scalar `int` variables spilled by reload, not an array.
  Similarly, declaring two address-taken locals (`at`, `left`) in one order and assigning them in the opposite order
  matches stack slots while flipping their store order. **RCMP::AV_SUBTITLE_ARRAY::Init 86.10% → 96.02%** (moving `int n = count - 1;` after `rcmp_sys.Alloc(...)` also placed `addiu -2` in the `jalr` delay slot, +0.71%).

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
- Binding a `const T&` to a returned temporary (`const t2Vector& size = mCrystalList[j].mSize * 0.6f;`) forms `&size`
  (`addiu a2, sp, 0x10`) at initialisation rather than in the later call's delay slot, which also shifts global-alloc
  live lengths enough to flip a saved-register swap. **Matched cSplashManager::update (97.15% → MATCH).**
- In C: sched1 hoists a fixed-address global load over struct-member stores, but not over a store through
  `*(int*)&p->field`. **Used in _TagFileAddTagToMap** (judge case by case whether the cast is plausible source).

### 4.2b A fixed global loaded too early: the store was not a struct-member store
- GCC 2.95's alias.c (`fixed_scalar_and_varying_struct_p`) lets a load of a fixed-address scalar (a global pointer
  such as `cGraphicsMan::TheGraphicsMan`, `_TagFileData`) pass a store to a struct member at a varying address
  (`p->Vector.X = ...`, MEM `/s` in the sched dump). A store through an inlined function's reference result is a
  scalar MEM and blocks the load. So when retail reads a global after a run of stores and ours hoists it above them,
  retail's stores went through a reference accessor.
- **Matched cOVStateHUD1P::renderGlow (83.82%):** the PSP has `float& t2vect::x()` / `y()` (0x14 bytes, returning
  `this`) next to the const `float x() const` loads; `pos.x() -= dw * 0.5f` etc. put the TheGraphicsMan load back
  after the stores. Look for the PSP's non-const accessors (`x()`, `y()`, ...) when this happens elsewhere.

### 4.2c Write header setters exactly as the PSP debug build does
- The PSP's out-of-line copies of small inlines show their expression shape. sDrawState's setters call the
  per-context mask functions twice (`(w & ~DS_ZTEST_MASK(0)) | ((mode << 23) & DS_ZTEST_MASK(0))`); our version with
  a `mask` local scheduled the constants differently. **Matched cGraphicsMan::SetPixelTest (59.38%)** with no change
  to any other user. Check `psp_disasm.py "<class>::<setter>"` before trying operand orders.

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
  doesn't keep a QImode constant apart. (Open: TagFieldSetString for `SImode 37` vs `QImode 37`, and
  `cAnimModel::compile` for `DImode -1` (`~0UL`) vs `SImode -1` (`PartMorphIndex = -1`), where retail keeps both
  hoisted constants in separate preheader registers.)
- **Loop-depth weight of float constants.** When a float constant like `1.0f` is used inside a deeply nested inner
  loop (e.g. `(1.0f - w) * out[k] + w * morph[k]` at depth 4), its loop weight is 10x higher and GCC hoists it into
  a callee-saved FP register (`fs1`). Computing `float invW = 1.0f - w;` right before the inner loop drops `1.0f` to
  depth 3 so GCC rebuilds `1.0f` inline and eliminates the `fs1` save (**cAnimModel::blend 88.70% → 90.21%**).
- **Redundant `if (bound)` around a `for (j = 0; j < bound; j++)` loop.** When retail has only ONE `beqz` guard
  before a loop and computes a loop-invariant expression (`D_0050AB20[layout][i].level`) right after that guard, do
  not wrap the `for` loop in `if (bound) { float level = ...; for (...) }` — that emits a second `beqz`. Put the
  invariant expression directly inside the `for` body and let `loop.c` hoist it into the preheader after the single
  `for` guard. Together with function-scope `int layout = 0;` (matching `daddu a1, zero, zero` in an earlier branch
  delay slot) and `if (...) layout = K;` instead of `? K : 0`, this took **SNDPLATFORM_set3dpos 21.48% → 90.07%**.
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
- **Per-case identical call tail-merging in a `switch`.** When retail's `switch` has NO `beqz` guard before a call
  and branches out of the `switch` on `default:` while each case loads a different argument and jumps to one shared
  call (in a specific case order like `3, 2, 1, 0`), write the call directly inside each `case` in retail's case
  order rather than `T* p = 0; switch (...) { case ...: p = ...; } if (p) call(p, ...);`. GCC 2.95's `crossjump`
  merges the identical calls into one shared tail without the `if (p)` check. Reusing an existing `one` vector
  instead of a duplicate local `t2Vector iconScale(1.0f, 1.0f)` also prevented a stack-frame spill.
  **cOVStateHUD1P::onRender2D 89.96% → 91.63%.**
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
call means the callee takes them by value. **Matched cOVStateHUD1P::renderUberChar (94.03% → MATCH)** once
`cOVStateHUD1P::renderGlow` took `tARGB` and both `t2Vector`s by value (keeping `renderGlow` and `renderRank` at
MATCH, and nudging `onRender2D` 84.63% → 84.70%).

### 5.8 Real struct layouts and inline member predicates
- Replacing parallel placeholder arrays (`D_005367D2[i]` / `D_00536794[i]`) with the real struct array's fields
  (`gNetConfigList[i].strIsp` / `gNetConfigList[i].strDev`) lets GCC share the element base address and match
  retail's offset arithmetic. **Matched cFEStateNetConfig::readNetSettings (96.25% → MATCH).**
- Moving an element check into an inline member predicate (`tCrowd3DInstance::isValid()` returning `~Id.m_uiRID != 0`)
  changes how GCC forms the indexed element address when another field of the same element is read right after.
  **Matched tCrowd3DBlock::removeSection (95.76% → MATCH).**
- **Default constructors on `new`-allocated POD-like classes and exact PSP overloads.** In `cRailModifier::buildXform`,
  the parent-chain walk was calling `animscalemult(XForm, parent, scale)` (which returns `scaled * XForm` — reversed!)
  instead of the PSP overload `animscalemult(const t4Matrix& local, const t4Vector& scale, const t4Matrix& parent)`
  (which returns `local * scaled`), and `scaledOffset` wasn't block-scoped before the loop so its `0x10(sp)` slot
  couldn't be reused after the loop. Finally, adding the PSP default constructor `cRailSpaceNode() { type = kSNT_Rail; }`
  and typing `cRailModifier::Node` as `cRailSpaceNode*` (matching `cFlexRailNode::addSpaceHash`) let
  `Node = new (...) cRailSpaceNode; Node->Rail = this;` match the final 4 store instructions byte-for-byte.
  **Matched cRailModifier::buildXform (96.61% → MATCH).**

- **cFEStateRequestLine::updatePlayListCheckMarks matched 2026-12-15.** An inline getCheckMark(row)
  for the five icon reads keeps the increment below the row test. The first scheduler dump (-dS) shows
  interblock/speculative motions falling from 4/3 to 0/0, as with the earlier -g experiment.

### 5.9 Narrow integer intermediates and load order
- Keeping an intermediate in `unsigned short` (`unsigned short azimuth = smc->azimuth10 * 64; azimuth += seq->azimuth;`)
  preserves retail's 16-bit masking (`andi 0xffff`) instead of widening to `int`.
  **SNDI_midiparsenoteon 94.54% → 98.93%.**
- When two independent array loads cross calls and their saved registers are swapped throughout the function, check
  their source load order (`aa = a[slot]; bb = b[slot];` vs `bb` then `aa`). **iSPCH_AddEvent 95.23% → 97.40%.**

### 5.10 Loop structure and condition polarity
In C merge/loop code, inverting the `compare` polarity (`<= 0` vs `> 0`), using `for (pass = 0; ...; pass++)` instead
of `while` with `pass++` inside, precomputing run pointers, and folding `if (left == leftEnd) ... else if (right ==
rightEnd || compare(...) <= 0)` can change which loop variable spills and match the stack frame and caller-save spills.
**LobbyMSort 80.08% → 91.06%.**

### 5.11 Dynamic static initialisers (singleton self-registration)
When a static initialiser (`__sti__*`) stores `&gObj` into a global pointer `gpObj` at run time (where `T* gpObj = &gObj;`
would be emitted as static data), `gObj`'s class has an inline constructor `T() { gpObj = this; }`. Also check matrix/struct
constructor store order (column-major vs row-major) when static initialiser stores are only reordered.
**Matched `bx/dynamicmem_tail` `func_00320550__Fii` (80.66% → MATCH).**
- When a static initialiser (`__sti__*`) constructs objects in a different order from retail, check header `#include`
  placement for headers that define file-scope statics (like `worldpainter/worldpainterquery.h`). Moving
  `#include "worldpainter/worldpainterquery.h"` to its exact retail position jumped `util/all_in_one_util`
  `func_002D2988` from **46.14% → 76.61%** and, paired with `struct tBEProfileRow { cBEProfileLib charProfile[10]; };`
  (direct `.charProfile[...]` member access in all 13 `be/` users instead of `operator[]`, keeping 0 regressions and
  reproducing retail's 3×10 nested destructor loop), matched **`be/all_in_one_be` `func_0015B028` (50.02% → MATCH)**.

### 5.12 Vector operators, inner scopes, and switch-selected pointers in large HUD/render functions
In large functions with many `t2Vector`/`tARGB` locals (`cOVStateHUD1P::onRender2D`):
- Using `t2Vector` operators (`(to - from) * t + from`) instead of component-by-component construction emits retail's
  intermediate stack temporaries (`swc1` pairs for the difference, product, and sum).
- Wrapping a sub-section (like the uber globe bitmap+glow) in an inner `{ ... }` block lets later `tARGB`/`tRect`
  locals reuse its stack slots (`0x50(sp)`/`0x60(sp)`).
- Replacing an `if/else if` chain (or duplicated `renderBitmap` calls per `case`) with `T* ptr = 0; switch (x) { ... } if (ptr) call(ptr, ...);`
  removes duplicate call-setup live ranges and can drop the function's stack frame to retail's exact size
- Avoid caching constant-index array pointers like `const tHUDDef* def = &defs[K];` across function calls when retail
  accesses `defs[K].field` directly: GCC 2.95 keeps `def` live in a saved register (`s2 = defs + K*sizeof`) across calls,
  whereas direct `defs[K].` recomputes `addiu reg, defs, K*sizeof` on demand and frees the saved register. Replacing 13
  such `def` locals plus changing `signed char letter = 0;` to `int letter = 0;` pushed **cOVStateHUD1P::onRender2D
  84.69% → 93.73%** (frame `-0x480` → retail `-0x470`, 19668 vs 19712 bytes).

### 5.13 Empty array-constructor loops deleted before a branch (`tBxVertex[N]`)
When a local array of a type with an empty default constructor (such as `tBxVertex vertices[5]`, whose `t4Vector` member
has an empty constructor) is declared **immediately before an `if/else` branch**, GCC 2.95's loop optimizer deletes the
empty `for (i = N - 1; i != -1; i--)` constructor loop itself, **but leaves its three setup instructions**
(`addiu a2, sp, offset; addiu a3, zero, -1; addiu a1, zero, N - 1`) dead before the branch. Those dead setup
instructions also pin the array base pointer in `a2` across both branches, so both branch loops compute their end
pointer as `a2 + size` instead of a constant `sp + end`. If the array is declared earlier (before a function call) or
replaced with a plain-float fake struct, those setup instructions either keep the `bne` loop or vanish entirely.
**Matched `cUIListBox::render2D` (94.20% → MATCH, removing `tListBoxVertex`).**

### 5.14 Branch-scoped locals for stack reuse and `bool` materialisation
- Declaring stack-allocated structs (`tARGB colour; tARGB lightMapColour;`) inside only the `if`/`else` branches that
  use them lets a later large local (`cIrradiance light`, 0xA0 bytes) reuse their stack slots at `0x0(sp)`, shrinking
  the frame to retail's exact size and freeing saved registers.
- Materialising a float comparison into a `bool` (`bool inTunnel = m_state[id].m_inTunnel > 0.1f; if (inTunnel)`)
  reproduces retail's `bc1t; li a0, 1; move a0, 0; beqz a0`.
- Avoiding an intermediate pointer local (`rider->AirPredictor->...` directly) reproduces retail's double load of the
  pointer across an `if (rider->AirPredictor->isSimDone())` guard.
**cRenderStateMan::update 93.33% → 97.71%.**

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
  own local first, a sqrt local: all 98.20% or worse. The eventual match is in section 3.5. Retail
  has a real else arm in the ramp; its `= 0` only sits in a delay slot. `kph2cps(60) - kph2cps(30)` folds to the
  `kph2cps(30)` literal, which is why retail divides by the `lo` register.
- cMagnetModifier::intersect (about 16 loop forms): `!=`, unsigned or short `i`, do/while, counting down, an early
  return, walking `info++`, all worse; the PSP `t3Vector(BoundBox.MinPoint)` temporaries score the same.
- EA::Math::fATan / fASin: 1,152 declaration and assignment orders of the first branch compile to the same code; the
  scheduler orders those loads by critical path. Hoisting `kASinCoeff1` before the first `if` drops fASin to 92.41%
  because it removes the reloads in branches 2 and 3.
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
| cOVStateHUD1P::renderUberChar | 93.39% → 94.03% → MATCH | reference stores (4.2); by-value `renderGlow` signature (5.7) |
| SHAPEI_pixeloffset8 | 88.4% → MATCH | all locals declared first, then assigned; found with permute_func (3.1; section 1 step 6) |
| _TagFileAddTagToMap | 91.3% → matched in test, not landed (cast store judged a matching trick) | one variable for two values keeps the copy (3.9); cast store (4.2) |
| cPS2TexMan::Swizzle4Block | 95.0% → MATCH | a local copy of src, an insn only before reload (3.10) |
| SNDDRV_initpacketbuffer | → MATCH | a kept pre-add value (5.6), manager |
| SNDSTRMI_parsedata | 95.33% → 98.86% | a value written in both arms (5.5), manager |
| cFEStateNetConfig::readNetSettings | 96.25% → MATCH | real `NetConfigRecT` struct fields in place of parallel arrays (5.8) |
| tCrowd3DBlock::removeSection | 95.76% → MATCH | inline member predicate `isValid()` on indexed struct element (5.8) |
| cSplashManager::update | 97.15% → MATCH | `const t2Vector&` bound to returned temporary (4.2) |
| SNDI_midiparsenoteon | 94.54% → 98.93% | `unsigned short` intermediate preserving 16-bit mask (5.9) |
| iSPCH_AddEvent | 95.23% → 97.40% | load order of two call-crossing locals (5.9) |
| LobbyMSort | 80.08% → 91.06% | `<= 0` polarity, `for (pass = 0; ...)` and folded merge test (5.10) |
| RCMP::AV_SUBTITLE_ARRAY::Init | 86.10% → 96.02% | 13 scalar `int`s instead of array (3.8), shared `index`, offset scan, assign order, `int n = count - 1;` after `Alloc` |
| cPS2GraphicsMan::DrawScreenTintPass | 74.68% → 77.72% | `x, y, left, u` declared before buffer pages + `u += 32; left += 32` (3.8, 3.9) |
| bx/dynamicmem_tail `func_00320550__Fii` | 80.66% → MATCH | `tIopLoader() { gpIopLoader = this; }` + column-order `t3Matrix` ctor (5.11) |
| SNDPLATFORM_set3dpos | 21.48% → 90.07% | function-scope `layout = 0`, no `if` wrapper around `for (j)` loop, `if` instead of `? K : 0` (4.4) |
| cOVStateHUD1P::onRender2D | 84.69% → 93.73% | `glowing` polarity + inner globe scope, `t2Vector` ops, per-case `renderBitmap` in `case 3/2/1/0:` reusing `one` (`-0x470` frame, 5.1), inline `i \| 2`, direct `defs[K].` instead of `const tHUDDef* def = &defs[K];` (+1.53%), `int letter = 0;`, `buf`/`lines` order, precomputed `mins/secs`, clean `BuildUber` `for` loop (5.12) |
| cPS2GraphicsMan::WriteFogDraw | 77.70% → 80.71% | walked `int stripX = x; stripX += 32` matching `WriteFogBlend`'s strip loop (3.9) |
| cAnimModel::blend | 88.70% → 96.16% | `morphIndex` local + `invW = 1.0f - w` outside morph loop (4.4); direct `levels[l]`/`levels[numLevels]` instead of `tChanMask&` refs + `Weights[f] = 0.0f` after `Total`/`Pending` (+5.33%); `DecodeQuat` `ab = ax * a.y` CSE + `x, y, z, w` store order (+0.62%) |
| cRailModifier::buildXform | 96.61% → MATCH | PSP `animscalemult(local, scale, parent)` overload (fixing reversed multiply), block-scoped `scaledOffset`, `cRailSpaceNode()` default ctor + `cRailSpaceNode* Node` (5.8) |
| CDVD_readstep | 88.86% → 89.41% | `int remain = entry->Size - offset; int length = remain >= size ? size : remain;` matches `a5`/`a6` and `read->Dest = data` in `beqz` delay slot |
| cPS2GraphicsMan::RenderModel | 93.36% → 95.24% | `slot->State.Unknown8` before `key.Value` + `mpDeferMan` reload (+1.07%); fixed transposed `turn` matrix in column-major `t4Matrix(16 floats)` ctor (+0.42%); inline `min`/`max`/`centre` in `toModel` aligning `0x30..0x50(sp)` (+0.39%) |
| cUIListBox::render2D | 94.20% → MATCH | real `tBxVertex vertices[5]` declared right after `SetDrawLayer` before `if (!tooWide)` (5.13) |
| cRenderStateMan::update | 93.33% → 97.71% | branch-scoped `colour`/`lightMapColour` (`0x330` frame), `bool inTunnel`, direct `rider->AirPredictor->...` (5.14) |
| cInstanceNode::buildMeshMat | 99.48% → MATCH | PSP `animscalemult(child, scale, parent)` inline returning `child * scaled` with `scaledOffset` before `offset` + block-scoped first-mesh `scaledOffset` (`0x160` frame, 5.8) |
| be/all_in_one_be `func_0015B028` | 50.02% → MATCH | `tBEProfileRow profileLib[3]` (`charProfile[10]`, direct member access in 13 `be/` users, 0 regressions) + `#include "worldpainter/worldpainterquery.h"` in retail position (5.11) |
| util/all_in_one_util `func_002D2988` | 46.14% → 76.61% | `#include "worldpainter/worldpainterquery.h"` moved after curves & menu colours (5.11) |
| CDVD_readstep | 98.78% → MATCH | clamp the `size` parameter in place instead of a separate `length` (the movz then frees one register less, so sched1 issues the earlier store first) |
| cPS2GraphicsMan::WriteFogDraw | 96.58% → MATCH | `bottom = y + height` after the first call: an add in a call's delay slot that is spilled right after the call was computed after the call (reorg fills from the fall-through); a call kept inside the TEX0 expression instead of a width local; two loop walkers (texture `u`, screen `stripX`) because strength-reduced increments come out per biv, each biv's givs in reverse discovery order |

## Using the GameCube build (2026-12-14)

The SSX 3 GameCube executable was built from the same game code with Metrowerks CodeWarrior 2.x at `-O4,p`. CodeWarrior
follows the source's statement and case order much more literally than GCC, so a function that matches on the GameCube
shows the original control flow, and that form can then be tried on the PS2. cSSXAudio::LoadTriggerBank was stuck at
93.22% (sprintf argument setup order). The GameCube copy matched 81/81 only with the second switch written as
`case 1: return 1; case 2: return -1; case 0: { ...; return -1; }`, and the same form then matched on the PS2.
Method: write a standalone .cpp with only the structs the function touches (GameCube offsets differ), compile it with
CodeWarrior, compare against main.dol, then port the control flow back. Only for shared game code: PS2-specific
code (VIF/DMA, IOP sound, CD) has no GameCube twin.

## Draw-state masks in loops

In sDrawState, name the complemented field mask with a local `int mask` before merging the field.
In alphaTestMode also name the masked, shifted value before the mask. This changes which constants
EE GCC moves out of loops. Check the saved registers before the loop and the loads inside it.
This matched cGame::renderVideo and cHUDRiderPart::renderProgress and improved cCrowdMan2d::renderFlashes
from 75.22% to 93.56%. Const and unsigned locals produced different code. The PSP setters use mask
helpers, but field positions differ between platforms. Use the PS2 shifts.

## Luno value cleanup and instruction words

The PSP version of cLunoVar::remove checks for a function after the table case and calls castFunc.
The function destructor is trivial. Even though the call disappears, spelling out that destructor
changes register allocation in the inlined assignment. Both cLunoVM::run overloads then match.
In cLunoTable::set, construct a chained entry from its index and value directly in setNext.

In cLunoVM::execute, the PSP byte loads come from one instruction word. A union of the word, its
operand bytes, the jump target and the literal types reproduces the PS2 shifts and stack slots.
Read the C-call argument count from the instruction both for the call and for the subsequent
subtraction. Keeping it in a separate local made GCC keep numArgs in s8 across the switch.

The GameCube comparison at main.dol 0x800f0cd4 confirmed the same switch cases and inline cleanup
before integer stores. CodeWarrior calls the comparisons and unary operators out of line, so its stack
layout does not predict PS2 stack slots.

The PSP map names the nil object luno::gLunoNil. Keep the splat label D_004C9098 until objdiff can
associate all three HI16 relocations in cLunoVar::operator+ with their shared LO16. The current object
uses section-relative .bss relocations. At +0xC8 objdiff displays the first colour in .bss instead.

## MIDI note bitfields

In SNDI_midiparsenoteon, read smc->bend into a signed char between scaling the channel azimuth
and adding the sequence azimuth. This matches the width of SNDPLAYOPTS::bend and schedules the
7-bit mask before the 16-bit mask. An int local at the same point left those instructions reversed.

## Defer manager spill order

In cPS2DeferManager::BuildChain, extract the signed texture IDs from the low and high halves of
TexKey.Value in the usage pass and keep the segment end in a long. Together these reproduce the
three spill offsets. Either change alone left the offsets permuted. Keep the local cTexKey in the
submission pass, where EnsureResident takes the two halves of the copy.

## Loop padding in the AI and backend unity builds

The EE assembler inserted extra nops before loop branches in three separately compiled files.
The loops copy virtual tables in cRiderHandler's constructor and cPlayer's destructor and copy
career data in cBELibrary::readFromData. The assembler's decision depends on earlier code in
the same translation unit. Compiling the beginning of each retail unity unit in text order
removed all three differences without changing the functions, flags or matching rules.

For NTSC-U, src/ai/unity_ai.cpp covers cmpturn through player and src/be/unity_be.cpp covers
beintnewrace through belibrary. These are partial reconstructions of the larger unity units
described in docs/data_sections.md. The grouping only applies to the C++ comparison build.
Individual retail objects and unit names stay separate. Use the base_path in objdiff.json for
the compiled object. The old per-file Ninja targets are aliases for the shared object.
After extending a group, check every member for changes to inlining, literals and loop padding.

Check the nop positions relative to each function symbol. A zero instruction word in the
middle of a copy loop changes its branch distance. The one trailing alignment word below
falls after the constructor returns. The numbers are for commit 5d20de08d.

| Function | Retail bytes | C++ bytes | Retail nops | C++ nops |
| --- | ---: | ---: | ---: | ---: |
| cBELibrary::readFromData | 1344 | 1344 | 8 | 8 |
| cRiderHandler::cRiderHandler | 5600 | 5596 | 6 | 5 |
| cPlayer::~cPlayer | 6200 | 6200 | 0 | 0 |

All internal nop offsets agree. Only the constructor has a retail nop at offset 5596.
After configuring with `python3 configure.py -a`, repeat the individual checks in the venv.

```sh
python3 scripts/check_func.py be/belibrary readFromData__10cBELibraryPv
python3 scripts/check_func.py ai/riderhandler __13cRiderHandleri
python3 scripts/check_func.py ai/player '_$_7cPlayer'
```

Use the original file order supported by the text map and unity initialisers. Adding dummy
functions also shifts loop positions and tells us nothing about the original source. The
full link checks the retained assembly, so run the C++ comparisons separately.

## Temporary scope in cSunHalo::Process

Declare camPos before the block, assign the negated view offset inside it, then copy camPos
into the transform result. Copy the result back before leaving the block. The compiler can
then reuse the result slot at sp+0x10 for sunPos. Declaring the result before the negation
instead changes where GCC puts the intermediate vectors. This matched in d019ea488.

## Reusing the sample count in cPS2LensFxMan::sampleZBuffer

The clipped halo path replaces the sample count in f3 with half the box area. Both paths
use f3 as their divisor. Assigning `samples = area * 0.5f` in the clipped path instead of
declaring a separate half-area local matched the loop accumulators and the final division.
Look for a register that changes meaning where two paths compute the same kind of result.

## Flag copies and spill order in cBEBoltDB::compactTables

Test bit 7 directly on bolt->Unknown34, find the career slot, then read the flags into a local
for the four category tests. GCC keeps the loaded word and emits the expected copy before the
bit test. Moving the local just before findSlot loses the copy. Keeping the player index in
the for-loop declaration then puts the table size at sp+0x3C and the next player at sp+0x40.
Explicit byte-count locals moved those spills elsewhere.

## Box copies in cRailModifier's constructor

Retail builds the instance box at sp+0, copies it to sp+0x20 and the member, then reuses
sp+0x20 for the expansion vector. A helper returning a named box reverses the slots. A
local box followed by an explicit copy gets the slots right, but expand(100.0f) still
materialises the margin address and moves two stores. Constructing the margin with
(100, 100, 100, 0) and applying it to the two corners matches the stores and both VU
operations. Check the next use of a temporary's stack slot when the copy itself looks right.

## Scheduling in cSSXAudio::UpdateMusic

The first volume clamp feeds a branch on the current air time. Writing the bounds as
`(airTime <? full) >? 20.0f` lets GCC put max.s in the branch delay slot. The fMin and
fMax inlines issue the same operations through assembly constraints and put max.s earlier.
Switching just this clamp raised the score from 98.80% to 99.70%. Changing the two inner
level clamps alone left the original score unchanged.

## Handplant balance interpolation

In cHandplantControl::update, compute slow before fast and use EA::Math::fAbs for the
absolute tilt. Add the fast contribution first in the final blend. The fAbs inline emits
abs.s before the Terminus store and leaves the slow and fast rates in the correct registers.
Keeping fabsf while permuting the arithmetic had stalled at 98.65%. Here the assembly
constraint helped, while in UpdateMusic the native min and max operators matched.

## Reading the board matrix in cBoardWakeFX::update

The wake growth and fade clamps both need the native min and max operators. Together
they recovered the entire line update loop. For the spray position, a file-local inline
taking the animation model and bone index returns the matrix by const reference. Each
row access then adds base + scaled index in retail order. Reversing the operands of
ordinary pointer addition left GCC generating scaled index + base. A single cached
matrix pointer also lost the separate loads used by the three rows.

## Tunnel and landing fades in cRenderStateMan::update

Compute the decayed tunnel value once and use rider->isInTunnel() to choose whether to
add 0.1. Together these recover the address register and the move on the false path.
For the air-time blend, subtract fadeTime from total before the comparison. The original
total is dead once fadeTime is computed. Reusing total recovers the float registers and
moving the subtraction outside the branch puts it into the bc1f delay slot. The other
path still uses left and fadeTime to interpolate the landing colour.

## The loop pass's move budget (cIrradiance::AddDirectional, 54% to MATCH, 2026-12-16)

`scripts/rtl_dump.sh <file> "-dL"` writes the loop pass's decisions. Each loop is processed twice. A loop-invariant
insn (a constant load, a `this + offset` row address) is moved out only while `T - 3 * (moves so far) >=` the loop's
insn count ("N real insns" in the dump), with T = 127 or 128 here for a one-use insn; the rest print "not desirable".
An address that stays in the loop is then not strength-reduced, so it is recomputed from the index each iteration.
So when retail hoists a different number of constants, or indexes some rows where ours steps a pointer, the loop
has a different insn count at that pass, not a different expression. Count what must have been moved in each pass
to get the insn count retail's loop had, then look for source that adds or removes that many insns.
In AddDirectional the missing five insns were the `3z^2 - 1` term, which the source computes inside the loop (the
loop pass hoists it, which costs budget). Other signs used there: a value reloaded from its stack slot right after
the store means the temporary that held it was reused (`k = c * A; sh[0] = k; k = c * B; ...`); a product register
that is scaled in place (`mul f11, f11, f17` after the store) means a named local that is stored and then scaled.
The GameCube copy (found by its float constants, `gcfloat.py`) confirmed the terms but is a slightly different
revision (its literal order differs).

## Camera ground avoidance (2026-12-16)

In cCamera::avoidGround, replacing fMax with the native `ratio >? 0.05f` recovered the
retail scheduling of the raised position and the saved constants (95.58% to 99.77%).
Putting the squared flat length before the squared full length under fSqrt then matched
all 1896 bytes under check_func. Reordering the sum with fMax still in place had failed.
Test operand order again after changing how GCC sees a dependent operation.

## Lobby channel entry count (2026-12-16)

In cFEStateLobbyMenu::onWidgetPair the retail loop reads mNumEntries even though
every path returns 0x101. GCC dropped the standalone getNumEntries() call. Walking
the channel and list arrays together and breaking on an empty list kept the lbu at
0x318. GCC also peeled the first iteration, so there are two copies of the load
in the code but only one executes on a match. Check the paths to the loads before
counting memory accesses. That first pointer loop produced 124 bytes. Retail has 84 bytes of assembly
and an 88-byte symbol including alignment.

The counted do loop improved this to 86.36%. Advancing the index before the
comparison lets GCC fill a normal branch delay slot with the increment. Advancing
it at the loop test instead produces a branch-likely instruction. Declaring the
list pointer first and advancing it first recovered both pointer registers.
The empty-list branch still adds two instructions.

## Fog strip coordinates (2026-12-16)

In WriteFogDraw a copy of x for the scissor and strip loop had no effect before
the screen-size calls. Assigning it after the two offsets separates the x used
to centre the viewport from the strip coordinate used to write the packet.
That change took the match from 81.17% to 91.11% and recovered the 1168-byte
size. Declaring the strip coordinate before offsetX brought it to 91.14%.
When testing a shorter live range, try both sides of intervening calls.

## Check the render initializer's relocation targets (2026-12-17)

The earlier kOpaqueWhite32 name at gp+0x2928 was descriptive. The PSP name
is kAnimIDInvalid. Its tAnimID(-1, -1) initialization explains the byte and
word stores at 0x39398C and 0x393A18. The old four-byte colour version and
standalone bitfield experiments did not recover that access sequence.

Crystal and drop tint bounds share values. Reordering their definitions
raised the score from 98.11% to 98.62%, but the register that retail uses
for CrystalTintMin then referred to DropTintMin. Compare relocation targets
as well as opcodes when equal constants are stored to distinct objects.

## Fog texture fields (2026-12-17)

In WriteFogDraw, forming the lower TEX0 fields in a named local before the
format and CLUT fields gives retail's OR order (95.79% to 96.58%). Naming
only the format pair leaves GCC free to compute it first. Check the order of
the two independent calculations when their final OR already matches.

## Strength-reduced increments and delay-slot adds (2026-12-18)

In a loop that writes several coordinates derived from one counter, loop.c reduces each giv to its own register
and emits the increments per biv, each biv's givs in reverse discovery order (record_giv prepends to the list;
`-dL` shows "giv at N reduced to (reg R)"). So when retail increments the reduced registers in an order that no
statement order of one walker gives, the source walked two variables. In WriteFogDraw a texture `u` and a screen
`stripX`, both from x and both advanced by 32, matched; naming the coordinates inside the loop only fixed the order
at the cost of the registers. DrawScreenTintPass walks `u` and `left` the same way.

An add sitting in a call's delay slot whose result is stored to the stack right after the call was computed after
the call in the source: reorg fills a call's slot from the fall-through too. WriteFogDraw's `bottom = y + height`
belongs after the first GetScreenWidth() call, with H read into its own local before it.

A value clamped in place (`if (limit < size) size = limit;` on a parameter) is one pseudo less at the conditional
move than `length = ... ? ... : size`, which can flip a sched1 register-weight tie (CDVD_readstep).

## Stores of one constant: the store where its register dies goes first (2026-12-23)

sched1's rank_for_schedule prefers, at equal priority, the insn with the lower register weight, and a store whose
value register dies there has weight -1. So in a run of stores of one constant (or one variable), the store written
*last* in the source is issued *first* once the constant is ready; the rest follow in source order. Read retail's
order the other way round: the first store of a run in retail is the one the source wrote last. PATH_createstream
matched this way (98.06% to MATCH, about 20 compiles): Unknown2E's -1 store is retail's first of the byte -1 stores,
so it is written after the fades and the level copies; `State = 2` is issued after LoopNode's store, so it is written
after LoopNode. A store also waits for an earlier load of memory it may alias (an anti dependence): writing
`PreviousController = 0` after the `pfstate->DefaultController` read, and the State store after the `volscale`
read, put them after those loads as in retail.


## A capped expression written out twice, as a MIN macro does (2026-12-31)

`float across = x * 1.5f < 1.0f ? x * 1.5f : 1.0f;` is not the same to the compiler as `float v = x * 1.5f; v < 1.0f ? v : 1.0f`.
With a named value jump1 turns the ternary into a preset plus an `if`, and cse's path runs straight through it, so
later 1.0f constants are replaced by the register the function already holds. With the expression written in both places
(what a `MIN(a, b)` macro expands to) the arm still computes something at jump1, the join keeps two uses and the cse
path stops there; the final code has the preset shape all the same. Signs of it: a fresh `lui/mtc1` or an extra
`mov.s ft3, fs0` for a constant already in a register. It gave updateRockSpray (99.49% to MATCH) at once, and in
updateChunkySpray the extra insns also pushed the `ids[i]` giv below "worth while", so the loop counts up as in retail.

A float constant's loop hoisting depends on whether it comes from an inline: `Speed / 2.52f` has life 1 and stays in the
loop, `Speed / cps2kph(70.0f)` has life 4 and is hoisted. `FXRand(1.0f) * kph2cps(18.0f)` puts 500.0f in the *second* loop
pass (after 0.75f); `FXRand(500.0f)` moves it in the first. Check round km/h values for any speed constant.

## Kept copies, leftover constants, one-call arguments (2026-12-31)

- `const int stride = blockSize;` (a const local initialised from a variable) set in an earlier block than its uses keeps
  its copy through cse and gcse; a plain local doesn't (cBlockMan::init).
- A `li K` nothing uses is the constant of a comparison whose arms ended up identical and were merged: the source has an
  if/else chain that assigns the same value in each arm (cSSXAudio::ResetMusicLevel).
- Writing a nested call and its arithmetic directly in the outer call's argument list, instead of through locals, changes
  the order of address evaluation and what the loop pass moves (cPS2GraphicsMan::EnumerateDisplayModes).
- **Loop counters and loop locals: check each loop's registers.** When retail keeps `i` in different registers in different loops of one function, each loop declared its own (`for (int i ...)`). One shared `int i` or shared local is a single global pseudo and moves everything around it (BuildDepthFogTable: 103 differing instructions to 37 from this alone).
- **`x = bracket(lo, x, hi);` differs from using `bracket(lo, x, hi)` in place:** assigning back to the variable gives the extra copy and `movz` instead of `movn`.
- **A value built in one register from its first term** (`and a1; or a1,a1,..; or a1,a1,..`) is `v = a; v |= b; v |= c;`, not one expression.
- **When gcse hoists a stack array's address out of a loop** and retail forms it in the loop preheader instead, the original passed the element to an inline (`fill(samples[i], colour)`). A local pointer, a reference or plain indexing all get hoisted (GetTexel).
- **A frame 0x10 bigger with one more saved register** means one more value is live at the busiest point. Look for a value we fold into another register there and give it its own local.
- **A sum kept in a high-priority register that our named local never gets:** try no local at all and write the sum out at each use; cse and gcse make their own pseudo for it (DrawScreenTintPass, `y + height`: 117 differing instructions to 35).
- **Spill slots number in declaration order, scheduling follows assignment order.** When the two disagree in retail, the locals were declared together and assigned later (`int x, y, ...;`).

## Joins: which statement was written in each arm (2027-01-01)

- **A `nop` after a `jal` that several arms jump to, or a value copy kept right before that call, means the call was written in every arm** and jump2 merged the copies. Writing it once after the join gives different argument-move order and no leftover copy. cMCOverlayManager::SetState needed `SetFileSlotInfo(...)` in each arm.
- **The place of a switch case decides what cross-jumping merges.** jump2 compares each jump with the code before its target label first, then with other jumps to the same label, latest in the source first. Moving a lone `flag = false; break;` case to its natural enum place changed whole-case merges into tail merges as in retail (SetState, 93.17% to MATCH).
- **A test already decided on one path before a join is two sequential ifs, not if/else:** `if (linked) { A } if (!linked && B) return; f(linked ? x : y);`. jump threading sends the first test past the second, and cse then knows the flag in the fall-through block (iSPCH_AddEvent, 97.40% to MATCH).
- **Callers show a function's parameter order.** Argument moves are scheduled in parameter order when nothing else separates them, so the order of integer and FP moves at the calls gives the declaration (renderBar).
- **Slot order tells who never had a register.** Pseudos without a register after global-alloc get stack slots in declaration order; one that reload takes a register from gets its slot after those.
