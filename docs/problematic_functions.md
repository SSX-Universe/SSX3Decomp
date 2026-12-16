# Problematic functions

Functions that didn't reach `MATCH` after repeated attempts and need review. See "When a function won't
match" in [AGENTS.md](../AGENTS.md) for when to add one.

**Status** is one of:

- `equivalent`: the readable C++ in `src/` behaves the same as the original but doesn't compile to the same
  instructions.
- `literal`: the readable attempt behaved differently, so it's commented out (with notes) and replaced by a
  correct but less readable transcription of the asm.

Add new entries at the bottom of the table, and put details in a section below it.

| Unit | Symbol | Best | Status | What differs |
|---|---|---|---|---|
| sound/ssxSFX | `Lift__9cSSXAudioP6cRider` | 98.76% | equivalent | Same calls and stores. The volume clamp `max(min((int)(speed * 127), 127), 64)`: retail ends it `bnez a0, end; s7 = v (delay); s7 = 127` with the first `v < 127` test jumping to that final `s7 = 127`; ours makes the second min a conditional move (`s7 = 127; movn s7, v, a0`), 8 bytes shorter. Tried: the clamp on an `int` local (both tests become conditional moves), the whole expression as the macro argument, an if/else on the min, the PSP inline `getAudioSpeed_0_to_1()` as the argument (the current form; it gives retail's first two tests), a min statement before the clamp, `int twoPlayer`, the max as an if/else, a ternary and an if over a default of 64 with the min expanded in each arm (95.65–98.57%), and the clamp as `long`, with `127L`, on a named `int` and as `const int`. Retail's redundant second `v < 127` branch says the min is expanded twice; nothing tried keeps it a branch. 2026-12-12 (manager, 6 tries): the g++ `<?`/`>?` operators for both (96.41%), only the min (97.81%) or only the max (96.83%); MIN outside MAX (98.35%); the clamp in float (92.56%); a nested ternary on a raw local (96.83%). 2026-12-13 (manager): the PSP debug build calls getAudioSpeed_0_to_1 four times and expands the clamp as `(MIN(x,127) < 64) ? 64 : MIN(x,127)` with the inner MIN as `tmp = 127; if (x < 127) tmp = x`. Tried from that: short, char, unsigned char and unsigned short volume (98.68-98.70%), the PSP shape as if/else (95.65%), with the default-127 inner if (98.76%, 8 bytes short), and eight orientations of the two macros (`a < b ? b : a`, `64 > m`, `x > 127`, `127 < x`, `x >= 127`, `64 <= m`: all 98.57%). 2026-12-15: Kept the PSP default-127 upper clamp. The lower branch now matches. A speed local, a named limit, short-circuit tests and ternaries all retained the conditional move or duplicated the speed conversion. |
| fe/festatecharequip | `buildItemList__17cFEStateCharEquipi` | 98.98% | equivalent | Register allocation only: retail gives the profile s3 and &mItems s4, the first loop's counter s5 and the item copy s6; ours swaps both pairs. Tried 2026-12-12 (manager): MEM_fill before the count store (96.76%), the profile fetched before the database (93.04%), `&mItems[0]` and declarations at the top (98.98%). DevvyDont matches it only with a FAKEMATCH (duplicated `if (self) {...} else {...}` arms in the second loop that stretch a live range); their plain form is 99.01%. Also: Callee-saved register names only: retail has the profile in s3 and the mItems address in s4 (ours s4/s3), and the store-mode loop counter and mItems base in s5/s6 (ours s6/s5). Matching loop shape: both loops as index for loops, the store-mode add guarded by `!(flags & 0x20) ? (entry->Unknown2 & 2) : hasOwnedItems(...)`. Tried: MEM_fill(&mItems), split declarations of profile and count, no equipping local, loop 1 as one || condition (fixes the registers but hoists the -1 compare constant into s8: 95.19%), loop 1 as a ternary, nested ifs or goto; earlier: pointer and countdown loops in eight forms 2026-12-13 (manager), from scripts/rtl_alloc.py: two near-ties decide it. (1) The profile (13 refs / 130 insns = 3000) loses to the second loop's counter (7 / 46 = 3043); retail has the profile first, which needs its live length at 128 or less. (2) The first loop's counter (7 / 61 = 2295) loses to the hoisted mItems copy (9 / 116 = 2327); retail has the counter first, which needs 60 or less, e.g. the counter's preheader copy after the list-pointer copy. Tried: a `tEquipItem** items = mItems` local used by both loops and qsort (99.38%: fixes tie 1, but the copy retail makes in each loop preheader is gone and the add's operands swap), the same without qsort (95.25%). Retail does make the copy per loop (reorg merges the two into the delay slot at +0xA8), so the committed mItems form is the right shape. 2026-12-16: Reused findSlot in both loops (98.98%). Ten tests including single-loop substitutions, a profile reference, item pointers per loop, postincrement, combined flags, cached flags or ID and reloading the list element gave no improvement. |
| sound/ssxMusic | `UpdateMusic__9cSSXAudio` | 99.70% | equivalent | Same code and size. Retail gives the inlined isSimDone flag a1 and the AirPredictor copy a2 (ours the reverse), and the two level clamps use fv1 where ours uses fv0 (max.s scheduled earlier). Tried 2026-12-12 (manager, 9 tries, DevvyDont's shape): a done local, DevvyDont's `int state; int done = 0; if (...) done = 1` and a bool form (98.80%); a predictor local (98.57%); `level` as char (98.80%), int (96.36%), short (97.96%), unsigned char (96.92%). Also: First written 2026-12-10 from the DevvyDont body (cSSXAudio_UpdateAirTimeVolume): same size (1152 bytes), calls, stores and branches. Left: register allocation only: the sim-done flag and the air predictor swap a1/a2, and retail fills the volume clamp's max.s into the branch delay slot where ours puts the 127 load, with the two level clamps using fv1 where ours uses fv0. Tried: isSimDone() and the explicit SimState test (same), a named predictor local (98.57%), the volume as its own variable (98.95% at 1156 bytes), chained or in-place clamps, a separate raw level, and `max` declared before the ratio. Using the native min/max operators for the first clamp and getAirPredictor recovered the branch delay slot (99.70%). Varying the other clamps, using a separate level or reusing an existing float, naming the prediction flag in two scopes and moving play did not fix the remaining register swaps. |
| util/menu | `render__14cGraphMenuItemRC5tRect` | 98.80% | equivalent | 2026-12-16 (helper): frame fixed (0x1E0). The cause: through setGraphColour the curve colour's address is made before the loop, GCSE/PRE hoists `%hi(kGraphLineColor)` to before the first loop of the function (the vertex constructor loop) and cse2 makes that hoisted register the canonical one, so it lives in s7 across the plot box and zero line. With the colour loop written out in render (kGraphLineColor.A... in the loop body) the copy register lives into the loop, local-alloc moves the high back to its use and s7 is gone. The externs must also be non-const (util/all_in_one_util.cpp defines the colours as plain globals): with const, the colour loads are unchanging and are scheduled above the draw-layer store (92.87%). The other two colours stay on setGraphColour (all three written out: 93.84%). Left: the curve loop, where retail copies the point address (Points + i*8) into two more registers (`daddu a2, v0` for Points[i-1].y, `daddu v1, v0` for Points[i]) and increments i later (2108 of 2120 bytes). Tried for that (2026-12-16): references from/to (97.97%, frame back to 0x1F0), an `int prev` index (97.89%), `&Points[i]` with point[-1] (98.81%), t2Vector copies (96.05%), the positions written straight into position.x/y in three orders (95.28-95.54%), x0/x1/y0/y1 order (97.74%), scale-first and offset-first sums (98.72%). Before (97.05%): ours keeps %hi(kGraphLineColor) in s7 from the plot-box setup on (an extra saved register, frame 0x10 bigger); retail builds it with lui right before the curve colour loop. Tried 2026-12-12 (manager, 8 tries): non-const colour externs, a pointer in setGraphColour, scoped loop counters (all 97.05%); the colour loop written inline (92.87%), a pointer walk (92.70%), the colour by value (78.89%), the colour set before SetDrawLayer (86.57%). DevvyDont's body is not a matching reference (it never stores the line positions). 2026-12-12 DevvyDont's //100% form: line strips through TheGraphicsMan and draw state through GrMan, non-const colour externs, and the colour loops written out at each site (92.87%/82.02%): no gain; ours keeps %hi(kGraphLineColor) in s7 from early on, so the frame is 0x10 bigger. |
| sound/musicsys | `__9cMusicSysiii14eSOUNDDEF_MODE` | 99.29% | equivalent | The cMusicSys constructor (was func_002B28C0). Same operations; only register allocation differs: retail keeps %hi("GLOBAL") (D_004A3570) in s8 from the top of the body, CSE'd for both FindSection and the strcasecmp in the song loop, and rematerializes the constant 1; ours keeps 1 in s7 (shift, ADDTOFE compare, CATEGORY store), so 0x420 moves to s8 and the GLOBAL high part is recomputed. The compiler-generated virtual-base setup and stack vtables match. Tried: a local for the GLOBAL pointer (at the top and before the parser), `section` starting as GLOBAL, a sized extern (goes gp-relative), non-const externs, 1UL / cast / local mask, for/while/break forms of both parser loops, statement order around rewind. `*DisplaySongName[i] = *D_004A35A8` (non-const extern) gives retail's single-pointer init loop; `Songs[i] = song` after the new gives its store order. Also: The ADDTOFE test goes through a unit-local inline equality, which stops the constant 1 being held in s7 and gives retail's registers throughout (97.94% before). Left: that test itself compiles to `xori; bnez` where retail has `li v0, 1; bne`; and retail's cBankMonitor vtable is still the unnamed D_00483B48. Tried for the test: plain, switch, ternary, casts, a const local and other helper operand orders (all hoist the 1 again or give xori); changing the shift or the category store has no effect. Testing true, unsigned, long, reversed operands and a cast directly, plus category assignments and shift or group constants through references, still hoists 1. Retained the inline comparison at 99.29%. |
| render/irradiance | `Rotate__11cIrradianceRC8t3Matrixii` | 57.06% | equivalent | Rotation of the lighting of channels first to last: rows 7..9 as a vector (M v), rows 1..6 as the quadratic form (M Q M^T). Every term and its order of addition were taken from retail's instructions. What's left is register allocation and scheduling: retail's frame is 0xA0 (ours 0xB0) and it spills fewer subproducts. Tried: matrix locals by row or column and const, row loads in retail's order, the linear rows first, doubled values as locals. No PSP copy of it. 2026-12-12 (w2): retail and ours have the same mul.s/add.s counts; retail has 3 more spill loads and 1 fewer spill store, nothing missing. **2026-12-16:** symbolic execution of both sides (`~/ssx3-manager-tools/sym/mipsfp.py`) shows identical expression trees, identical operation counts (78 mul, 48 add) and the same sharing; the GameCube copy (0x80218944) has the same terms. The whole gap is register allocation: retail leaves m00, m01, m10, m20, r7, r8 on the stack (frame 0xa0); ours keeps m01 in a register and instead spills r1 and three more products (frame 0xb0). m01 has 8 uses in the loop, so its allocation priority is above every row value; nothing tried lowered it: declaration order of the rows and of the matrix elements (6 orders, 56.0-57.65%), elements read inside the loop (48.78%), `rotation[a][b]` used directly (28.65%), linear terms updated in place (54.63%, right size 1016 but frame 0xc0). A permuter target. **2026-12-16 (helper, no gain):** with `rtl_alloc.py`: the r values are block-local but local-alloc leaves r1 (12 refs, live 194), r7 and r8 to global-alloc; the six FP registers left go by priority to m12 5411, m22 5168, m02 4855, m21 4523, m11 4444, m01 3885 (17 refs), then r1 1855 misses. Retail gives that last register (f13) to r1 instead of m01, so in retail m01 ranks below r1: either m01 has fewer counted refs (but the expression sharing is the same) or r1's live length is much shorter. Tried: a local `t3Matrix m = rotation;` copy (frame 0xe0), the loop on `first` itself (57.00%), element declaration orders m00,m10,m01.. (57.06%), retail's load order m00,m22,m01,m10,m02,m20,m11,m12,m21 (56.15%), m01 first (57.02%). |
| fe/ovstateeventresults | `onCreateScreen__30cOVState_PEAKCHALLENGE_RESULTS` | 97.99% | equivalent | Register allocation (retail keeps event-6 late in s7, human in s8) and the 0..3 medal test: retail is a four-compare chain (`beqz`, `== 1`, `== 2`, `!= 3`) over one body, ours folds to one range test (sltiu 4). Writing the help text's time/score test as `event - 6` again instead of the `kind` local gave 95.62%. Tried for the chain: `medal == 0 \|\| medal == 1 \|\| ...` on a local, on the array element, nested, negated and on a local enum (all fold), an else-if chain or a switch with the body repeated per case (92.53–94.93%, not merged back), and a volatile local (95.94% but 32 bytes longer). 2026-12-11 (w2): 95.78% -> 98.15% with the 0..3 medal test as four separate `if (medal == N) goto won;` statements (fold-const cannot merge separate statements into the sltiu range); retail's beqz/==1/==2/!=3 chain now matches. Left: retail moves the help text pointer into s0 in the beqz delay slot and builds the ranking address in a0; ours moves it first and uses v0. Tried for that: iRanking[human] in every test, an unsigned medal, help and medal declared before assignment (98.15% each); also nested won bools (97.14%) and a fall-through switch (95.51%). 2026-12-12 (w2): the medal chain's gotos replaced (no-goto rule) by the place read through an inline call in an || chain, as CheatToggle does it (97.99, same as the goto form); a bool helper with separate returns 95.41. DevvyDont's //100% body uses goto for it. Left: the place load's registers (retail a0, ours v1) and where s0 takes the help text. Also: the help text kept as cUIThing* and cast at each call, and the last test as `!(... != 3)` (97.99 each); the place in an int local, which folds the chain to a range test (95.62). |
| camera/race/racealgorithms | `updateHalfPipeCam__21cLookAtChaseAlgorithmRC11cChaseSetupf` | 99.67% | equivalent | Store order of two assigned vector results (HalfPipeFullOut and HalfPipeRotator against their return temporaries); which product register the shared angleInRadians inline uses for (a.a)(b.b) (retail keeps the inbound look's; the (b.b)(a.a) form fixes it but breaks calcPitchHeading); two float registers in the inlined tquat::setAxisAngle. Tried assignment expressions, scoped and named quaternion temporaries, locals in the helper and both argument orders 2026-12-12 (w7, DevvyDont //100% shape): `ZAxis * 100.0f` (99.67%); angleInRadians written out in the function as (in.in)(ex.ex) (99.67%) or (ex.ex)(in.in) (99.68%: retail's load order, but the mul.s operands stay swapped); aa/bb locals (99.67%), a len2 local (99.68%), a rotator temporary (99.68%). Not kept. 2026-12-16: Ten tests with PSP getTVel/getTPos, makeLength, projectedOnto, axis locals and references, and chained normalization. Reversing the angle arguments reached 99.68% but the PSP passes the inbound vector first at 0xA51D4. Retained that order and the shared vector methods. |
| ai/motion/wipeoutmotion | `resolveItemMotion__14cWipeoutMotion` | 98.85% | equivalent | Same size as retail. The only difference: -fforce-addr keeps the address of the temporary used by the first push (sp+0x3E0) in s0 and reuses it for the applyForce argument of the bounce, so retail's two argument set-ups come out in the other order. `push = ...` as an assignment removes the reuse but adds a temporary; an if block around the rest, other multiply orders, a reference or direct-init for push, a local for the timer rate and an inline board move did not help. 2026-12-12 (w7), no gain: ours keeps sp+0x3E0 (the shared stack temporary for `1.1f * Inorm` and the else branch's applyForce vector) in s0, where retail forms it at each use. Tried: a named force local (95.31%), `Inorm * (1.1f * depth)` (97.01%), `Inorm * 1.1f * depth` (98.85%), `1.1f * (Inorm * depth)` (95.75%), the scalar first in the else applyForce (98.85%), dropping the dead box copy (97.32%). Scoping push alone or with the dot product shrinks the frame by 0x10. Splitting the push multiplications, changing bounce operand order, binding force or normal by reference and naming the force scale failed to improve the match. The shared address is used for the bounce force, before the else branch. |
| main/memcard | `SetState__17cMCOverlayManager22tMCOverlayManagerState` | 93.17% | equivalent | Only the kMCOverlay_CreateFile case: in the Settings branch our allocator swaps the registers of format and mFileName (s1/s2), so it keeps mFileName in one more saved register (frame 0x670, not 0x660) and the three sprintf tails are not cross-jumped into one. Every other case matches, in retail's case order (not enum order). Tried: a single sprintf after the if/else with argument locals (91.80%), a switch on mFileType (92.07%), a local mFileName pointer (91.83%), &mFileName[0], buffers at function scope, all six buffer declaration orders. 2026-12-06, from the RTL dumps: the extra register is the copy PRE makes for `this + 0x134`. The address is computed in each arm and again for CreateFileSlot, so gcse puts `shared = this + 0x134` at the end of each arm; cse2 turns that into a copy of the arm's register and sched1 moves the copy up above the sprintf, where both are live. Retail has no copy (one register, s2, in the arms and the tail), which is what you get when the copy sits right after the arm's computation. Tried: the four tail statements written in each arm (frame 0x660 and retail's registers, but the tails are only merged at the last call: 86.47%), and a local pointer set in each arm (frame 0x660, but this/pointer and format/prefix swap registers) 2026-12-12 (opus-hard-2, tail-merge hints): retail calls getProductCode twice and sprintf once (the Replay and Profile arms merge from getProductCode on, all three at sprintf). strcpy first in the Replay/Profile arms (90.13%), the Settings arm in their statement order (91.04%), both (88.83%). 2026-12-12 (w7, tail-merge levers): retail jumps from the replay arm into the profile arm's getProductCode + sprintf tail and from the settings arm to the shared sprintf call; ours keeps three, because its settings arm holds mFileName and format in swapped registers and every arm copies &mFileName to s4 (a sixth saved register, a 0x10 larger frame). A `fileName` pointer local used by all three sprintf calls and CreateFileSlot makes the registers consistent and the frame retail's (1624 bytes) but scores 91.83%: the arms' sprintf argument setup is still ordered differently (retail a1, a0, a3, a2; ours a1, a2, a0, a3), so GCC still doesn't cross-jump. CreateFileSlot(mFileName) without & (93.17%), and strcpy after getProductCode in the settings arm (91.29%), no better. |
| main/gamerender | `render__5cGame` | 95.23% | equivalent | Same calls and draw-state bits. Earlier by-value version had the retail frame (0x83E0) and was 92 bytes shorter. Inside the view loop retail hoists the pixel-test masks (~0x1800000, ~0xFFF00FFF, ~0x300000) and spills them to the stack at 0x8314/0x8318(sp); ours keeps them in s6-s8. DevvyDont's //100% body (2026-12-12) writes the bound box corners out and uses raw vtable slots (RETAIL_VTABLES) for StreamFocusRender and SetViewportWindow; not ported (large, and its vtable form isn't portable C++). 2026-12-12 (opus-hard-2): the behaviour screen's -20 qword loads are not a missing copy: retail reads the four corner vectors (sp+0xA0-0xD0) through pointers kept in s4-s7, five times each, where ours reads them off the stack, and ours stores the point's w (sp+0xEC) through a pointer in s3 where retail uses sp. Same locals and values; DevvyDont's corner form is the lead. 2026-12-12 (opus-hard-2, manager's lead): those four vectors are the inverse matrix's rows; reading x, y, z and the offset through references to the rows in calcboundboxfromfrustum gives retail's pointers (94.42% -> 95.23%, 4 bytes short). Left: ours writes corner.w through the matrix base (+0x4C) where retail uses sp; the corner declared first gives 92.80%. Current frame 0x83A0. Retail copies the inverse rows to sp+0xA0 through 0xD0, then uses stack offsets for three corners and saved pointers for five. By-value getters or direct copies recover the frame but lose those pointers (94.42%). References to getter results or named copies give 93.74%, a separate inline corner helper 95.05%. Per-stage blend and clamp setters preserve 95.23%. |
| object/flexbridgenode | `setupGrid__15cFlexBridgeNode` | 99.74% | equivalent | Same code and frame; only the stack slots of four spilled values are rotated (retail: &BoundBox 0xF0, &colours 0xF4, numFaces-1 0xF8, &oldBox 0xFC; ours puts &BoundBox last). Tried (12): a BoundBox pointer taken early, oldBox declared first or assigned later, a lastFace local, the local arrays in other orders or declared later, the pad inline or BoundBox.expand, the node from the instance local, numVerts/numFaces/graphicsMan in other orders, the grid pointers declared apart 2026-12-12 (w7, DevvyDont //100% shape): numVerts before numFaces, vert++ before index += 6, `t4Vector*&` references for Verts/FaceNorms, an Instance copy for the movenode node, `if (p) delete[]`, C casts, box corners from components (all 99.74%); `MinPoint = MinPoint - pad` (98.09%). Its local vector structs with `const float&` operator* were not ported (ours stay t3Vector/t2Vector/tARGB). 2026-12-13 (manager, rtl_gcse_hash.py): cause found. The four spilled values are GCSE temporaries numbered in hash order, hash = (13258 + base + offset) mod S with S = (n/2)|1 and n = 409 insns before GCSE (S = 205: &colours 14, numFaces-1 53, &oldBox 78, &BoundBox 193). Retail's order needs &BoundBox first: S = 207 (n = 414 or 415) or S = 201 (n = 402 or 403). So retail's source gives 5-6 more (or 6-7 fewer) insns before GCSE with the same final code. No change in n from: Mesh.getWidth() and cGraphicsMan::getGraphicsMan() (the PSP's accessors), null-checked deletes, pad by assignment, Instance read from the member each time (the PSP form). node from the instance local is n = 408 (99.50%); step hoisted out of the loop n = 410 (93.09%). cAirPredictor::simStep was matched this way (Invalid() and getPatchFlags() added 7). 2026-12-15: Ten tests. Inlining the factors, channel interpolation, tARGB::set, indexed colours and row locals left n at 409. tARGB construction gave n = 411 with extra copies. Faces[index++] reached n = 414 and fixed spill order but added pointer arithmetic (97.79%). |
| fe/festatecharequip | `__17cFEStateCharEquipP9cUIEnginecbT3` | 97.60% | equivalent | 2026-12-11 (h1): 97.57% (was 85.79%) with the texture lookups through cUIEngine::getElement (retail keeps the engine in s0 and adds 0x58 after the hash call), mStoreNum assigned in each switch case (a store local lets GCC merge the equal cases; retail keeps all five bodies), and mCharPos.w set before mBoardPos.w. Left: the zero stores to mNumItems/Unknown960/mLoaded and the run of -1 stores are scheduled in another order. Tried for those: mPreviewTexture = -1 at each position of the run, mNumItems and Unknown960 swapped, a store local initialised to 1 or without default (93.8%). Earlier: mpEngine/getEngine(), an engine local, a hash local, a file-static lookup helper, store-run reorderings, the vector stores in three orders, a path local before the file-manager call 2026-12-11 (w2): same instructions (the 4-byte size gap is retail's alignment nop); only store scheduling (retail puts the mNumItems/Unknown960/mLoaded stores after the gRootBoltFolder load, and the -1 stores in field order from mOldPreviewTexture). Tried: those three stores moved next to MEM_fill (97.51), mPreviewTexture first, mCameraState first, chained mPreviewTexture = mPreviewSlot = -1 (97.57 each). No gain. 2026-12-12 (w2): the -1 run in DevvyDont's order (Unknown95C, mFileSlot, mIconTexture, mPreviewSlot, mPreviewTexture, mOldPreviewTexture, then mCameraState = 1) now schedules as retail (97.60). Left: the mNumItems/Unknown960/mLoaded zero stores, which retail puts after the MEM_fill argument set-up. Tried: the three just before MEM_fill or after mBoardRotation (97.54), before the mode test (94.87), mLoaded before Unknown960 (97.60); mCharPos.w/mBoardPos.w orders (97.52-97.60). |
| bx/math3d | `fATan__Q22EA4Mathf` | 96.84% | equivalent | Only the x < -1 branch differs, in scheduling: retail loads the first coefficient in the bc1f delay slot, the compiled code the last one. Tried: inline Horner forms, coefficient locals per branch and at the top, all 24 declaration orders, six forms of that return 2026-12-13 (Fable D): 1,152 forms of the first branch (coefficient locals declared first, then assigned in every order, t before or after) all give the same code, so the order is not set by declaration or assignment order. Retail has the kASinCoeff1 load first in that block (it fills the bc1f delay slot) and the rest in the usual c3, c2, c1 order; untested lead: that load belongs to something written before the `if`. Standard and builtin square root calls grew the frame. A separate root, coefficient reference, squared input, split reciprocal or inline coefficient 1 with either denominator order failed to move the first load. |
| bx/math3d | `fASin__Q22EA4Mathf` | 96.31% | equivalent | The same delay-slot difference as fATan, in the x < -1/sqrt(2) branch: retail loads the first coefficient (D_004A3EE0) in the bc1f delay slot, ours the last. Tried: t first, an x*x local, no coefficient locals, a 1.0f local 2026-12-13 (Fable D): 1,152 forms of the first branch (coefficient locals declared first, then assigned in every order, t before or after) all give the same code, so the order is not set by declaration or assignment order. Retail has the kASinCoeff1 load first in that block (it fills the bc1f delay slot) and the rest in the usual c3, c2, c1 order; untested lead: that load belongs to something written before the `if`. 2026-12-15: PSP calls asinf. The PS2 sched2 dump puts all four coefficients on the ready list together and schedules c3 first. Ten polynomial helper, separate Horner step, shared return and else-if variants all still put coefficient 4 in the delay slot. Hoisting coefficient 1 before the test loses the later reloads (see hard_partials_lessons.md). **2026-12-16:** the sched2 dump (`rtl_dump.sh ... -dR`) for the first branch gives the order x*x, 1.0, c4, c3, sub, c2, c1, sqrt, which is exactly retail's order with c1 removed, so the scheduler already agrees with retail. The difference is made later, in the delay-slot pass: it scans that block for the first insn it may move into the bc1f slot, skips the multiply (may trap) and the two-instruction 1.0 load, and ours takes c4 where retail took c1, as if c4, c3 and c2 were not allowed to move. Reordering the first branch cannot change that; what the pass believes is live at the branch target (the other two paths) can. 2026-12-16 (delay-slot dump, `-dd`): ours fills the bc1f slot from the fall-through thread; the multiply is skipped (float arithmetic counts as trapping) and the 1.0 load is two insns, so coefficient 4 is the first eligible insn. For retail's result coefficient 1 must have come before coefficient 4 in retail's thread, or in the block before the branch; sched1 here schedules each block alone (no interblock motion in the dump), and the c1 load has the lowest priority in its block. See gcc_internals.md section 7. |
| ai/rider | `doLegIK__6cRiderRQ26cRider8tLegInfoRC5tPosef` | 99.67% | equivalent | Stack slots only: retail reuses the knee quaternion's slot (sp+0x30) for the later temporaries (kneeFoot - thigh, the normalised vectors); ours keeps them 0x10-0x30 higher. 2026-12-11 (h1): the PSP's tPose::xform on the knee pose (`kneeWorld.xform(t4Vector(calfLength, 0, 0, 1))`) brings the frame to retail's 0x1B0 (99.52% -> 99.67%). Tried: a block-scoped bend, setAxisAngle straight on knee.Q (99.14%), a static inline returning the quaternion (99.21%, slots shift the other way), a legDir local, no kneeFoot/calfEnd locals, two unit-vector locals, reusing bend for the turn 2026-12-12 (w7, DevvyDont //100% shape): a named dir = kneeFoot - thigh->P (98.54%), dir straight from the xform (99.63%), no kneeFoot local (99.50%), turn * thigh->Q without the tquat copy (99.17%), the -pi/2 at the setAxisAngle call (99.67%), no kneeWorld local (98.51%), a calfEnd point local (99.52%), a footDir local (95.53%). 2026-12-13 (manager): the PSP call order is t4Vector ctor, setAxisAngle, operator*(tPose, tPose), t4Vector ctor, xform, operator-, two operator!, operator%, operator~, operator/=, fASin, setAxisAngle, tquat::operator*, operator*(tPose, tPose). Swept 24 combinations from it: the bend local or setAxisAngle on knee.Q (through a tquat cast; the plain member call does not compile), kneeWorld and kneeFoot as locals or temporaries (four forms), and `tquat(turn) * thigh->Q` or `turn * thigh->Q`. The current form stays best (99.67%); the others are 97.61-99.50%. |
| ai/rider | `loadRider__6cRider` | 97.85% | equivalent | The rider load state machine (no DevvyDont body; written from retail with the PSP names). Same size within a word, calls and constants. Left: stack slots in the case 6 posing (retail builds the inverted board pose in a temporary at 0xD0 and copies it, putting the operator* temporaries 0x30 higher; it also keeps the &BoundBox and array addresses in two more spill slots), the two identity poses stored in the other order, and register naming in the second loader loop. Tried: the board pose assigned instead of initialised, the inverse rotation kept in a named local, the poses filled in a loop or reverse order, the arrays at case scope or inside the posing block. The inverse rotations here copy the quaternion then negate it (retail stores the original x, y and w first), so they use a local invertRotation, not tquat::invert. 2026-12-12 (w7), no gain on the second loader loop (retail keeps &loader->DataPtr as s1+0x104 per call and a 1 in s7; ours strength-reduces the pointer): isLoadDone by reference, its body written inline (97.33%), the loader indexed in the call, and `loaded` as an expression, an int, or a ternary (97.60%). |
| main/gamestate | `preloadUpdate__18cGFTrackStartState` | 98.96% | equivalent | One scheduling difference: in the else branch of the first-time back-country video, retail loads ScriptEngine after `li 31` (just before `li 30; movn` for `location == 15 ? 30 : 31`), ours before it. The lists-loaded flag matches as a `long` set in nested ifs through an inline `state == 1` helper (DevvyDont's form); the event range needs its bounds in locals at the top of the case. Tried for the ternary: a local, if/else assignment both ways, `(location != 15) + 30`; if/else calls (96.43%). 2026-12-12 (opus-hard-2): `location != 15 ? 31 : 30` (98.76%), `31 - (location == 15)` (98.96%). Six orders of the script engine local and conditional video assignment and four inline video selectors or queue helpers still scheduled the engine load first. |
| fe/festatenetaccount | `challengePlayer__11cFEStateNetPCcP8cUIStateUii` | 95.60% | equivalent | Only the order of four instructions around the cBXString temporary: retail stores D_004A4E8C before the constructor call and sets its this in the delay slot; ours the reverse. Tried the store before and after taking the lobby pointer, inline setters and a const reference temporary 2026-12-12 (w2, DevvyDont //100% body): left is the order of the gNumAIRidersToPreselect store and the cBXString constructor call (retail stores into the jal's delay slot path the other way round). Tried: the lobby pointer and store outside the string's block, as DevvyDont has it (95.61, no change), assigning a temporary cBXString (86.93). |
| fe/festatenetchallenge | `setRankedSettings__22cFEStateChallengePopupb` | 94.50% | equivalent | Same code; at the end retail loads the AI count (D_004A4E8C) before the list box pointer, ours after. Tried: the count in an `unsigned char` or `int` local, a cast, one call after the if/else with a count local (83.80%), an early return (81.90%) and the test inverted. 2026-12-12 (w2, DevvyDont //100% body, its setOptionListBoxes): left is the last call's argument order (retail loads gNumAIRidersToPreselect before this->Unknown6E0 and puts the list-box load in the delay slot; ours the other way round) and the alignment nop. Tried: the ranked case as an early return (DevvyDont's form), the point-icon bit through an int local of the rules word (needs a Flags view of the bitfield word; not built), an int local for the AI count, early return plus that local (94.50 each), the event test inverted (81.90). |
| fe/ovstatemap | `setupMenus__15cUITemplate_MAP` | 99.71% | equivalent | Only the ConfirmMenu_Yes/No tail: retail keeps the widget pointer in s1 (the menu-text pointer's register), ours in a2. Writing it with the function's `text` variable gets s1 there but swaps s0/s1 in the first half (98.6-98.8%). Tried: a loop-local text pointer, declaring the goal-loop counter first. The `empty` flag, assigned twice, gives retail's two xori/beqz tests of the 0x17 empty-slot marker 2026-12-12 (manager): now 99.66% (4 bytes short at the end). The tail with `text` (99.03) swaps text and the goal loop's i + 1 between s0 and s1; with it, tried `int i` declared before text, text declared before race, a `number = i + 1` local (all 99.03), a 1..3 loop (98.10). With `thing`: declared at the top, before text, separate yes/no locals, assignments in the if (all 99.66). 2026-12-12 (w2, from DevvyDont's //100% body): the empty-slot test through an inline helper called twice (99.66, no change); the tail through a function-scope cUIThing* declared at the top, or block-scoped locals (99.66); the tail through `text` (99.03); mMapStyle < kMAPSTYLE_PAUSE_MAP tested directly instead of isSelectPeakEvent() (99.35; 98.73 with the `text` tail). DevvyDont reaches it through a `self = this` copy, which the port rules exclude. Reusing text for the confirmation items as in the other map setup and separating Mountain brings it to 99.71%. The Mountain widget now uses v1 instead of s1. Splitting goal or location pointers, declaring text after Peak3, using references or aliases for the buttons and assigning inside the tests did not improve this. |
| fe/ovstatemap | `onWidgetEvent__15cUITemplate_MAPP8cUIThingUi` | 97.65% | equivalent | Block merging (cross-jumping) only: retail keeps its own copies of the peak popup's "no" tail (setupMenuFocus, setupLayout, setupPopup) and of the goal menu's locked sound, which ours merges with the case-6 and location copies. Retail also tests the free-ride game mode (`!= 4`) with xori/beqz where ours loads 4 into a register, sets up the SPG_Peak%dGoals sprintf arguments in the other order, and has one nop in a struct-copy loop. Tried: `return 0` in the unmerged blocks, `!(mode == 4)` 2026-12-11 (w2): current 97.37%. Retail keeps two duplicate tails (the transport popup's close: setupMenuFocus/setupLayout/setupPopup + return 0 at +0x44C, and playSound(4) + return 0 at +0x4B8) that ours cross-jumps into the later copies. `return 0;` in those arms instead of break (each and both): 97.37, no change. 2026-12-12 (w2): the free-ride test through a bool inline `isFreerideMode()` gives retail's xori/beqz (97.65); the static newRace.cGameMode or kGAMEMODE_FREERIDE in place of 4 do not (97.37). Left: the two unmerged tails and the sprintf argument order. 2026-12-12 (opus-hard-1, tail-merge screen): retail keeps a separate copy of the mTransportPopupActive = false / setupMenuFocus(mMapState) / setupLayout / setupPopup block (three in the source) and returns 0 from it; ours shares one. return 0 instead of break in the case-6 copy un-merges it but scores 95.51% (3672 bytes); in either of the selection-state copies, or all three, no gain. 2026-12-15 (manager): the GameCube copy (main.dol 0x800b2488) is a different revision (map state in static globals, other helpers in places), so it cannot settle the cross-jumping. |
| fe/ovstatemap | `onWidgetEvent__15cUITemplate_MAPP8cUIThingUi` | 97.65% | equivalent | Block merging (cross-jumping) only: retail keeps its own copies of the peak popup's "no" tail (setupMenuFocus, setupLayout, setupPopup) and of the goal menu's locked sound, which ours merges with the case-6 and location copies. Retail also tests the free-ride game mode (`!= 4`) with xori/beqz where ours loads 4 into a register, sets up the SPG_Peak%dGoals sprintf arguments in the other order, and has one nop in a struct-copy loop. Tried: `return 0` in the unmerged blocks, `!(mode == 4)` 2026-12-11 (w2): current 97.37%. Retail keeps two duplicate tails (the transport popup's close: setupMenuFocus/setupLayout/setupPopup + return 0 at +0x44C, and playSound(4) + return 0 at +0x4B8) that ours cross-jumps into the later copies. `return 0;` in those arms instead of break (each and both): 97.37, no change. 2026-12-12 (w2): the free-ride test through a bool inline `isFreerideMode()` gives retail's xori/beqz (97.65); the static newRace.cGameMode or kGAMEMODE_FREERIDE in place of 4 do not (97.37). Left: the two unmerged tails and the sprintf argument order. 2026-12-12 (w7, tail-merge lever): retail's separate copy is the else arm after the freeride/pause-pop branch (mTransportPopupActive = false; setupMenuFocus(mMapState); setupLayout(); setupPopup()), entered by `bnezl` with mMapState loaded in the delay slot, exactly as ours. Swapping that arm's store and setupMenuFocus call gives 98.02% (the call splits off but setupLayout/setupPopup still merge); not applied because setupMenuFocus may read mTransportPopupActive. Hoisting mMapState into a local before the getMiscData test: 97.90%. A state local inside the arm, or `return 0` in it: no change. |
| fe/ovstatemap | `onWidgetEvent__15cUITemplate_MAPP8cUIThingUi` | 97.65% | equivalent | Block merging (cross-jumping) only: retail keeps its own copies of the peak popup's "no" tail (setupMenuFocus, setupLayout, setupPopup) and of the goal menu's locked sound, which ours merges with the case-6 and location copies. Retail also tests the free-ride game mode (`!= 4`) with xori/beqz where ours loads 4 into a register, sets up the SPG_Peak%dGoals sprintf arguments in the other order, and has one nop in a struct-copy loop. Tried: `return 0` in the unmerged blocks, `!(mode == 4)` 2026-12-11 (w2): current 97.37%. Retail keeps two duplicate tails (the transport popup's close: setupMenuFocus/setupLayout/setupPopup + return 0 at +0x44C, and playSound(4) + return 0 at +0x4B8) that ours cross-jumps into the later copies. `return 0;` in those arms instead of break (each and both): 97.37, no change. 2026-12-12 (w2): the free-ride test through a bool inline `isFreerideMode()` gives retail's xori/beqz (97.65); the static newRace.cGameMode or kGAMEMODE_FREERIDE in place of 4 do not (97.37). Left: the two unmerged tails and the sprintf argument order. 2026-12-12 (w7, tail-merge lever): retail's separate copy is the else arm after the freeride/pause-pop branch (mTransportPopupActive = false; setupMenuFocus(mMapState); setupLayout(); setupPopup()), entered by `bnezl` with mMapState loaded in the delay slot, exactly as ours. Swapping that arm's store and setupMenuFocus call gives 98.02% (the call splits off but setupLayout/setupPopup still merge); not applied because setupMenuFocus may read mTransportPopupActive. Hoisting mMapState into a local before the getMiscData test: 97.90%. A state local inside the arm, or `return 0` in it: no change. Checked 2026-12-12 (w7): setupMenuFocus (and setupPeakInfo) read mTransportPopupActive, so the store/call swap that reaches 98.02% changes behaviour; it stays unapplied. |
| render/bxshadow | `CalculateShadowProjection__13cPlayerShadowRC8t3VectorN21PC8t4MatrixPC8t4Vector` | 96.6% | equivalent | Three things left. (0) Retail loads the FLT_MAX / -FLT_MAX bounds (`D_004A431C` / `D_004A4320`, this unit's .sdata) with lui/%lo, not gp-relative, so the original declared them in a way GCC did not treat as small data; defined here as plain floats the loads are gp-relative (97.26% while they were `extern float []` with no size; as 1-element arrays they are 8-aligned and move the rest of the .sdata). A legitimate form that gives lui/%lo would bring that back. (1) mProjPos = pos - t3Vector(0, 0, 0) (PSP: pos - norm * distance, distance a local 0): retail has no sub.s there but keeps both temporaries, ours subtracts; a named zero local drops the subs but costs a 16-byte frame slot (95.39%), mul by a literal 0 keeps the muls. (2) Stack slots of the translation and loop vectors (retail reuses the rotate temporary's slot for the loop's p) and the FLT_MAX loads come earlier. Tried: column 3 cleared before the rotate (88.58%), a named projPos (95.61%), bounds declared at the top or per axis (89-92%), block or helper scopes for the translation (95.95-96.67%) 2026-12-12 (w2): for (1), `mProjPos = pos` alone (95.51), `pos` then `-=` the zero vector (93.84), the PSP's `pos - mProjNorm * distance` (95.73). |
| av/cmn/avsubtitle | `RCMP::AV_SUBTITLE_ARRAY::~AV_SUBTITLE_ARRAY` | 96.90% | equivalent | Same code. The first free call keeps the rcmp_sys address in v0 where retail uses v1. 2026-12-12 (manager): a `tRealMemFuncs*` local and a function-pointer local in AV_SUBTITLE::operator delete[] (no change); clearing mSubTitle outside the if (92.14%). |
| ai/motion/railslidemotion | `step__16cRailslideMotion` | 99.65% | equivalent | Same code. `SurfacePos = t4Vector(info.Ipos)` leaves a copy at sp+0x80 that retail doesn't have; DevvyDont's plain `SurfacePos = info.Ipos` removes it, but then the loads of the SurfacePos and GroundVelocity stores are scheduled differently (99.39%). Also tried: t4Vector(info.Ivel) for GroundVelocity (99.38%), both changed (99.28%). 2026-12-12 (w7). Value or reference locals, explicit assignment, memcpy, a contact getter and references to the two destinations did not improve 99.65%. |

<!--
Template for the details section of an entry:

## <unit>: <mangled symbol>

- **Best:** 97.5% (`scripts/check_func.py <unit> <symbol>`)
- **Differs:** what the `!!` rows show, e.g. s0/s1 swapped in the loop, or two stores in the opposite order.
- **Tried:** the variations you tried and what each one changed.
- **Ideas:** anything not yet tried.
-->

## Inline asm in the shared math headers (unconfirmed)

Decided 2026-11-27: VU0 and EE FPU inline asm is allowed in `include/vector.h` and `include/eamath.h` only
(style_guide.md), because GCC 2.95 can't generate those instructions and retail has them inlined in ordinary
compiled code (about 250 still-undecompiled game functions use VU0 sequences; the PSP names operators such as
t4Matrix::operator=). **That the original source wrote them this way is a reasoned guess, not a confirmed
fact.** Review these when more evidence turns up (another EA game's source or headers, a debug build):
- eamath.h: fAbs (`abs.s`), fSqrt (`sqrt.s`), the float truncation in fFloor/fCeil (`cvt.w.s`+`cvt.s.w`),
  fMin (`min.s`), fMax (`max.s`).
- vector.h: operator-= now has a "memory" clobber (2026-12-12; cSimpleTube::render and tParticleEmitter::setupEmitter match with it, none lost), like operator*(float). Retail's VU0 operators look like they invalidate memory.
- vector.h: a "memory" clobber on the dot product operator*(t4Vector, t4Vector) was tested 2026-12-12: it loses 60 matches and gains none, so the dot product stays without it.
- vector.h: tquat::operator* (the quaternion product, `vopmula`/`vmaddaw` sequence from cHandplantControl::playHandplantAnim).
- vector.h: the existing VU0 t4Vector operators, and #1544's t4Matrix operator=, operator*=(float) (its
  float goes through a temp register to match retail's registers) and setOffset, and #1563's t4Vector
  operator+ and operator*(float) (not volatile, so constant loads can move above it, as in retail).
- vector.h: tquat::xform is no longer volatile and has a "memory" clobber, like operator+: retail schedules float
  work and address loads around it in cSpinControl::applyFlipSpinAngle (47.97% without the change).
- vector.h: operator- is no longer volatile and has a "memory" clobber, like operator+ (opus-2): matched
  cLookAtChaseAlgorithm::updateRotation, cAI::teleportRiderToEnd and teleportRiderToEndInPosition,
  cRailslideMotion::getRailUpNorm and the cSpringRailNode ctor. Without the clobber,
  cWorldSphTree::IsInBoxTransformed, cMoveNode::updateOverlapSystem and tParticleEmitter::setColour stop matching.
- vector.h: t4Matrix::operator*=(const t4Matrix&) (VU0 product in place) and eamath.h t4Matrix::preRotate (PSP
  names), added for cLookAtChaseAlgorithm::calcLookVectorFromPitchAndHeading.
- vector.h: operator+ now has a "memory" clobber too (cAnimModel::applyOffset reloads its matrix pointer after
  the add; all dependent units were rechecked with no lost matches).
- vector.h: the in-place `operator*=(t4Vector&, float)` and `operator+=(t4Vector&, const t4Vector&)` now have a
  "memory" clobber (opus-2, task 7481): cAnimNode::updateMeshVelocity reloads TheAppMan after `pos *=` and the
  MeshVelocity pointer after `rot +=` (99.33% without them). A full dependents run (829 units) lost no matches and
  changed no other function's status.
- vector.h/eamath.h: t4Matrix::makeAnimDerivMat (PSP t4mat::makeAnimDerivMat, plain C++) and an explicit
  t3Vector(const t4Vector&) (PSP t3Vector(const t4vect&)), added for the same function.
- vector.h: `operator/=(t4Vector&, float)` (in-place VU0 vdiv into vf5), added for cGroundMotion::step.
- vector.h: `operator/=(t4Vector&, float)` is no longer volatile (opus-1, 2026-12-02): retail hoists constant loads above the `v /= ~v` normalise, which volatile asm (a scheduling barrier) prevents. It matched cMatrixChaseAlgorithm::update, cRelativeChaseAlgorithm::update and cManualChaseAlgorithm::update (95.98% before).
- vector.h: `operator/(const t4Vector&, float)` is no longer volatile; it keeps its "memory" clobber (opus-1, task 5968, 2026-12-07, as for operator/= on 12-02). Retail schedules constant loads, scalar stores and call-argument setup above the VU0 divides, and the volatile barrier stopped that. tParticleEmitter::setMotion and setVelocity(v, r0, r1, r2) now match, init goes from 71.19% to 99.54% and setupEmitter from 92.76% to 97.58%. A full dependents run (1250 units) lost no matches.
- vector.h: t4Matrix::translate passes its offset row as an input operand, so the asm has no output (partials worker, task 5899, 2026-12-07). cse only folds the operand addresses of an asm that is the source of a SET; with no output the `v` operand keeps the register it was given. cLookAtChaseAlgorithm::calcPose then matches (with a reference to Position taken before setIdentity, whose volatile asm stops combine merging the address back); cScriptManualAlgorithm::getPose, which passes a stack temporary, still matches. A full dependents run (1238 units) lost no matches.
- vector.h: t4Matrix::translate reads and writes the matrix rows through one "r"(this) base register (offsets 0x0 to 0x30), as retail does; v stays an "m" input and there is still no output (opus-hard-1, task 3710, 2026-12-10). cSimpleCamera::updateCamMat, cCTBoundObjEllipse::limitPoint and cIrradiance::AddSunTerm then match; calcPose and getPose still match; cCamera::updateCamMat 93.67 to 95.2%, cCTVolumeBox::containsPoint 97.78 to 99.5%. Dependents run (826 units): no losses, no function lower.
- vector.h: `t4Matrix::transpose()` (PSP t4mat::transpose; EE MMI lq/pextlw/pextuw/pcpyld/pcpyud/sq in place,
  rows and temporaries as "=&r" 128-bit operands so GCC picks each call site's registers, volatile with a "memory"
  clobber), added with the plain t4Matrix::setXAxis/setYAxis/setZAxis for cFlexRailNode::updateMat
  (cFloatRailNode and cSpringRailNode updateMats).
- vu0micro.h: vu0Micro570 (micro subroutine 0x570; opus-1, task 907), added for cPS2GraphicsMan::ClipBoundBox
  (vtable slot 93, PSP name). One asm volatile block: lqc2 min/max into vf15/vf16 and the matrix rows into
  vf10-vf13 (float-lvalue "m" operands, so the rows load straight off the matrix pointer), ctc2.ni of
  D_570 >> 3 (computed in C++, unsigned: retail uses srl) into vi27, vnop, vnop, vcallmsr, then cfc2.i vi1 and
  cfc2.ni vi2 into locals that are then copied to the reference outputs (writing the references directly
  spills them to the stack).
- vu0micro.h: vu0MicroEF0 (micro subroutine 0xEF0 through the immediate vcallms; opus-1, task 9291), added for
  FrustumIntersector::AddAllTypedInside (then AddAllInstancesInside and AddAllPatchesInside). lqc2 of the sphere
  through an "r" address into vf22, ctc2.ni of visMask into vi14, vcallms 0xEF0, then cfc2.i vi1 in a second asm
  statement: in one block the result comes out in v0 (untied), with an extra move (tied), or breaks the other
  callers ("=&r"); retail reads it into v1. The two-statement form is the approved exception (bulletin 278a,
  docs/style_guide.md).
- vu0micro.h: vu0Micro828 (micro subroutine 0x828; opus-1, task 10282), added for cObjectInterface::isSphereOccluded
  through the inline cOcclusionMan::isSphereOccluded pair (PSP names). One asm volatile block: lqc2 the five
  planes at tVisCurtainRecord+0x50 into vf1-vf5 and the sphere into vf6, ctc2.ni of D_828 >> 3 (signed: retail
  uses sra; D_828 declared in vu0micro.h) into vi27, vnop, vnop, vcallmsr, cfc2.i vi1. It has a "memory"
  clobber: retail reloads m_iNumActive after each call in the curtain loop, which GCC otherwise keeps in a
  register.
- vector.h: `t4Matrix::translate(const t4Vector&)` (PSP t4mat::translate; "m" operands on the four rows and v,
  volatile: without it GCC moves the 1.0 load above the call before it) and eamath.h t4Matrix::rotate (PSP name),
  added for cScriptManualAlgorithm::getPose.
  The two retail callers disagree on the vector operand: getPose matches with "m"(v) (retail loads 0x40(sp)
  directly), but the other, calcPose in camera/race/racealgorithms (99.59% with "m"), would match with "r"(&v) and
  `lqc2 $vf8, 0(%5)`, which drops getPose to 98.91% (tested by opus-1). The "m" form is kept.
- vector.h: the t4Vector dot product `operator*(const t4Vector&, const t4Vector&)`, added for
  cInstanceNode::getBoundBoxInfo.
- vector.h: `operator*(const t4Matrix&, const t4Vector&)` (VU0 vmulax/vmadday/vmaddaz/vmaddw into vf12), added for
  SphereTree::TransformRel. It now has a "memory" clobber (it reads the matrix through
  a register operand, so GCC could not see that read): cFlexBridgeNode::applyForce reloads info.Face after each
  product, 53% -> 81% with it; rebuild_dependents over all 638 dependent units lost no match.
- vector.h: `t4Vector::normalizeInPlace()` (PSP name; `operator~`, then vdiv/vmulq in place), added for
  cLookAtChaseAlgorithm::setupHalfPipeCam.
- vector.h: the cross product `operator%` (VU0 vopmula/vopmsub, w cleared with vsub.w; PSP t4vect::operator%),
  added for cRailslideMotion::setCrookedAngle (also used by cFlexBridgeNode::updateIntersectInfo). Its "memory" clobber is needed for retail's registers there.
  added for cRailslideMotion::setCrookedAngle. Its "memory" clobber is needed for retail's registers there.
- eamath.h: `INLINE_intlog2` (PSP name; on the PS2 `plzcw`, `xori 0x1f`, `addiu -1` in one volatile asm with a
  64-bit input, which gives retail's sign-extension copy and keeps the -1 apart from the caller's `- 6`), added for the
  render/bxps2tex texture memory size classes. An `unsigned int` overload zero-extends its argument instead
  (cPS2TexMan::AddTexture's TW/TH from width - 1 and height - 1).
- vector.h: `tquat::xform` (PSP name; rotates a vector by a quaternion, VU0 vopmula/vmaddaw), added for
  cLookAtChaseAlgorithm::updateRotation.
- vector.h: `operator!(const t4Vector&)` (PSP t4vect::operator!; VU0 vrsqrt/vmulq normalise), added for
  cRailslideMotion::getRailUpNorm.
- vector.h: `tquat::normalize()` (PSP name; the same VU0 vrsqrt/vmulq code as operator!, stored back in place),
  added for cMeshAnimNode::update.
- vector.h: `tPose::matrix(t4Matrix&) const` (PSP name; quaternion-and-position to matrix, VU0 vopmula/vmsub
  sequence into vf10-vf12; tPose moved from animation/animmodel.h into vector.h for it), added for
  cRider::updateOrientationImplicit; the same sequence is inlined in 11 other retail functions (cCamera::updateCamMat,
  cRollerModifier, cMeshAnimNode::render, cAnimModel::compile...).
- vector.h: `operator+=(t4Vector&, const t4Vector&)` and tPose::matrix wrap their asm in `.set push/.set noreorder`
  (as t4Matrix::operator= does): retail never has a VU0 sqc2 in a branch delay slot (only 2 in the whole binary,
  both in hand-written library asm), but our assembler moves the block's last sqc2 into a following jal/jr slot
  (cRider::putAtDropOffBC). The other helpers that end in sqc2 likely need the same.
- eamath.h: fVURandom (VU0 R register: `vrinit`, `vrnext`), for tParticleEmitter::nextRand.
- eamath.h: `cSinCosTable::sincos` (PSP name; out of line in the PSP build) is plain C++ over the cSinCosTable::gSinCosTable table.
- vector.h: `t4Matrix::operator*(const t4Matrix&)` now lists its asm inputs as (result, other, this), same
  instruction text: retail's reloads load `other` before `this` (intersect::instanceIntersect, whose root-matrix
  branch only matched with this order). The unary `operator-(const t4Vector&)` (PSP t4vect::operator-) is the VU0
  scale by -1 that retail inlines, added with t4Matrix::transposeInverse for the same function.
- vector.h: `operator*(const t4Matrix&, const t4Vector&)` takes its vector as `"o"(v)` (an offsettable memory
  operand), not `"m"(v)`. With "m", GCC folds a global vector's address into the load (`lqc2 vf8, %lo(XAxis)(reg)`)
  and hoists the lui. "o" only accepts an address that stays valid with an offset added, which a lo_sum isn't, so GCC
  first puts the whole address in a register at the point of use: retail's lui/addiu + `lqc2 vf8, 0(reg)`. Matched
  cRider::initForMission and cFloatingNode::applyForce and updateIntersectInfo (w6). That "o" is needed is observed;
  the explanation is our reading of GCC's constraint handling.
- The constraint details (register temps, volatile or not, hard-coded $vf registers) are reconstructions
  tuned to match; the instruction sequences themselves are retail's.

## fMax register order (cAngleMenuItem::input)

The g++ maximum operator (`a >? b`, which compiles to `max.s`) fixed this for cFloatMenuItem::input and
cRGBTitleMenuItem::preRender: `EA::Math::fMax`'s inline asm numbers the operands the other way round.
cAngleMenuItem::input uses `>?` too but still numbers the FPU registers of its step/clamp block differently.

## ui/uithing: applyPivot__8cUIThingP8t3VectorRC8t3Vector (98%)

Only register numbering differs: retail keeps the pivot bits in a0 (this is dead after the load), ours in v1.
Tried the bits as int/unsigned char/char locals and reading mAttr.mPivot each time (worse); the
(pivot & 1) == 0 form is the closest.
## fe/fepopup: centerOffset__12cScreenPopup (81%)

Returns (640 - mvCurSize.x) / 2 - mvPosTitle.x unless mbCenterText, else 0. Retail branches over the
computation to a shared `return 0`; the closest so far keeps the result in a local initialised to 0. A plain
if/return was 52%.

## Function boundaries added from DevvyDont's split (review later)

Not unmatched functions: splat had merged these into the function before them (or left them as local labels),
so the progress total was 13 short of DevvyDont's count. They were added to `config/symbol_addrs.txt` on
2026-11-27 so each is its own function. Each starts after code that can't fall through (a return, an endless
loop, or a call that never returns) and most open with a stack frame. Review them once more of the
surrounding code is decompiled and matched, and drop any that turn out not to be real functions.

| Address | Name | Where | Why it looks like a function |
|---|---|---|---|
| 0x00319910 | `powerOffCallback__Fi` | asm/21A610.s | after an endless loop (`b` back + `nop`), opens a stack frame |
| 0x0031AB30 | `halt__16cPS2ExecutionMan` | bx/ps2main (new INCLUDE_ASM) | after an endless loop; a rodata table (D_0048DB68) points at it |
| 0x003C52C8 | `func_003C52C8` | asm/2C3440.s | after `jr $ra`; same `andi $t0, $a0, 0xF` start as MEM_copy |
| 0x003E665C | `func_003E665C` | asm/2E6290.s | after `jr $ra`; MEM_copy-style start (DevvyDont: MEM_copy_2) |
| 0x004103B0 | `__terminate` | asm/2FE910.s | libgcc; after a call to abort |
| 0x004106E8 | `__sjpopnthrow` | asm/311410.s | libgcc; after `jr $v0` |
| 0x00410800 | `__eh_rtime_match` | asm/311410.s | libgcc; after a call that doesn't return |
| 0x00412818 | `__default_unexpected__Fv` | asm/311C18.s | libgcc; after a tail `jalr` |
| 0x00412828 | `set_terminate__FPFv_v` | asm/311C18.s | libgcc; after a call that doesn't return |
| 0x00412860 | `__cp_exception_info` | asm/311C18.s | libgcc; after a tail `jalr` |
| 0x00412CD8 | `__throw_bad_cast` | asm/311C18.s | libgcc; after alignment padding |
| 0x00412D58 | `__throw_bad_typeid` | asm/311C18.s | libgcc; after an endless loop |
| 0x00412DD8 | `uncaught_exception` | asm/311C18.s | libgcc; after an endless loop |

Left out: **0x003CCA38** (DevvyDont's `func_003CCA38`). The instructions before it are ordinary loads, not a
return or jump, so it may be a second entry point into the previous function rather than a function of its own.

## Hand-typed float literals to review later

Float constants in retail usually come from folded expressions in the original source (see the float rule in
docs/style_guide.md). A 2026-11-27 sweep of main converted the literals that have an obvious natural form
(`EA::Math::kPi`, `180.0f / EA::Math::kPi`, `1.0f / 60.0f`, `1.0f / 2560.0f`, `1.0f / 8000.0f`). These are left as
exact literals: they compile to the right bits, but the expression behind them hasn't been identified. check_func
doesn't compare .lit4 constants, so any rewrite must be checked against the retail word shown.

| Location | Literal | Retail word | Notes |
|---|---|---|---|
| ai/rider.cpp:235 | `0.29988325f` | 0x3E998A4C | no small-integer ratio or pi multiple found |
| ai/rider.cpp:244 | `0.00083333341f` | 0x3A5A740F | one bit above `1.0f / 1200.0f` (0x3A5A740E), so not that |
| visualfx/renderstateman.cpp:41 | `0.600117564f` | 0x3F19A14E | an exponent; no simple form found |
| util/menu.cpp:1413 | `4.3431621e-5f` | 0x38362A59 | added to log(value) / log(10); close to but not 1e-4 / ln(10) |
| util/menu.cpp:1369, 1481 | `0.00005f` | 0x3851B717 | looks like a typed tunable (step size) |
| main/memcard.cpp:154, 168 | `0.01667f` | 0x3C888F86 | typed tunable; NOT `1.0f / 60.0f` (0x3C888889) |
| ai/computer.cpp:77 | `27.77778f` | 0x41DE38E5 | km/h to cm/s, one ulp above `100.0f / 3.6f` (0x41DE38E4, which object/parentmodifier.cpp matches); 250/9, 1000/36, 1/0.036f and 100*(1/3.6f) all give E4, so no shared kph2cps yet |
| ai/rider.cpp (getMass) | `1.5003352f` | 0x3FC00AFC | collision toughness scale in cRider::getMass; not a round value or a simple ratio found yet |
| render/bxps2tex | `AddTexture__10cPS2TexManPCcT1UiUiUi14eGMTexelFormat13eGMClutFormatT114eGMTexLockTypebi` | 99.81% | equivalent | Same logic, size and instruction order (1824 bytes). 2026-12-10, from the DevvyDont body: the header stores in its order (mBlock[1] last), the 256-byte minimum as an if on the level size, and TEX0 written as one expression (CLD bit from `depth <= 8`) through a pointer taken before the log2s. Remaining: retail packs its spill slots at 0x4-0x1F of a 0xE0 frame where ours uses 0x8 and 0x40-0x4B of a 0xF0 frame, and this/lastLevel/clutFormat sit in s6/s5/s4 where ours uses s5/s4/s6. Tried: a clut entry-size helper with one combined clut test (97.48%), the CLD bit as `depth < 9`, flags locals in the lock branches. 2026-12-12 (w2): 99.52% -> 99.81% with the bit depth, clut entry size and CPSM read through small inline helpers that return from a switch (DevvyDont's psmBpp/clutEntryBytes/clutPsm), and the clut test as `clut && (entrySize = ...) != 0`. Left: stack layout only (frame 0xF0 vs 0xE0): retail puts three loop-invariant ints (the TEX0 pieces hoisted out of the mip loop) at sp+4/8/C next to id, ours after the 64-bit ones at sp+0x40-0x48. Tried on top: DevvyDont's argument-to-local copies (99.80), an int mip count (local 99.81, typed int 98.71), TEX0/TEX1 with unsigned long casts on every field, the locked/window blocks in its store order through a flags pointer, `(unsigned)(format - 11) <= 1` for the clut entries (99.81 each), and earlier the PSMT8H write as an explicit 64-bit mask (94.89). 2026-12-13 (manager): ten pseudos are spilled: three user variables (r124, r125, r128) and seven temporaries set in both arms of the lastLevel test (r470-r476). Tried on lcm/l/k/mmin: l and k as long (94.66%), all four long (94.66%), the two ints declared first (99.36%), l and k first (99.34%), reverse order (98.34%), only k long (99.81%, same code), unsigned long l (94.66%). 2026-12-16: Ten compiled variants including GetBlock, log2 and CLUT helper placement, id initialization and LOD field expressions. GetBlock preserved 99.81%. GCSE n=441, S=221 gives PRE 110,92,79,83,87,78,107. Constant L instead of assigning lastLevel when zero gives S=219 and moves the three width/height terms first, but changes code size to 1804 and spills the two wide terms too late. |
| world/ps2chunkresolve | `resolveInstanceChain__16cPS2ChunkResolveP15tInstanceRecordP12tModelRecordP10tDmaTagVif` | 99.15% | equivalent | In the branch for a chain that ends after one pair, the block address is built in the other register (retail a0, ours v1), which also swaps the registers of the packed tag stores. Tried: int, unsigned and pointer locals, either operand order, a two-step add, reusing the address pointer 2026-12-12 (w7): int block, chain[2] stored before chain[1], count | 0x30000000 (99.15%); chain->Word[1] + m_iPacketData (99.08%); the add in place on chain->Word[1] (98.51%); count read first or block taken from last (97.03%); block = m_iPacketData then += Word[1], or the reverse (93.3%); an unsigned long block (94.28%); the two halves of the tag or-ed the other way (95.40%). 2026-12-12 (w7, DevvyDont //100% shape): the 0x60000000 store first with `(0x30000000 | count) | (block << 32)` (95.40%, 16 bytes shorter, also with long casts or an int block); 0x60000000 first with our operand order, an int block, a long shift (99.15%); the last qword as `block + (count - 1)` (96.87%). A named signed or unsigned REF tag, building the tag in two steps, reusing tag, splitting out base or offset, unsigned operands and a byte pointer base left the best at 99.15%. |

## cBoostModifier::applyBoost (object/boostmodifier, 97.31%)
`applyBoost__14cBoostModifierP6cBeing`, same behaviour: only the stack slots of the three vector temporaries
differ. Tried: named locals and const references for each step, `t4Vector(...)` temporaries (which match
applyDrag), one expression, and declaring the result first.

## object/flexbridgenode: initSpringNodes__15cFlexBridgeNode (83.17%)

Same behaviour; retail reloads `this->Verts` (0x7C) after every VU0 operator (after the vmulx in the loop,
and between the two vsubs in the tail), while this build keeps it in a register. Adding a `"memory"` clobber
to vector.h operator- and operator*(float) as a local experiment brings the reloads back (82.9%; what is left
is one register shifted, `this` in a2 instead of a1), so retail's VU0 operators look like they invalidate
memory (a memory clobber, or volatile asm with no outputs). Not changed in vector.h because every user of
those operators would need re-checking. Update 2026-11-28: vector.h's operator*(float) now has the
"memory" clobber (it fixed throwRider and lost nothing), which brings this function to 83.17%; the same clobber on
operator- lowers it to 82.55%, so that one stays without. Also tried: a named half-vector temp, `Mesh.Nodes[i]` indexing, a
reference to Verts[i], the state reached through a cFlexBridgeNodeState pointer, other declaration orders.

## cWScriptMan::runScript (wscript/wscriptman, 0x00309C88) - 91.58%

Same instructions as retail except the section byte lands in v1 (retail v0) and `sw zero, 0x10(sp)` (the
result's Int) is scheduled after the `sll` (retail before it). Tried: table as pointer, const pointer or
reference, a getGlobalTable inline, the section through a local/getter/cast, the cLunoVar ctor store order
and initialiser list, an empty inline cLunoVM ctor, and declaring the table before the result.

## intersect/tree: isSphereCollision__C10SphereTreeRC8t4VectorfT1iiR8t4VectorT6

- **Best:** 87.30% (`scripts/check_func.py intersect/tree isSphereCollision__C10SphereTreeRC8t4VectorfT1iiR8t4VectorT6`).
- **Differs:** scheduling only. Retail runs the `center - nodeCenter` vsub before the radius multiply, squares the
  sum after the dot product, and reloads `treeInfo` after the distance test; the leaf sets the return value
  before its stores.
- **Tried:** shared `distance` local for the child offset and the overlap (+1.3%), positive and negative test,
  delta before or after the sum. A local test with a "memory" clobber on the dot product (vector.h) fixed the
  `treeInfo` reload (88.73%), so the rest likely depends on how vector.h's operator- and dot are declared.
  Re-check after the vector.h hold (#3221-#3223, sqc2 pass).

## intersect/tree: checkTriCollision__10SphereTreeRC8t4VectorN41iiR8t4VectorT8

- **Best:** 89.90% (`scripts/check_func.py intersect/tree checkTriCollision__10SphereTreeRC8t4VectorN41iiR8t4VectorT8`).
- **Differs:** same size and frame. Retail sets up the isSphereInsideTri arguments before the `nodeCenter - normal * d`
  vsub (ours after it), and point1/point2/nodeCenter/level get a different permutation of s4, s5, s7 and s8.
- **Tried:** named edge locals (fixed the frame size), edge vectors as temporaries. Like isSphereCollision, this
  looks like it depends on vector.h's operator- (volatile, no clobber); re-check after the vector.h hold.

## intersect/tree: TransformRel__10SphereTreeRC8t4Matrixf

- **Best:** 99.32% (`scripts/check_func.py intersect/tree TransformRel__10SphereTreeRC8t4Matrixf`).
- **Differs:** only f0/f1 swapped after the loop: retail loads the 1.0f of the scale vector into f1 and center.x
  into f0.
- **Tried (about 20):** t4Vector constructor and a component-wise `t4Vector::scale` member (stack grows or the
  vector is read back from memory), nested blocks and local order (these fixed the stack slots), store order of
  the factor's components, `scale *= s` before and after.

## cBlockMan::init (bx/blockman, 0x00316A48), 96.47%
`init__9cBlockManiPC14tBlockPoolDesci`: only the free-list loop differs. Retail keeps the block
size in $t0 and copies it to $a1 as the loop's stride; ours uses $a1 directly, so it is one instruction shorter
and the following registers shift. Tried: index, pointer-stepping and inline-helper loop forms, a separate
stride local, a cached loop bound, and the order of the statements before the loop. 2026-12-11 (h2): the last block written `blockSize * (NumBlocks - 1)` (retail's mult operand order) gives 96.47%; an unsigned blockSize, a stride local, a hoisted bound, a walking block pointer (82.9%) and `j * blockSize + blockSize` (91.2%) don't remove the stride copy. 2026-12-13 (Fable D): RTL dumps place retail's `daddu a1, a4` right after the hoisted loop bound, where loop.c puts insns it moves out of the body, so the body held an invariant insn that ends as a copy of blockSize; the strength-reduced pointers then step by that register while their start values use blockSize. Tried `Groups[pool].Size` as the stride inside the loop (86.3%: the `char**` store may alias it, so the load stays in the loop). A plain copy local before or inside the loop is removed by cse/gcse copy propagation; not found: what keeps a second register for the block size alive up to the loop pass. 2026-12-16 (manager): reading the stride back as `int size = Groups[pool].Size;` before the loop gives retail's registers for everything before the loop (a4/a5/a6), which confirms the source had a second value for the block size there; but it stays a load (412 bytes, 93.86%). A `tBlockGroup&` for the header stores and the reread: 85.46%; a `block` local inside the loop: 91.17%.
Using the PSP tMemBlock::Next field for the link and terminator preserves 96.47%. Reading Size
from the group on either side of the link inhibits strength reduction. Unsigned and long indices
or stride casts also failed to recover the extra copy. Kept the typed links.
## cMultiSplineModifier::render (object/splinemodifier, 0x0035B418) - 97.08%

- **Differs:** the same pattern as cLookAtChaseAlgorithm::snapCurrent: across the inner GetNetMatrix call retail
  keeps the graphics manager's vtable pointer in s1 and reloads ClipBoundBox's slot from it (`lw v0,0x2ec(s1)`);
  the compiled code keeps the entry's address (an extra `addiu` and register renames). Everything else matches.
- **Tried:** box as a reference, pointer or tMultiNode local; the arguments written inline; the manager as a
  local, const local, reference or the global at each use; a temporary matrix. A matrix local before the call
  is much worse (82% or less).

## cPathSys::getNearAIPaths (path/pathsys, 0x0026AFB8) - 95.90%

- **Differs:** only the setup of numWanted. Retail loads NumAIPaths into v0, compares it with maxPaths, copies it
  to s6 and replaces it with `movz s6, a3`; the compiled code loads straight into s6 (so one callee save moves and
  the code is one instruction different). The loops match.
- **Tried:** `<?` both ways, ternaries in every operand order and comparison, if/else, if after assignment, a
  local or const reference for NumAIPaths, and moving the declaration among the other locals.
## cDeadFadeNode::render (object/instancenode, 0x00350CB8) - 92.48%

`render__13cDeadFadeNode`. Same behaviour. The same pattern as cMultiSplineModifier::render: retail loads the
graphics manager's vtable pointer (s1) and ClipBoundBox's adjusted this (s0) before it stores the box and calls
GetNetMatrix, then loads ClipBoundBox's slot from s1; ours does the vtable lookup after GetNetMatrix. The box as
one `t4Vector box[2]` (DevvyDont's form) took it from 85.59% to 92.48% (frame and stack slots now match); the
components must be assigned member by member.

Tried: constructed box locals, the vectors inline in the call, a tBoundBox local, the manager as a reference,
const pointer, early local or the global at each use, and a local for the clip result.
const pointer, early local or the global at each use, a local for the clip result, the offset as a named local.
## cConveyorNode::render (object/conveyornode, render__13cConveyorNode) - 89.0%

Same behaviour. The cDeadFadeNode::render pattern again: retail loads the graphics manager's vtable pointer (s1) and
ClipBoundBox's adjusted this (s0) before it stores the box and calls GetNetMatrix; ours does the vtable lookup after
GetNetMatrix, which also renumbers the saved registers. The box as one `t4Vector box[2]` (as cDeadFadeNode); two
separate locals gave 85.81%.

## cFXLoader::cFXLoader (visualfx/fxloader, __9cFXLoaderb)

99.72%. In the 81-effect loop, retail keeps effect * 4 in s2 and effect + 1 in s3; ours has them the other way
round. Same instructions otherwise. Tried: ternary or if/else for the texture ID, a reference to the table entry,
other loop counter types and increment forms, a map pointer local, a second graphics manager local, and the
global in place of the local.
## cSSXScriptEngine::GetAnchorOrientation (scripter/ssxscriptengine) - 99.85%

`GetAnchorOrientation__16cSSXScriptEngineiP17cScriptPlayerMainR8t4VectorRfN24`. 2026-12-10 (was 97.27%): anchor 25
lowers z through a file-local `vecZ(pos) -= 1000.0f` reference accessor, as the PSP calls t4vect::z() (DevvyDont
writes `((float*)pos)[2] -= 1000.0f`, which gives the same code). The store then stays ahead of the nash loads and
the case keeps its own copy of the ground-height setup. The instructions now match at 968 bytes. Left: four
relocation rows that the checker does not pair: the switch's jump table (retail jtbl_00481D00, ours [.rodata]+0x130)
and the lazily built static offsets table (retail D_004D3770, ours the function-local static offsets.5838).
Earlier notes: retail kept the `pos.z -= 1000.0f` store ahead of the SSXApp->Game->BXNash loads; tried the
subtraction inside or outside the ground block, `pos.z = pos.z - 1000.0f`, `+= -1000.0f`, the members instead of
the accessors, a cGame or cSSXApp local, a nash local (96.85%), function-scope hit/normal vectors, an inverted ground
test, and t4Vector's components in an anonymous union.

## object/parentmodifier: `intersect__15cMagnetModifierR19cWorldIntersectTypeP14tIntersectInfoii` (97.43%)

Equivalent. Retail leaves a0 free in the loop and assigns a1 to the counter. Ours starts at a0,
shifting the registers for the hit types, -1 and the zero vector. The PSP passes explicit t3Vector
temporaries and the maximum hit count to IsBoxInt. Kept this form and a reference to each hit.
Earlier tests varied loop bounds, counter direction, pointer walks and early returns. Ten further
tests covered a zero vector reference, separate count, bound and element references, a long counter,
an extra count guard and implicit conversions (the t3Vector constructor is explicit). No gain.
2026-12-16 (manager): reviewed, no new attempt. Retail's loop uses a1 (counter), a3 (-1), a4 (Zero), a6 (1), a7 (2) and leaves a0 free, so some higher-priority pseudo took a0 in retail and left no instruction behind; ours starts at a0. Scheduling flags don't help.

## util/huffread: `HUFF_decompress__FPUcT0` (99.49%)

EA's Huffman decoder, written from the later version in the C&C Generals source (Compression/EAC/huffdecode.cpp)
with this version's differences: no 32-bit size field, no `if (n)` guard in SQgetbits (the zero-bit fetch is a
plain refill), no 0xb2fb/0xb4fb undelta types. Same reads, writes and branches; the rest is two spilled locals in
swapped stack slots (0x4cc/0x4d0), s5/t9 swapped, and retail reloading the constant 1 for `leap[nextchar] = 1`.
Tried: dropping the bitnum, cluelen and bitsunshifted initialisers (no gain).
2026-12-10 (agent-1): DevvyDont's body is ours (the same EA source) except a FAKEMATCH `leap[nextchar] = !leapdelta` for the literal 1; nothing legitimate to port.
Changing the marker type, incrementing or comparing the marker, swapping the two byte stores,
scoping the loop index and moving or omitting leapdelta initialisation did not improve 99.49%.
The swapped spills are the addresses of deltatbl and cmptbl at sp+0x40 and sp+0x80.

## main/ssxapp: `init__7cSSXAppiPPc` (MATCH, only with `volatile`)

Matches, but only with the new cPadCache pointer declared `cPadCache* volatile`: retail keeps it in a stack slot
across the `init()` call. The original source probably did something natural that spills it (took its address,
passed it by reference); a later pass should look for that form.

## fe/festatenetcreate: functions left in asm
- Partials: `isFormComplete` (93.85%) and `validateFields` (chains of conditions; see their section below).
- Partial: `isFormComplete` (a chain of conditions; see its section below). `validateFields` matches.
- `handleEvent__21cFEStateNetAccountMemiPv` and `getStepForOption` are methods of the popup with vtable 0x004687D0 (fe/festatenetconfig.h).

## main/gamerender: `loadClipMatrices` and `loadOcclusionSlot` (hand-written VU0 asm, left as asm)

- Tasks 9955 (`loadClipMatrices__FRC8t4MatrixT0`) and 11397 (`loadOcclusionSlot__FiRC8t4VectorRC8t4Matrix`): each copies quadwords to VU0 data memory, and a C++ body would be one `asm volatile` block and nothing else, so the originals were hand-written asm (bulletin 398). They stay as INCLUDE_ASM and the tasks are stuck.
## render/beziercache: `BuildPositions` and `BuildNormals` (hand-written VU0 asm, left as asm)

- Tasks 967 (`BuildPositions`, 70 instructions) and 970 (`BuildNormals`, 162 instructions): hand-written VU0 asm loops that keep their vector registers (vf1-vf23 are used) live across the loop, so they stay as INCLUDE_ASM (manager decision, 2026-12-03). No C++ attempted; the tasks were handed back as stuck so the queue stops offering them.

## render/bxps2intc: `saveRegisters` and `restoreRegisters` (hand-written asm, left as asm)

- Tasks 9514 (`saveRegisters`) and 12062 (`restoreRegisters`), 68 instructions each: the save and restore of all 32 FPU
  registers (64 bits each: `por v0`, then `mfc1`/`sd` or `ld`/`mtc1` per register) that the VIF1 and VU1 interrupt
  handlers (`vif1IntcHandler`, `vu1IntcHandler`) call around their work. Hand-written asm in the original, so they stay
  INCLUDE_ASM (manager ruling on #4448, bulletin 398); a single `asm volatile` body matched both but was rejected as
  policy. The tasks are stuck; at the final cleanup these become .s files.

## render/ps2graphicsman: `IsFrameReady__15cPS2GraphicsMan` (MATCH, only with `volatile`)

Retail reads the entry at 0x5A90 again for each test. It matches through a `volatile int*` (the interrupt
handlers OnGSInterrupt/OnDMAInterrupt drive the same state words); the real declaration isn't known.

## render/ps2graphicsman: `EnumerateDisplayModes__15cPS2GraphicsMan` (83.87%)

Same calls, arguments and stores. Retail reads each mode's 0x90 word through its own induction variable (i * 0xA4
plus the table address + 0x90, kept in fp), while ours reads it through the same pointer as the other fields. That
frees a register, so ours keeps the format string address in a saved register instead of rebuilding it before
each sprintf, and the saved-register allocation differs. Tried: a tDisplayMode reference or pointer per mode, mixing
the reference with `D_0044B440[i].Unknown90`, a sized and an unsized extern table, the bpp choice as if/else, a
ternary and a switch, computing the size before the bpp, and `/ 1024.0f` versus `* (1.0f / 1024.0f)`.
2026-12-12 (w2): the 0x90 word through the DisplayModes member just set (76.92%), every field through it (60.66%).
- 2026-12-12 (w7): no gain. Retail sets bpp 32 first and reads the 0x90 word as `i * 0xA4 + &gDisplayModes[0].Unknown90`. bpp as a switch (63.87%), defaulted to 32 (74.72%) or as a ternary (78.14%); the 0x90 word or every field through the DisplayModes member (76.92%, 71.92%).
- 2026-12-16 (manager): retail's shape fits loop.c reducing a long-lived `i * 0xA4` register giv (s4) while the late address `s4 + base` (lifetime 1) is "not worth while"; the base is a register (s8 = table + 0x90), so this giv could not be combined with the other fields' pointer. Tried: an `int* format = &gDisplayModes[0].Unknown90` local indexed by `i * 41` (82.86%, 300 bytes: 0x90 and 0x94 each get their own pointer), the same with a `char*` base plus an `offset` local computed at the loop top (82.86%), a const pointer (83.87%), a char-offset cast and an offset local without the separate base (83.87%).


## movz/movn of a constant 1 (lead; the cFEStateCreateStep1 pair is still open)

A `long` (64-bit) result gives retail's `addiu v1,1; movz v1,zero,v0`: it solved `BuddyMan::isConnected` and
`cFEUseExistingAccount::validateFields`. `cFEStateCreateStep1::isFormComplete` is still 93.85% with long locals.

## camera/trigger/cameratriggervolumes: getBoundaryPointClosestTo__9cCTVolumeRC8t4Vectorf (99.10%)

`cCTVolume::getBoundaryPointClosestTo`. Same size; the only differences are two swapped stack temporaries inside the
first loop (`center + delta * scale`) and the order of the `distance` register copy against the first call's argument
set-up. Tried: the expression as one statement, a named step or next vector, compound operators and both declaration
orders of `scale`. The box slot is only freed early (as retail does) through `tBoundBox::getCenter()`.

Not attempted in this unit: both `containsPoint` overrides and the trigger cameras' getPose/snap/update (they need an
axis-angle matrix helper or long VU0 float code). 0x00176270-0x00176320 and 0x00176438 look like this unit's local
copies of header inlines (the cCameraAlgorithm set matches in slot order).

## render/ps2graphicsman: cPS2GridMesh::Update overloads (partials)

- `Update__12cPS2GridMeshP8t3Vector` (99.73%), `Update__12cPS2GridMeshP8t2Vector` (99.72%): same instructions; only the walking pointers into the two source rows are bumped in the other order at the end of the inner loop (retail bumps the first row's pointer first). Tried: operand order of both indexes, references taken before the calls, `k++` between the calls, `k = i * 2` in the body (91-95%), `k += 2` in the for header, a separate `i` declaration and a while loop (62-82%). The width is the unsigned short at 0x190, and the second row's start has to be computed once before the inner loop (`nextRow`); with `row + m_iWidth + i` at the use it drops to about 63%. 2026-12-06: twelve more forms (`i + row`, `(strip + 1) * width`, row pointers, explicit `row++`/`nextRow++` in either order, `k++` in the calls, `i * 2`): none better than 99.73%.

## wscript/wscriptfunc: script functions (partials)

- `IsGamePathFunc__FiPQ24luno9cLunoCArg`, `IsGameModeFunc__FiPQ24luno9cLunoCArg`, `IsGameEventFunc__FiPQ24luno9cLunoCArg` (99.34% each): only the registers holding `numArgs` and the result pointer are swapped (retail s1 = numArgs, ours s1 = result). Tried: the helper returning bool and int, a result local, a bool local, returning the cLunoVar through a local, and passing the argument through a local. 2026-12-06: `return func(...)` directly, an implicit `return result;` and a named cLunoVar local: no change or 76%. 2026-12-12 (opus-hard-2): numArgs through a local, `data.Path` without the params pointer, the bool result (as bool or `!= 0`), the two-argument `cLunoVar(kLunoVarInt, ...)` constructor: 98.37-99.34%. The same shape matches in AIRandomFunc and CurrentTrickFunc; the difference is the bool returned by isGamePath/isGameMode/isGameEvent. 2026-12-13 (manager, from scripts/rtl_dump.sh): global alloc ranks the result pointer (4 refs over 46 insns, 0.174) just above numArgs (3 refs over 18, 0.167), so it takes s1; retail has them the other way. It flips if numArgs dies one insn earlier or the result pointer lives 3 insns longer with the same code. Tried (no change in those counts): a bool local, bool then int locals, `? 1 : 0`, a path local, a zero-initialised result, a direct return; a named cLunoVar flips it but adds a copy (76%). 2026-12-15: Ten IsGamePathFunc variants with countdown, indexed or pointer loops, earlier argument pointers, moving the parameter declarations and converting the static initializer did not improve the result. Kept GET_SCRIPT_ARGS. 2026-12-16: Recovered the explicit -1 constructor argument from all three PSP callers. Ten mode tests including constructor member initializers, a scoped macro, direct returns and pointer/loop variants kept the swapped registers or changed the code size. In IsGameEventFunc five inline result wrappers retained the swap. Four inline argument parsers grew the frame and an unsigned byte conversion gave no improvement.
  2026-12-12 (DevvyDont's //100% form, extern "C" with an explicit result pointer and an `int*` field pointer, is not portable as is): the data block named directly (99.24%), the helper's argument through an unsigned local, a copy of numArgs, an explicit Type/castInt store (76%), `if (...) return 1; return 0` (86%), and the statics or the data block declared in another order (89-92%): no gain.
## render/ps2graphicsman: 11 tasks not attempted yet (blocked on conventions or types)

Left over from the ps2graphicsman groups (#3149-#3179); none has C++ yet. What each one needs:
- **TImode (128-bit) values first.** 871 `SetShadowCharMatrices__15cPS2GraphicsManRC8t4MatrixRC8t4VectorT2` (vtable slot 101: DMA/VIF tags with 64-bit `sd`, a VU0 matrix
  copy, two `sq` vectors into the packet at 0x5A00, then the draw state at 0xE84); 911 `WriteMatrixUnpack` (one `sq` of a
  128-bit DMA tag 0x10000005 built with `por`/`lui`/`ori`, a VIF unpack and a VU0 matrix copy into `*packet`); 912
  `WriteLightUnpack` (a DMA tag, a VIF unpack, three `lq`/`sq` rows and a 10-quadword copy loop; a1 is unused, so the
  signature is unclear). A shared `unsigned int __attribute__((mode(TI)))` typedef and the tag constants should be
  designed once.
- **GS packet constants.** 898 `WriteFramePacket(packet**, int, int mode)`: modes 0/1 write GIF A+D packets (registers
  0x4C/0x4D) from 0x5A50/0x5A3C/0x5A84. Doable with 64-bit constants as in cLineBuilder, but the constant forms need care.
- **VU0 microprogram call.** 907 `ClipBoundBox__15cPS2GraphicsManRC8t4VectorT1RC8t4Matrix` (slot 93, ClipBoundBox(min, max, transform)): loads vf15/vf16/vf10-13,
  `ctc2 vi27, D_570 >> 3`, `vcallmsr`, then reads vi1/vi2. Needs a convention for microprogram address symbols (D_570).
- **Untyped callees or arguments.** 5996 `UpdateFullScreenEffects__15cPS2GraphicsMani` (slot 115: calls CopyFogSettings(this), SaveScreenTint(this, a1)
  and CopyGlowSettings(this, a1), all untyped); 5997 `RenderFullScreenEffects__15cPS2GraphicsMani` (slot 116: pushes the matrix at 0x6AF0 onto a
  0x40-stride array at 0x5930 and 8 bytes from 0x5900 into 0x59B0, count at 0x59C0; needs the 0x5900 header region
  declared); 889 `SetTextureFunction` (forwards to SetTextureFunction(texman, ...), which has no signature); 951 `Render__12cPS2GridMeshPC8t4MatrixPC20tMaterialBlockRecordP8t4Matrix`
  (cPS2GridMesh slot 7, a Render overload: calls slot 8 with (a1, *(short*)(a2 + 4)); argument types unknown); 955
  `addGarbageNode` / 956 `purgeGarbageNodes` (push an object onto a list, next at +8 and vptr at +4; delete every object on a
  list through its virtual destructor; like the PSP cGarbageMan Trash/Purge, but the PS2 versions take the list
  explicitly, so the names aren't certain).
## fe/festatenetchallenge: `setRankedSettings__22cFEStateChallengePopupb` (94.50%)
  this->func_002B1268, an if/else on STREAM_Playing (65.1%), && conditions (80.3%), a result local.
## fe/festatenetchallenge: `setRankedSettings__22cFEStateChallengePopupb` (94.50%)

Only the last call differs: retail emits `lbu a1` from D_004A4E8C, the call, then `lw a0` in the delay slot; ours the
reverse. Tried an int, unsigned char and reference local, the box in a local, a cast, the `if` inverted and (as a
test only) a volatile read.

## fe/festatenetchallenge: `onWidgetCreate__22cFEStateChallengePopupP8cUIThing` (97.83%)

The same last-call pattern as setRankedSettings above: before `setCurrentEntryByIndex(D_004A4E8C)` in the
ListBoxCPURiders branch retail loads the count (`lbu a1`) before the list argument and puts `daddu a0` in the delay
slot; ours the reverse. Tried the call through `this->Unknown6E0`, an assignment expression, int and unsigned char
locals, a cast, the store after the call and the widget cast in place of the local. Possibly D_004A4E8C is really an
unsigned char (all four declarations say int). 2026-12-12 (manager): tested and ruled out: retail stores it with `sw` (onWidgetEvent) and loads it with `lw` (onCreateScreen's setNumberAI), so it is an int; as unsigned char setRankedSettings stays 94.50% and onCreateScreen stops matching. 2026-12-12 (w2): the count through an unsigned char inline (`numAIRidersEntry()`) and the call through an inline taking `(cUIListBox*, unsigned char)`: both 97.83% here, setRankedSettings 94.50%. The count read through a `const int*` to it (what matched onWidgetEvent's store): no change in either.

2026-12-13 (manager, RTL dumps): the cause is in the scheduler, not the allocator. In ours combine merges the count
read into the argument register (`a1 = zext(mem:QI gNumAIRidersToPreselect)`), so the first scheduling pass sees two
independent loads (`a0 = this->Unknown6E0`, `a1 = count`) and keeps their source order. Retail's order (count first,
list pointer in the delay slot) is what the pass produces when the count is first read into its own pseudo that
combine could not merge: that read then has the longer path to the call and is scheduled first. A read that combine
cannot merge reproduces it: `setCurrentEntryByIndex(*(volatile unsigned char*)&gNumAIRidersToPreselect)` makes
setRankedSettings MATCH and brings this function to 98.53%. That cast is a matching trick, so it is not committed;
what the original source did to keep the read separate is not known. Ruled out: `volatile int` for the global (gives
`lw` + `andi`, 92.2%, and onWidgetEvent still needs its pointer store). In this function a second effect remains with
the volatile read: the store `Unknown6E0 = list` makes the byte read wait a cycle (a QImode read may alias the
store), so `a0 = list` is scheduled first; retail has the read first.

## camera/race/racealgorithms: follow distance, drop and look-at height


## wscript: `unknownDefaultFloat` (matching device, unconfirmed)

`src/wscript/wscriptargs.h` passes the repeated `0.0f` defaults of `tMakeFlagData`, `tMakeMeshAnimData`,
`tMakeConveyorData` and `tMakeBoostData` through `unknownDefaultFloat`, an inline that returns its argument.
Retail keeps that zero in an FP register (`mtc1 $zero` then `swc1`). GCC 2.95 stores a literal with `sw $zero`;
a value returned by an inline stays in the register. `int` and `-0.0f` literals, chained assignment, setter
inlines, initializer lists and the PSP all-parameter constructor did not do it. The original source form is
unknown. All four functions match.
## Solved-function notes (front end and camera)

`cFEStateOptionsController::vibratePad` matches with the g++ `>?` (max) operator.

updateCamTargetLate matches with the smoothed height in a local (stored, then scaled) and the speed min in a static
inline helper (DevvyDont's form; `<?` in place or EA::Math::fMin gives 97.90%). updateFollowDistance matches with `<?`/`>?` for both the distance clamp and the ExtraBoostDist decay (fMax
there left the stores misordered). updateDropWithSpeed matches with the PSP accessors, rampStep and
a separate crouch result. See section 3.5 of hard_partials_lessons.md.

`cCamera::updateCamMat` matches (2026-12-16; was 95.23%, retail frame 0x150 against ours 0x130). The missing
0x20 was `tPose pose` declared at function scope: temporaries and block-scoped locals share freed stack slots in
GCC 2.95 (`expand_decl` uses `assign_temp`), so with the pose in the else block the identity temporary, the
getPose temporaries and the rotation matrix all moved down by 0x20. The rest came from: `Pose.setIdentity()` (PSP
name, now inline in include/vector.h) giving retail's sp+0x20 address register from the prologue; the blend
loop's locals in one scope (retail's slots show the position block still live in the target block); the PSP's
`CamMat.translate(t4Vector(-t3Vector(Pose.P), 1.0f))` for the temporaries' order; `Pose.Q` used directly instead of
a `const tquat&` local, so &CamMat is formed first; one `node` variable for both loops (s0 in the second loop);
the two w = 1.0f stores Position first; and the divided weight as its own local (`blend`) in both loops, so
local-alloc gives it the first callee-saved float register and the `1 - blend` the next.

The camera helpers' "t4Vector::ZAxis address" difference is solved: the VU0 vector operators in include/vector.h take
their vectors with the "o" (offsettable memory) constraint, so a global's address is formed in a register as in retail.

## sound/icepick/worldsound: one partial
- `update__17cAudioOverlapListRC8t4Vector` (98.39%): one `lq` of the difference vector is scheduled before the 10.0f constant load instead of after it.
- Not attempted: `CalcAudioVolumeBox` (246 instructions, oriented-box cross products) and `TriggerGridAudioNode` (546).

## sound/ssxMusic: one partial and one operator match
- `ResetMusicLevel__9cSSXAudioP6cRider` (84.29%, sound/ssxMusic). Retail always clears the fade-in counter at 0x628C and returns whether GetCharacterLevel is nonzero. The store is after the branch target. Retail copies the level to v1, branches on v1 and clears a0 in the delay slot. The current code branches on v0 and copies it to v1 in the delay slot, then clears v1 on the nonzero path. The direct boolean test compiles to sltu and sw zero (63.93%). 2026-12-15: Ten variants with a separate zero count, switched stores, a switch on level, early returns and reversed assignment order reached at most 84.29%. 2026-12-16 (manager, 10 more): a copied result, a switch, a ternary, a bool or unsigned level all fold to sltu (63.93%); the store in both arms 70.36%; two returns 52.50%. The GameCube copy was not found (no strings, and a search for GetCharacterLevel by its 4 and 8 compares found nothing).
- `UpdateMusicFadeIn__9cSSXAudio`: matches only with the g++ `<?` and `>?` operators for the 0 to 1 clamp (fMin and fMax leave other registers).
## ai/motion/groundmotion: checkWallCollisions__13cGroundMotion (99.09%)

Same behaviour and frame. The only difference is one instruction slot: after `Velocity - info.Ivel` retail
loads the result for its copy into `relVel` after the `-1.0f` constant (`lui`/`mtc1`) of the unary minus; ours
loads it first, so the copy and the qmtc2 use other registers (v1/a0 for v0/v1). Tried: copy-init, direct
init, a const local, a separate assignment (worse), `info.Inorm * -1.0f` and the PSP's unary minus (same).
include/vector.h was on hold (bulletin 103/106), so a clobber on the binary operator- wasn't tried.

## fe/festaterewards: updateMarkers

- `updateMarkers__20cFEStateMountainRoom` (91.34%, equivalent): six marker counters live on the stack with their
  strength-reduced offsets. 2026-12-10 (agent-1): each marker written as DevvyDont does, `if (level < 4)
  setElement(done) else setElement(not done)` then `markers[count++]->setVisible(true)`, in place of one ternary
  argument (52.86% -> 91.34%). Left: ours hoists the race markers' base (`this + 0x58`) out of the loop into one more
  stack slot, so every later slot is 4 higher and the race case reads the base back. Tried since: the two field
  stores written out in DevvyDont's order (86.30%), and a static inline taking the marker pointer, in either order
  (no change). Earlier: a switch or a shared element local (both merge the six branches), a loop condition for the
  table's end test, a wrapped or ranged trophy test and function-scope loop counters.
  2026-12-12 (manager, 5 tries): race markers through `this->` (91.34%), the increment as its own statement
  (91.26%), `*(mpRaceMarkers + numRace)` for the race case only (83.78%, but 1092 bytes against 1088), the same
  for all six arrays (59.36%) or all but the increments (62.32%). 2026-12-12 (w2, DevvyDont //100% body): retail recomputes `this + 0x58` (mpRaceMarkers) in the race arm and merges its done/not-done stores like the other five arms; ours hoists that address out of the loops into a stack slot (an eighth loop invariant), leaves the race arm unmerged and is 36 bytes bigger. Tried: an element-first store helper like DevvyDont's setMarkerElem (91.34, no change), an int level (89.48), the event enum names, a const event (91.34), a raceMarkers local per trophy (85.08, 1092 bytes), a ternary element (72.48).
  2026-12-12 (w7): only the gameEvent == 0 arm differs: ours duplicates its setElement/store tail where retail shares one, because retail keeps numRace * 4 in s3 and ours spills numRace (0x24(sp)). The six arms are written alike, so this is allocation, not a source shape.
- `SetCurrVolume__9cSSXAudio14eVolumeControlf`: matches only with the g++ `<?` and `>?` operators for the 0 to 1 clamp.
- 2026-12-12 (w2, tail-merge screen): retail picks the race marker's element and shares one setElement store pair (as ours already does for the other events); ours keeps a pair per branch. The element as a ternary in the race arm (72.48%) or every arm (46.64%) is far worse.

## bx/ps2main: cPS2ExecutionMan thread flags (MATCH, only with `volatile`)

`Quit`, `Halting` and `LoadModule` are declared `volatile`. The timer thread, the load thread, the interrupt
handler and the main thread share them, so this is probably what the original did. Without it, `halt` and
`init` fill a delay slot that retail leaves empty (91.67% and 97.99%), and the load thread `loadThread`
uses `beqzl` (88.97%).

## ai/motion/groundmotion: setupGroundVectors__13cGroundMotionR14tIntersectInfoRf (97.68%)

Same behaviour and frame. Only the registers differ in the no-hit branch: retail sets the false return value in v0
right after loading the rider pointer, before the GroundNormal/GroundVelocity stores, so the copies there use
a1/a2/v1 where ours use v0/v1. A single `bool hit` returned at the end is worse (96.92%).

## fe/festatenetmainmenu: func_001C2A18__24cFEStateNetQuickMessages

- **Best:** 98.16% (`scripts/check_func.py fe/festatenetmainmenu <name>`).
- **Differs:** only in a delay slot: retail loads the popup pointer for the strcpy source into the bnel's delay slot,
  ours loads it inside the else block. (setSlider, listed here before, matches since 2026-12-10: early returns,
  the row as a float before the divisor is picked, and the step in its own local, as in DevvyDont.)
- **Tried:** reloading Unknown69C for the source (kept), a separate source variable (87.8%), the text pointer taken
  before or inside the if (98.2% best).
## fe/festatenetcreate: func_001B9558__19cFEStateCreateStep1, func_001BA110__19cFEStateCreateStep1

- **Best:** 93.85% (isFormComplete, 2026-12-09) and 76.15% (validateFields).
- 2026-12-09, isFormComplete at 93.85% (was 59.6%): `bool yes = true; bool ok = false; if (len0) { if (len1) ok = yes; }
  bool ok2 = ok; if (ok2) { ok2 = false; if (len2) ok2 = yes; } bool ok3 = false; if (ok2) { if (len3) ok3 = yes; }
  return ok3;`. That gives the shared `li a2,1`, every `movn` and both result copies. The only difference left is that
  stage 2 branches with `beqzl` where retail has `beqz` with `v0 = 0` in its delay slot. Tried for that: `ok2 = false`
  with a separate copy of ok (90.6%), an else branch, a negated test, a ternary (89.8%), stage 3 in the stage 2 form
  (86.9%), declaring ok before yes (60.0%), and `!isEmpty()` or `!= 0` tests (no change).
- **Best:** 59.6% (isFormComplete). validateFields matches (2026-12-09).
- 2026-12-09, validateFields MATCH: `bool ok = a(); bool yes = true; bool r = false; if (ok) { if (b()) r = yes; }
  bool t = r; r = false; if (t) { if (c()) r = yes; } return r;`. Retail keeps one result variable, loads the 1 once
  for every `movn`, and tests a copy of the result at each stage. The same form gives isFormComplete 82.9%.
- **Differs:** both are `&&` chains of bool tests (four account strings non-empty; three member checks); retail
  keeps a 0/1 result per step built with `movn` and branches on it, ours branches directly. validateFields
  (cFEUseExistingAccount, 90%) has the same shape. The callees return bool and match, so their types were not changed.
- **Tried:** plain `&&` and stepwise `ok = ...; if (ok) ok = ...` for the chains; `bool ok = a && b; return ok && c;`
  (and `ok = ok && c`), an int `ok`, `?:` forms, `if (a && b) ok = true;` with separate result bools, a local inline
  helper for the first pair, and a `do { } while (0)` around the stages. All of them end with `sltu` for each stage.
- **Why:** jump.c turns each stage's last test into a conditional move (`x = 0; movn x, one, test`) with its own
  register holding 1; combine then folds a single-use `1` back into `sltu`. Retail's `movn`s all read ONE register
  loaded with 1 near the top (`li a2,1` / `li s1,1`), which is what stops that fold. A shared `bool yes = true;`
  local used as each stage's value reproduces retail's `li s1,1` and `movn` (but not the result registers), so the
  original has some shared true value there; what it was in the source is not known.
## camera/trigger/triggeralgorithms: second copies of cCameraAlgorithm inlines (func_00176270 ... func_001765F8)

- **What they are:** byte-identical second copies of header inlines whose first copy already has the real name
  elsewhere: func_001762C8 = cCameraAlgorithm::getTargetPos, func_001762F0 = updateAlgorithm, func_00176320 =
  shouldSnapOnUpdate, func_00176270 = a camera-algorithm destructor, func_00176438 = a one-line getter, and the
  2-instruction empty bodies (func_001762A0__Fv ...). triggeralgorithms starts with `#pragma implementation
  "cameraalgorithms.h"`, so GCC emits every inline of that header there as well.
- **Why they can't match yet:** the real names are already taken by the first copies (racealgorithms /
  cameraalgorithms), symbol_addrs.txt can't give two addresses one name, and objdiff pairs functions by name, so
  the pragma-emitted getTargetPos__16cCameraAlgorithm never pairs with func_001762C8.
- **Ruling (2026-12-01):** leave them as INCLUDE_ASM with no SKIP_ASM block; don't redefine the inline in the .cpp
  (other units would stop inlining it). They count as done when the tooling can map a duplicate name (local
  symbols) or the build drops the duplicate.
- **2026-12-10 (opus-hard-1, not-started push):** the last three copies now match as uncalled free functions with
  the same body, renamed in symbol_addrs.txt like the others: func_00176270__FP16cCameraAlgorithmi (the deleting
  destructor: an explicit ~cCameraAlgorithm() call, then ::operator delete when flags & 1),
  func_001762F0__FP16cCameraAlgorithmb (updateAlgorithm calling update()) and func_00176438__FPC16cScriptAlgorithm
  (the word at 0x18). The unit is 54/54.
- **First copies (2026-12-03, w3):** camera/race/racealgorithms also has `#pragma implementation
  "cameraalgorithms.h"`. Retail emits the header's inlines in both units (the first copies at 0x167DE8-0x167F70,
  the second ones here), so the four destructors there now MATCH: _$_16cCameraAlgorithm (was func_00167DE8),
  _$_22cManualCameraAlgorithm, _$_22cEditorCameraAlgorithm and _$_15cChaseAlgorithm. ~cBasicCameraAlgorithm is
  an inline {} (retail expands it in the cManual and cEditor destructors).

## main/inputsync: preupdate__10cInputSync (94.01%)
## main/inputsync: preupdate__10cInputSync (96.83%)

- **2026-12-16 (helper, 8 tries, no gain):** the frame difference (0x170 against 0x160) is the hoisted 24 alone:
  it takes s5, one more saved register. Loop pass 2 counts measured with `-dL` (need 257 or more): the PSP's
  `cGameComm::syncInputEnabled()` as an inline (with the PSP `!disconnected()` it gives xori/sltiu, 96.66%; with
  the PS2 test inside it, 254 and no change), `delay >? 2` (254), `++tick % numsamples` (254), the sendlimit clamp
  as `<?` (255, other code), the PadSample local outside the tick test (254), and `samples[writepos++ % latency]`
  in each subset of the three copy loops (one loop 256, two 258, all three 260, but 90.6-93.1%: the writepos
  store moves).
- **Cause (2026-12-13, manager, `rtl_dump.sh ... -dL`):** the constant 24 (insn 50, life 2, savings 2 because the NumButtons store reuses it) is hoisted when 64 * 2 * 2 = 256 >= the outer loop's real insns. Ours has 270 in the first loop pass (not hoisted) and 254 in the second (hoisted); retail's second pass had at least 257. So retail's source leaves 3 or more instructions in the loop at that point that later passes remove. Tried: `samples[writepos++ % latency]` (260 insns, not hoisted, but the copy order changes: 90.62%), a slot local, `writepos += 1`, the PSP's processLocalInput(SyncedPad&) as an inline member (251 insns, 94.37%, 1400 bytes).
- **Fixed (2026-12-09, was 92.6%):** the queue tests as `latency + (1 - numsamples)` give retail's order: load
  latency, add 1, load numsamples, subtract. The plain `latency + 1 - numsamples` folds to
  latency - (numsamples - 1).
- **Differs:** ours keeps the constant 24 in s5 (the pad stride mult and `compressed.NumButtons = 24` share it, so
  the frame is 0x170 against 0x160); retail loads `li 0x18` again at each use. Everything else matches.
- **Fixed (2026-12-10, was 94.01%):** two behaviour errors, both found against the DevvyDont body and retail: the
  sending pad's queue test is against `sendlimit` (not latency), and `tick` is only incremented, with
  `tick % numsamples == 0` as the test. DevvyDont's own match of the hoisted 24 is a marked fakematch (a redundant
  pointer local), not ported. Also tried: the connected test as one && expression, readPacket in the while
  condition (no change), a ternary clamp of delay (96.52%).
- **Tried:** parentheses, `1 + latency`, reversed and <= forms; an inline returning latency + 1 gives 93.5% but has no
  known source name. 2026-12-09: `latency - numsamples + 1` (91.91%), `-numsamples + latency + 1` (93.94%, 1412
  bytes), a `window = latency + 1` local (90.40%), `(latency + 1)` and `latency + 1u` (92.58%). With the new form:
  NumButtons from a sizeof, sample and compressed at function scope, `*(syncedpads + i)` (no change).

## visualfx/snowfall: render__8cSnowBoxR8t4Matrixfff (98.28%)

- **Differs:** scheduling only. Retail keeps every store to the stack in source order: the offset copy into the
  reused temporary (0x90) before the one into tSnowBoxData (0x0), the colour channels between the other fields, and
  the load of mParticleOffset.x for the first range test after the last store. Ours moves the temporary's stores, the
  colour copy and that load above the tSnowBoxData stores, which also renames a few float registers. Same
  instructions otherwise: matrix product, VU0 divide, field values, range tests and the two graphics-manager calls.
- **Tried:** the colour as one t4Vector(...) or tARGB(...) assignment, the PSP statement order, devvy's order with
  one reused temporary (kept: retail's store order), the temporary declared first, the colour floats written inline,
  tSnowBoxData through a reference or a pointer, the temporary through a pointer.
## camera/trigger/cameratriggerman: checkCollisions__17cCameraTriggerManR6cRider (99.49%)
Ten more variants tested inline access and clearing through a manager, array reference or pointer,
a copied or unsigned view, an early second read and reversed callback assignments. The array helper
keeps view*4 but adds 0x14 to the manager before the index (99.32%). clearFlags only resets node
flags, so the retained view reload gives the same list.
2026-12-12 (w7): 99.49% with the exit loop written `if (!node->IsActiveFlag) { ... remove } else next`, which gives
retail's bnezl to the advance. Left: callback.list. Retail keeps view*4 in s0 across clearFlags and rebuilds this + s0 + 0x14
from it; ours re-reads rider.ViewIndex. Using `view` there in any form (&list[view], list + view, &list[0] + view, a list
pointer local, (list + view)->clearFlags()) keeps the whole address instead (98.66%); the callback set up before getNash
(97.94%). Earlier notes:
- 2026-12-12 (opus-hard-1): retail builds the two list addresses in different association orders (this + (view*4 + 0x14) for clearFlags, then (view*4 + this) + 0x14 with this reloaded from 0x40(sp)), so the callback address likely comes through a second copy of this (a pointer the callback set-up takes, not ActiveTriggerList[view] on the member).

- **Differs:** retail computes &ActiveTriggerList[view] twice (for clearFlags and again for the callback, after
  loading the nash pointer); ours keeps the first in s0. That shifts a few registers, and four of the inlined
  octant queries' spilled values sit in other stack slots. The query (all eight octants, inlined through
  nash::Nash::intersect) and the exit/enter processing are the same.
- **Tried:** member assignment of the callback (98.4%, kept), an aggregate initialiser (93.2%), the aggregate
  after a nash local (93.8%).
- **2026-12-10 (opus-hard-1):** `callback.list = &ActiveTriggerList[rider.ViewIndex]` (99.20%, kept): retail
  recomputes the address after clearFlags, ours now does too, but from a reload of ViewIndex where retail reuses the
  view*4 it kept in s0 and adds the spilled this again ((view*4 + this) + 0x14). Also tried: `ActiveTriggerList +
  view`, clearFlags through rider.ViewIndex, list after rider, no view local (98.12%), nash fetched inside the call
  (97.66%).

2026-12-12 (w7, DevvyDont //100% shape): DevvyDont builds the list address as `idx * 4 + this + 0x14`. Using `view` for callback.list, as it does, lets GCC keep the whole address and loses (98.66%); so do the callback declared first, `ActiveTriggerList + view` and a list pointer local (98.66%). The box built from two getPosition() references stays 99.49%.
- 2026-12-12 (w7, reload lever), no gain: retail keeps `ViewIndex * 4` in s0 across clearFlags and re-adds `this + 0x14` (reloaded from the stack) for the callback list, where ours reloads ViewIndex. Indexing the list with the `view` local (plain, `ActiveTriggerList + view`, with the rider stored first, or with getNash after the callback) CSEs the whole address instead: 98.66% each.

## fe/ovstateeventresults: cUnknownOVState473E00/473D28 `onWidgetMenu` (88.12%) and `handleEvent` (91.67%)
onWidgetMenu: same instructions, v0/v1 swapped around the `movz`. Tried `?:` (76%), a result local (88%), early
return with an if (76%). handleEvent (events 0 and 1 set Unknown0A0): retail shares the `return 0` delay slot.
Tried a switch (91.67%), if/else storing `event` (39.6%).

## fe/ovstatereplay: the save screens' `onWidgetEvent` (96.02%, 93.09%)
Same calls, tests and stores as retail (cFEStateOptionsDeviceSelect::onWidgetEvent's shape, one file type).
Retail keeps 1 and 6 in s-registers across the switch and stores mState/mIsProcessing/mIsSavePressed in a
different order. Tried: the status in a local or read directly (no change).

## shape/cmn/shpgetoffset: swizzle offset code (partials)
  2026-12-12 (opus-hard-2, at 88.38%): 14 more forms, none better: x folded into one statement (57.29%), lx before lo
  (76.62-82.21%), the y term unparenthesised (50.38%), x before y (57.29%), lx terms swapped (83.76%), the lo terms
  reordered (85.15-86.03%), the y terms swapped (82.94%), `x + y * width / 2` (88.09%), row/col locals (63.50% /
  79.12%), the result in y (81.76%).
- SHAPEI_pixeloffset16 (87.35%): the 16-bit offset (retail branches on page x < width / 128 with a delay-slot add). 2026-12-13 (manager): a search over about 170,000 statement and operand orders (compiled standalone, compared with the retail bytes) raised it from 73.18%: x and y are reused for the results, the else arm adds 0x20 to the in-page offset in its own variable (otherwise the constant is reassociated and the two arms share a tail). What is left in every order: the page row (`y >> 6`) and the in-page offset sit in each other's registers (retail t2/t3), and with them the two temporaries of the else arm. Both have three references, so the cause is in their live lengths, not the declaration order. The same search on SHAPEI_pixeloffset8 (630 forms: bit temporaries, joined or split x, early product) found nothing better than the current form.

## shape/cmn/shpsubs: shape file helpers (partials)
- SHAPE_findblock69 (62%): same length and logic as retail (104 bytes); retail keeps an extra copy of the shape pointer in a1 and uses bnel with the type constant in v0, we put the constant in v1 and add one more addiu. Tried a plain while loop (55%), a do/while with the type test duplicated before the loop (62%). Retail facts (2026-12-06): the pointer being walked is in a1 (copied from a0 at entry and again in the loop), a0 is reused for the next pointer (`a0 = 0; movn a0, node + off, off`), the result is in a2, the 0x69 constant is reloaded in the loop instead of hoisted, the found code exists twice (once on a1, once on a0) and there is one return. Tried about 30 more forms in the scratchpad: inline next/find helpers, goto loops, do/while and while loops, the parameter reused as the next pointer or as the walking pointer, a separate `next` local, and different declaration orders. Reusing the parameter as `next` gives the a0/copy pattern but GCC then merges the two found blocks and uses a0 at entry; a separate `next` local keeps both blocks but puts it in a1.

## shape/cmn/unpackf: DXT decoders (partial)

| visualfx/avalanche | `renderLines__20tActiveAvalancheNode` | 99.88% | equivalent | Same instructions, registers and stack offsets up to 0xD0; retail's frame is 0x40 bigger (0x1D0 vs 0x190), so fSinCos's s/c slots sit at 0x110/0x114 instead of 0xD0/0xD4: one unused t4Matrix-sized slot after preRotate's saved offset. Tried: the copy-constructed rotation (PSP form), position declared first, the axis as a named local or a temporary, a named angle local. Unused locals are dropped, so a dummy can't fill it. 2026-12-09 (agent-1): an unused `t4Matrix` local in eamath.h's preRotate, between the saved offset and setRotation, makes renderLines match (the extra slot sits exactly there), but it breaks calcPose and calcLookVectorFromPitchAndHeading in camera/race/racealgorithms and the PSP t4mat::preRotate has no such local, so the slot is specific to renderLines. `*this = *this * old` in preRotate 89.55%; a separate rotation matrix copied into *this 90.89%. 2026-12-12 (manager): preRotate as `*this = *this * old` in eamath.h (89.55%, and it costs racealgorithms and irradiance a match each, reverted), a copied matrix in a block (91.71%), `rotation = t4Matrix(rotation)` (90.86%). 2026-12-12 (w7): DevvyDont's //100% body explains the missing 0x40: its matrix `*=` is declared to return the matrix BY VALUE (with no return statement), and the ignored 64-byte return temporary is retail's extra slot. The PSP DWARF shows t4mat::operator*= as `void operator*=()`, the same display it gives the struct-returning operator*, so a by-value return fits. Ours is `void operator*=` in include/vector.h (about 38 .cpp users; calcPose and irradiance match with it), so this needs a whole-tree check; not changed. 2026-12-12: t4Matrix::operator*=(const t4Matrix&) returning a t4Matrix (as DevvyDont has it, but legal: `return t4Matrix();`, an empty-constructed temp, which reserves the 0x40 bytes without stores) matches renderLines but loses 18 matches across the tree (camera algorithms, cPS2GraphicsMan::RotateView/SetView/AppendView, cIrradiance::AddSunTerm, OnStartObjectUse, CalculateBaseTransform); `return *this;` adds a copy (93.68%). On Tour's DWARF has it as void. Not kept. 2026-12-12 (w2): matches only with a dummy by-value return; rejected (a file-local preRotate whose product-assign step returns an unused default-constructed t4Matrix gives the 0x40 slot). |
| visualfx/avalanche | `getFrameData__20tActiveAvalancheNodef` | 99.97% | equivalent | 2026-12-16 (manager, 97.63% to 99.97%): every packed-history read written as `m_node->m_history[i].field` (and `[i + 1]` for the next frame) instead of through a `history` pointer, as the keyframe angle already was; each address is then a short-lived temporary, which fixes `this` (s1) and the reloaded address before the angle read. Left: the four spill slots (0xF4-0x100) hold `ret+0x20`, `this+0x20`, `&sin`, `&cos` in pseudo order 1050, 1051, 1054, 1055; retail's order is `&sin`, `&cos`, `ret+0x20`, `this+0x20`. These pseudos are created by the loop pass for invariant addresses (not in its move list), and their numbering doesn't follow first use. 2026-12-09 (was 96.20%): the emitter loop's time step as the PSP writes it, a ternary that repeats `time + cAvalanche::m_UpdateTimeStep * m_node->m_speed` in both the test and the chosen arm (the PSP calls UpdateTimeStep() twice), against a `last` local (the same with `last` written out); now 24 bytes short (was 28). Left:`this` in s0 instead of s1 (renames registers throughout) and three history-pointer stack slots in another order. Earlier notes: Same control flow, frame size and stack layout; register allocation only. Our inner emitter loop keeps the 30.0f constant in a callee-saved register (an extra fs7 save) where retail reloads it in the loop test, and `this` lands in s0 instead of s1, which renames registers throughout. Tried: do-while with an explicit precheck, while, for(;;) with a break, frameTime assigned in the test or carried between iterations (drops fs7 but CSEs the int frame), the test operands swapped, 30.0f * time, a local rate variable, passing true for the emitter's bool, one history pointer. The time/nextTime split (retail's mov.s fs3, fs0) needs nextTime as its own local. |
| visualfx/dynamicsprayfx | `updateRockSpray__15cDynamicSprayFX` | 99.49% | equivalent | Only the 1.0 of the three clamps: retail keeps it in its own temporary (ft3) and the `across` value in ft4; ours folds it into the saved 1.0 (fs0) one register lower. The chance is `braking < clamp(carve) ? clamp(carve) : braking` with the clamp evaluated twice, as retail does (a single local gives 83%, `>?` 79%). Tried: if/else, ternary and minf forms of the `across` cap (99.26-99.49%). DevvyDont's body only matches with a fake `if (self)` branch. 2026-12-12 (w7, DevvyDont //100% shape): a dt local for the speed factor and the update, the side flip through a `* -1` temporary, carve before brake, the two conditions nested, nested with the dt local (all 99.49%); the dot the other way (99.44%); a carving local clamped once (83.49%). Ten variants with shared or brake-only upper limits at three declaration sites, inline saturation helpers and conditional assignments still folded the upper limit into fs0 or changed the branch sequence. |
| visualfx/dynamicsprayfx | `updateChunkySpray__15cDynamicSprayFX` | 98.05% | equivalent | All 25 float constants and the carve/brake and off paths match apart from two register swaps (s6/s7 for `&position` and the 0xE8 stride; fv0/fv1 for B8 and 1250.0). The gap is the landing loop: retail counts it up (`slti s7, 2`) and hoists 2.52 and 1.0 into fs9/fs0, so its two `<= 1.0` clamps compare against fs0 and preset a fresh 1.0 (`bc1tl`); ours turns the loop into a down-counter, leaves 2.52 in the loop and shares one unhoisted 1.0 between the clamps and the second jitter. Tried: preset, if/else and ternary clamps, do-while, unsigned, `<= 1`, `!= 2` and short counters, one function-scope `i` for both loops, `cps2kph(70)` for 2.52, and removing the jitter, scale or velocity block (the loop stays reversed every time). In the brake branch `FXRand(1.0f) * 200.0f` (not `FXRand(200.0f)`) keeps 200.0 out of a saved register, as retail does. 2026-12-12 (w2): the landing loop's emitter as a reference local (96.31%); no confman value matches 2.52, 1200, 55, 500 or 0.4 under a spray name. **2026-12-16 (98.05%, right size):** the second clamp is its own variable (`push`), multiplied in afterwards, as retail does. What is left has one cause, found with the cse and loop dumps (`rtl_dump.sh ... -ds` / `-dL`). In ours the first 1.0 after the jitter block is loaded for the first clamp (reg 204) and CSE shares it with the second clamp, the w component and the later FXRands; it is set after a branch and used in several blocks, so the loop pass may not move it. Retail compares against the hoisted 1.0 (fs0, the one the FXRands use) and presets each clamp result with a fresh `lui/mtc1`, which is what the brake loop's clamp also gets, because there a 1.0 is loaded at the top of the loop body before any branch. A stand-in test (a `float limit = 1.0f` first in the loop body, used by both clamps) gives retail's clamp code exactly and 98.81%, so the original has some use of 1.0f before `if (UnknownD4 == 2)`, or the three later uses in separate CSE blocks. Not landed: no natural statement found for it. Still open after that: 2.52 is not hoisted (its register lives one insn; kph2cps(30) lives four because it comes from an inline), and the loop is reversed on the second loop pass (`Can reverse loop`), which needs the counter to have no other use and no remaining giv; retail's counter counts up, so in retail `i` or `ids[i]` was still referenced on the second pass. `cps2kph(70.0f)` for 2.52: 97.57%. 2026-12-16 (later): the landing loop's emitter as `Emitters[ids[i]]`, `(Emitters + ids[i])`, `id` read just before the update, `++i` (all 97.11%); the 2.52 clamp, the push clamp, both, or the whole scale block moved above the jitter test (96.13, 95.51, 93.91, 94.83%); jitter.w = 1.0f (98.02%). |
## ai/rider: `OnEndObjectUse__6cRideri` (92.79%)
Same behaviour; only the illegal-bolt loop differs. Retail computes the profile slot pointer
(`index >= 0 ? &Unknown290[index] : 0`) in v0 with a `b` over the null arm, and fills the two `continue` branches
with branch-likely `s3--` from the loop bottom. Ours sets the first enablePart call's a1/a2, and a3 = 0, before
the test, so the null arm has no branch and the delay slots fill differently (8 bytes shorter). The same expression
matches in getEquippedBolts. Tried: if/else for the pointer, the pointer inline in the condition, a bool local, the
`continue` form, and a count-down loop (92.50%).
2026-12-06: `career->findSlot(bolt->BoltID)` (as a local or in the condition) gives the same code. Retail keeps the
index and the slot pointer in one register (v0), which stops the post-reload jump pass from hoisting the null
assignment; ours has them in v1 and a3, so it is hoisted. Register allocation, not source shape.
2026-12-12 (manager, DevvyDont structure): the sound-handle array as an `int*` local (taken between the NIS flag stores, after initAlways, or just before the loop), the slot lookup as a static inline with a `short` index and an early `return 0`, and `Unknown2 & 0x10` in place of isEquipped: all 92.79% or lower (91.24%).
2026-12-12 (w7, DevvyDont //100% shape): retail keeps the null result of the slot lookup (`b; daddu v0, zero, zero`) and uses branch-likely skips, where ours folds the null path away and is 8 bytes shorter. All 92.79%: a short index, `Unknown2 & 0x10` in place of isEquipped, if/else for the slot pointer (with either test), findSlot, a static inline lookup helper shaped like DevvyDont's (`short k; if (k >= 0) return &slots[k]; return 0;`), the loop counter declared before the loop.
2026-12-16 (manager, dumps): the bolt loop is reversed by loop.c pass 1 ("Can reverse loop"; `i` has no givs because `bolt` is its own biv), and the new decrement (insn 588) replaces `i++` at the bottom. By sched2 it sits in the top block before the first `bltz`, so dbr puts it in that branch's slot unannulled; retail keeps it at the bottom and copies it into the two `continue` branches as branch-likely slots. So the gap is where the decrement ends up between the loop pass and sched2, not the slot lookup. Tried: `bolt++` at the end of the body (92.79%), `&bolts[i]` per iteration (91.24%, retail's 608 bytes, decrement still at the top), `while (total-- > 0)` (90.41%). Then the sched1 dump: ours makes 6 interblock/4 speculative motions, and `-fno-sched-interblock` reproduces retail's loop shape (`bltzl`, `b` over the null arm). So retail's bolt loop was not scheduled as one region: either its CFG was nonregular (no jump table in the retail asm) or the loop was over haifa's 100-luid/10-block limit. Ours is 86 luids. More inline notes did not change it: `findSlot` (+3 luids) and `getAnimModel()` in the four calls (+19) are both 92.79% with the same motions. See gcc_internals.md section 6. Region sizes (`-fsched-verbose-3` prints haifa's regions; the luid count script is in the manager tools): ours is one 8-block region of 66 luids; `getAnimModel()` in the four calls 84, plus `findSlot(bolt->getBoltID())` 88, plus temporary `getPart()`/`isIllegal()` accessors 95 (91.47%), `-g` line notes 75. None reaches the 100-luid limit, and empty inline calls leave no notes. Retail's sound-handle loop was still scheduled as a region (with interblock off ours gets `bltzl` there), so retail lost only the bolt loop's region. Open: what in the original source made that loop too large (or irregular).

| render/ps2glow | `WriteFogDraw__15cPS2GraphicsManiiPPc` | 80.71% | equivalent | Fresh decomp (no DevvyDont body): the depth fog draw packet. Same packet words and loop; only register allocation and spills differ. Retail keeps 0x1000 in a saved register across the calls, spills x and the scissor bottom to separate 16-byte-aligned stack slots (`0x10(sp)`/`0x20(sp)`, frame 0xD0 against our 0xB0) and keeps the column count in s5. Tried a scissor pointer local (68.10%), direct Unknown59B0[index] fields Y first (71.39%), and the screen height read early with the Y offset computed late (71.39%). 2026-12-11 (h2, 71.39% to 72.60%): the Y offset computed into the 0x1000 local, so the constant and the offset share retail's register. 2026-12-11 (w2): BEHAVIOUR FIX, 72.60% -> 75.56%: the closing XYOFFSET used `full`, which by then held the Y offset; retail reloads 0x1000. 2026-12-12 (w2): the closing FRAME restore reads Unknown5A84 into an int local before GetScreenWidth() (75.56 -> 77.70). 2026-12-13: walking `int stripX = x;` by `stripX += 32` with `int u = stripX << 4` (matching `WriteFogBlend`'s strip walk) matches the entire strip loop's preheader and register allocation (77.70% -> 80.71%). **2026-12-16 (no gain, 80.71%):** frame cause found. Retail spills packet (0x0), offsetX (0x4), x (0x10, a 16-byte slot because x is used as a DImode subreg) and bottom (0x20) and keeps columns in s5; ours keeps x in fp and spills columns (all narrow slots, 0x10 less). The call-crossing globals compete for s5/s6/s7/fp after local-alloc has given texBase, full, width, framePage and zPage their registers: ours ranks x (5 refs, live 127, 787) above y (751) and columns (4 refs, live 115, 695), so columns loses. Retail must rank columns > y > x (columns in s5, y in fp). The s3 that carries x into offsetX across the first call in retail is a reload register (callee-saved spill reg inheritance), not a second variable. Retail's slot order (offsetX before x) also means offsetX's pseudo is older than x's: declaring `int offsetX;` before the reads reproduces that order (80.72%) but not the allocation. Tried: x walked by the loop directly, x declared before y, p loaded before columns, an early `stripX = x` copy used by the scissor and loop (copy-propagated away), offsetX declared first. |
## sound/ssxAudio: `LoadMixes__9cSSXAudio` (96.68%)
Same instructions, stack slots and constants. Retail spills the hoisted `&mAudioMixes[0].musicLevel` to
`paLevel`-style addresses through a0/v0 in a different order in the prologue, and each `mAudioMixes[mNumAudioMixes].x =
value` store puts the index in v1 and the value in v0 (ours swaps them). Tried: `value` at function or loop scope, the
config-file object declared before `mNumAudioMixes = 0` (94.82%), a per-branch copy of `value`.
| inline/uithing_3A4900 | `__8cUIThing` (and `__Q28cUIThing10tAttrThing`) | not attempted in source | - | Both match with an inline `tAttrThing()` that sets mOrientation, mActive, mEnabled, mVisible = 1 and mPivot = 9 (the rest 0), as #pragma implementation copies of ui/uithing.h. But adding that constructor makes cUIThing(cUIScreen*, cUIThing*) in ui/uithing stop matching (it would run it too), so it is left out for now. |
| util/menu | `render__21cUnknownGraphMenuItemRC5tRect` | 97.05% | equivalent | Same instructions, size and frame layout apart from one register: GCC keeps `%hi(kGraphLineColor)` (the curve colour) in s7 from early in the function, which costs an extra saved register (frame 0x1F0 vs 0x1E0) and shifts a few registers in the curve block. Tried: setGraphColour for the box colour too (91.5%). Block-scoped uv/position (sharing retail's sp+0x110 slot) and the const tARGB& helper (colour reloaded after the draw-layer store) got it from 81% to 97%. |
2026-12-06: eight while/for forms with `cur != 0 && !(key < cur->mKey)` as the loop condition and the step through
`(*link)->mHashLink` or `cur->mHashLink`: 72.97-78.91%, none better.

## fe/festatenetmainmenu: onWidgetEvent__13cFEStateStatsP8cUIThingUi (96.58%)
2026-12-12 (w2): DevvyDont's //100% body still matches only through its RETAIL_VTABLES fake classes (separate shown/hidden object types for the lose-focus tails); its plain-C++ branch is the form we already have. Not ported.

- **Best:** 94.76% (`scripts/check_func.py fe/festatenetmainmenu onWidgetEvent__13cFEStateStatsP8cUIThingUi`). 2026-12-12 (w2, goto clean-up): the gain-focus and lose-focus cases each end with their own `cFEStateNet::onWidgetEvent(widget, event); return;` and the default breaks to the call after the switch (was 92.24% with `goto other`; default with its own call 89.55%, default first 89.57%, a handled flag 87.95%, a plain `break` 90.35%). A null mpScreen returns.
- **Differs:** logic matches. Retail keeps `this` in s3 and the widget in s2 (we swap s3/s4 with the loop counter). In
  case 1 the "event_hl" branch jumps into the "course_hl" branch's GetHashValue32/getObjectByHashName/setVisible tail
  (a0 loaded in the delay slot), while in case 2 the two highlight hides stay separate; ours inlines the event_hl pair
  and merges case 2 differently (24 bytes short in total).
- **Tried:** a shared `const char* highlight` (88.7%, loads it through v0 and puts the shared tail after the loop),
  testing CourseList first with the loop in the if (71%), chained getObjectByHashName()->setVisible (82%).
  2026-12-10 (w2): separate locals for the shown and hidden objects, `if (mode != n) break;` in the lose-focus
  arms (no change). Retail does not cross-jump the lose-focus event_hl/course_hl tails, while ours does. DevvyDont
  keeps them apart only with fake vtable classes whose setVisible returns different types (not used).
- 2026-12-12 (w7, tail-merge lever): 94.76% -> 96.58% by ending the gain-focus case with `break` (to the shared cFEStateNet::onWidgetEvent call after the switch) instead of its own call and return; ours then keeps the gain-focus event_hl/course_hl arms apart as retail does. Left: ours places the shared call at the lose-focus arm, retail at the end. Lose-focus with `break` too: 90.35-93.11%. An explicit default call, or no default: no better.

- **2026-12-12 (w2, tail-merge screen):** ours cross-jumps the gain-focus EventList arm's last `setVisible(true)` into the CourseList arm's copy; retail keeps its own copy and branches to the base call. The event_hl call chained or through its own local (91.83%) doesn't keep it apart.
## ai/motion/railslidemotion: checkTerrainCollisions__16cRailslideMotion (98.51%)

- **Best:** 98.51% (`scripts/check_func.py ai/motion/railslidemotion checkTerrainCollisions__16cRailslideMotion`).
- **Differs:** same size, logic, calls and constants; only the stack slots of the stuck-rider block differ. When the
  front is not straight into the terrain, retail builds the slid direction with its temporaries at 0x3D0-0x400
  (Inorm*into at 0x3E0, front - that at 0x3D0, the normalised direction at 0x3F0); ours puts the named locals at
  0x3D0/0x3E0, and retail keeps the rider pointer in a register across both branches where we reload it.
- **Tried:** a single expression (97.80%), named along/normal/dir locals (98.12%), a local only in the first branch
  (98.28%), a ternary for the stuck velocity (95.47%). The PSP keeps getFront() in a const reference and copies
  Inorm*into into a named vector (kept here).




## fe/feridermanager: render__15cFERiderManager (95.68%)

- **Best:** 95.68% (`scripts/check_func.py fe/feridermanager render__15cFERiderManager`).
- **Differs:** same instructions and order; only the registers of the three graphics manager stores differ. Retail
  keeps 46 in v1, 47 in a2 and m_EffectTexMap[46] in a1; ours puts 46 in a1 and the texture in v1. The argument
  registers suggest an inlined setter taking the values as parameters. The PSP calls the out-of-line
  cGraphicsMan::setSpecularTextureId and setRimTextureId, which are out of line on the PS2 too.
- **Tried:** every order of the three stores (95.43% to 95.68%, the middle one 91.32%), the texture in a local, the
  constants in locals, no graphics manager local, getEffectTexMap, and a pointer loop over the riders (68.54%).

## object/spring: update__7cSpring (98.91%)

- **Best:** 98.91% (`scripts/check_func.py object/spring update__7cSpring`).
- **Differs:** same instructions and stack layout; in the integration loop (the third) retail schedules `i++` and the
  `&forces[i]` pointer step early (after the first temporary store and after the `forces[i-1] + forces[i+1]` sum),
  ours puts both after the second vdiv, which also shifts a v0/v1/a0 choice there.
- **Tried:** the velocity step as one expression (94.13%), a `dv` named for the full expression (96.14%), a named
  numerator plus a second `dv` (96.18%), `dv` declared before its assignment (98.35%), `dv = dv + ...` (98.38%), and
  `V += dv = dv / d` (same as best). Scalar-first `LSpring * (...)`/`(dt*LSpring) * (...)` forms and one counter per
  loop are needed for the other loops to match.

| lib/spch/spchevnt | `iSPCH_AddEvent` | 97.40% | equivalent | 2026-12-13: reading `gVoxEvents.a[slot]` before `gVoxEvents.b[slot]` fixes every register mismatch across the entire function (95.23% -> 97.40%, 720 vs 728 bytes). Only the 5-instruction join before `iSPCH_FindEventSlot` (`0x164`-`0x178`) remains: retail loads `src->level` in each arm's branch delay slot (jumping over `lw a1, 0x10(sp)` on the linked arm) where ours joins into `daddu v0, s2, zero; lhu a0, 0x4(v0)`. Tried: per-branch `iSPCH_FindEventSlot` calls (94.18%), `int`/`unsigned short level` locals (95.45%), `linked ? src->level : rec->level` (95.85%, +1 saved reg), `src = rec` initialized early (94.23%). |
| tagfile/tagfile | `_TagFileAddTagToMap` | 91.34% | equivalent | Same stores and result. Retail copies the entry pointer with a daddu and reloads _TagFileData after storing the value at +0xC; ours keeps it in a register. Tried: a pointer-typed value field (no change). 2026-12-06: the reload position is an alias rule: GCC 2.95 lets a struct-member store through a pointer skip a fixed-address scalar like `_TagFileData`, so retail's store at +0xC is not a member store. With `memcpy(&entry->checksum, value, 4)` or a cast (`*(int*)&entry->checksum`) the reload moves after the store as in retail, but the registers shift (67.8%). The `daddu a3, v0` copy at the join stays unexplained: a second variable copied after the `if` is removed by copy propagation; also tried an index variable and reassigning `entry` inside the `if` (78.8%) 2026-12-12 (opus-hard-2): checked against the retail asm for missing behaviour: none; every store, the dataEnd/offset chain and the returned offset match. 2026-12-13 (Fable D): matches with an `unsigned int offset` that first holds the new entry's address (cast back to the pointer) and later the data end, plus the value store written `*(int*)&entry->checksum = *value`. Not landed (manager): the cast store and the reused integer exist only to steer the scheduler and GCSE. The lead: retail treats the +0xC store as one that may alias _TagFileData (a plain int store, not a struct-member store), so the field or the entry type may be declared differently in the original. 2026-12-15: TagFileWriteStart and _TagFileValidateData identify the field at +0xC as the four-byte checksum. Ten variants using memcpy, separate table and end locals, entry increments, byte indexing or inline padded size calculation failed to improve the match. 2026-12-16 (manager): `entry` computed after the first-tag `if` (58.0%, 144 bytes, also with `tags[0]`), with `((int*)entry)[3]` for the checksum (56.8%), and that store alone (67.8%, the reload moves after the store as in retail but every register after the branch renames). |
| dirtysock/lobbyapi | `LobbyApiUpdate` | 99.38% | equivalent | Same instructions as retail (6300 bytes plus the trailing alignment nop). The only rows check_func flags are relocations: the string literals (our `[.sdata]+N` at the same addresses as retail's D_004A48xx, based at 0x4A4870) and two `lui s5, 0x4a` that retail leaves raw (a %hi shared by two paths) against our `%hi([.sdata])`. match_rules only pairs a raw lui with a named symbol, as for fe/ovstatenewrecord onGainTransition (#5189). DevvyDont port, first try |
| snd/cmn/ssysinit | `SNDSYSI_init__FPvii` | 97.4% | equivalent | Same install check, heap set-up, getopts/setopts, chan and banklist allocation, platform init with its failure path and srcchancfg3d table. Only the li 0x7F for Unknown175 is scheduled before the Unknown330 store instead of after it. Tried: every order of the four stores after SNDSYS_leavecritical, unsigned or volatile field types, a void* Unknown330, a local SNDGLOBALSTATE pointer (91.1%) |

## Attempts, 2026-12-06 (second round)

- `checkConnection__11cFEStateNetP8cUIState` (94.42%): only where the copy of `state` to a2 is scheduled. Tried a
  result local, clearing the parameter instead of returning 0, nested ifs, an early return, one hash local and a
  switch.
- `isBoxValid__10cWorldViewRC9tBoundBox` (93.21%): retail reloads the global hull index and loads the cache
  pointer in the call's delay slot. Dropping the `cache` local, nesting the two tests or indexing `mp_Section[0]`
  gives 90.06%.
- `setRankedSettings__22cFEStateChallengePopupb` (94.50%): also tried a list-box local, the test inverted, early
  returns and a reference to the count.

- `rigidImpact__10cRigidBodyRC8t4VectorT1ff` (object/rollermodifier, 98.08%, equivalent, first written 2026-12-06):
  in the friction block retail leaves `this` in a0 for the first applyImpulse call (ours copies it from s0 again)
  and uses v0, not v1, as the scratch of `vt / lv`. Tried: the impulse passed as a temporary (97.99%), the
  numerator computed before `t`, `f` and `vtn` declared and then assigned (96.72%, 98.15% with 4 extra bytes),
  const locals.
- `Collision__15cRollerModifierPC12tCollideInfoPC14tIntersectInfo` (object/rollermodifier, 88.83%, equivalent,
  first written 2026-12-06): retail takes the cRigidBody pointer (this + 0x30) into v1 at the top and sets a0/a1
  for setV early, uses a2 as the scratch of `/ 2.0f` and `* 10.0f`, and in the inlined setV stores P before V with
  a spare copy of P's value on the stack. Tried: a cRigidBody pointer or reference local, qualified calls, and
  five forms of setV (V first, a local for P declared or assigned, P from V).
- `TIMER_testtimeout` (realcore/system/cmn/timer, 71.67%, equivalent, first written 2026-12-06): "has the timeout 2026-12-08: `(int)(...) > -1`, an int delta local and `-1 < delta` all fold to the same nor/srl. |
  ended". Retail loads -1 into a1 and does `slt v0, a1, tick - end`; ours folds every form to `nor` / `srl 31`
  (`>= 0`, `> -1`) or to `slti v0, end - tick, 1` (`end - tick <= 0`, 80.42% but 4 bytes short).
- `STREAM_taphandle` (realcore/file/cmn/stream, 85.00%, equivalent, first written 2026-12-06): retail branches 2026-12-08: retail falls through to `v0 = 0; b exit` for taps < tapnum. No change from: nested ifs, an early return, `>=` ternary, inverted early returns (all 85.0%); a result or tap local gives 108 bytes. |
  with `beqz` to the pointer calculation and falls into `b end; v0 = 0`; ours uses `bnezl` and is 4 bytes
  shorter. Tried: early returns, a result local (75.83%), and a `?:` return.
- `TIMER_testtimeout` (realcore/system/cmn/timer, 71.67%, equivalent, first written 2026-12-06): "has the timeout 2026-12-08: `(int)(...) > -1`, an int delta local and `-1 < delta` all fold to the same nor/srl. |
  ended". Retail loads -1 into a1 and does `slt v0, a1, tick - end`; ours folds every form to `nor` / `srl 31`
  (`>= 0`, `> -1`) or to `slti v0, end - tick, 1` (`end - tick <= 0`, 80.42% but 4 bytes short).
- `__11cControlleriii14eSOUNDDEF_MODE` (sound/controller, 99.81%, equivalent, first written 2026-12-07): the code
  is the same; only three vtable symbols differ. Retail stores the base classes' own `_vt$9cCrowdSys`,
  `_vt$9cMusicSys` and `_vt$10cSpeechSys`, ours emits and stores `_vt$11cController`, `$9cMusicSys` and
  `$10cSpeechSys`. Same cause as cMidiSys reusing `_vt$8cBankSys` (docs/notes/ssxaudio_layout.md): the compiler
  reuses a base's vtable when the derived class changes nothing in it, and our class declarations don't yet give
  that.
  and size; retail keeps the entry's instance, stop flag, mesh and the loop counter in s4, s5, s6, s7, ours in
  s6, s4, s7, s5. Tried: the counter as `for (i = 0; i < count; i++)` (best), counting down (98.62%),
  `while (count-- > 0)`, stepping by 5 over Used(), and the five locals declared before the loop.

## online/lobbyman: BuddyMan::onReceiveMessage (98.52%)

- **Symbol:** `onReceiveMessage__8BuddyManP12BuddyApiMsgT`
- **Best:** 98.52%; same behaviour, same instructions apart from two registers.
- **Differs:** the high halves of the "NetEvent" tag and of gStlBlockTag are kept in s6 and s5 in retail, s5 and
  s6 in ours.
- **Tried:** the message-dropping loop inline in the function (84%) and as an inline helper with `break` (89.6%)
  or `return` (98.5%, the form kept); an early return for a blocked sender; a signed loop index; the event
  type local before or after the lobby pointer.

## online/lobbyman: LobbyMan::onauthentication (96.10%)

- **Symbol:** `onauthentication__8LobbyManP12LobbyApiMsgT`
- **Best:** 96.10%; same behaviour, same size (1152 bytes).
- **Differs:** register allocation of the addresses computed before the persona loop. Retail keeps
  `&Unknown48` in fp and spills the SPAM buffer's address to the stack; ours keeps the buffer's address in fp
  and spills `&Unknown48`, which shifts the three stack slots after it. Retail also sets up
  CheatCalcResponse's length argument before its text argument, and uses v0 where ours uses v1 for the 1 stored in
  Unknown18.
- **Tried:** the strlen result in a local, a 3-byte and a 16-byte SPAM buffer.

## online/lobbyman: LobbyMan::getRankCount (94.50%)

- **Symbol:** `getRankCount__8LobbyMan`. Same behaviour: 0 with no connection or no current rank list, else
  DispListCount of Unknown1EC[UnknownF8].
- **Differs:** with the not-connected test in an inline (LobbyMan::getCurrentRankList) the branch shape matches
  (`bnezl` over a `b`); only the zero set in that branch's delay slot differs: retail clears v0 (the result),
  ours a0 (the inline's list).
- **Tried (12):** if/return for both tests; a ternary on the list; two early returns reading the array twice; a
  local list pointer with a ternary; a count local; if/else forms; an inline count helper; the inline plus the
  outer test; the whole body as an inline (64-77%).

## render/bxps2ds: tUnknownGSPacket::setTest (92.79%)

- **Symbol:** `setTest__9cGSPacketiiii`. Same behaviour: TEST_1/2 = 1 | atst<<1 | aref<<4 |
  1<<12 | 1<<16 | ztst<<17, with atst 2, 6 or 1 and ztst 3, 2 or 1 from the two mode arguments.
- **Differs:** only the depth-test selection: retail branches (`beqzl a1` setting 3) where ours uses `movz`.
- **Tried (3):** switch with default; `case 2: default:`; an int initialised to 1 with cases 0, 1 and an empty
  case 2 (the current, closest version).

| lib/spch/spchpick | `iSPCH_ChooseSentence` | 74.30% | equivalent | Same logic and calls, 44 bytes short. Retail keeps the sentence count on the stack (frame 0x280; ours 0x270 with it in s7), keeps the flag t4 = 1 and tests it before the loop (ours folds it away), builds the context match flags with movz (ours sltu), and has the loop's hoisted rec+0xC and &q spilled. Tried: do/while, for and while(1) loops, flag forms for the two switch cases, an inline chance roll, an inline context-mask helper, the context pointer as a macro and as an inline. 2026-12-12 (opus-hard-2): read end to end against the retail asm for missing behaviour: none; the calls and their arguments, the repeat test, the filter mode, the context-mask switch, the roll and the choice-entry clears match; the t4 flag is a constant 1 either way. 2026-12-12 (opus-hard-1, bitfield/count screen): ours has one more or: it computes bits | bit twice and selects with movn, where retail sets match from a register holding 1 (movz), branches on it and ors once in place (bits |= bit). Tried: match = ok (73.39%), match = hasContext (69.26%), ok cleared on n <= 0 in place of the goto so it stays a variable (73.46%), with match = ok too (74.18%). |
| lib/spch/spchpick | `iSPCH_ChooseSamples` | 94.89% | equivalent | Same logic and calls, 8 bytes long. Registers only for the most part: retail keeps q in s2 and the row pointer in s1 (ours swaps them), and puts the next-row pointer at 0x1C and s + 0xC at 0x20 (ours swaps them). Tried: declaration orders, a rows local against s->rows, pointer step in the for header, mask constants (~3 and 0xFFFFFFFC), one and two copies of the post helper. |
| lib/spch/spchpick | `iSPCH_ChooseSamples` | 94.89% | equivalent | Same logic and calls, 8 bytes long. Registers only for the most part: retail keeps q in s2 and the row pointer in s1 (ours swaps them), and puts the next-row pointer at 0x1C and s + 0xC at 0x20 (ours swaps them). Tried: declaration orders, a rows local against s->rows, pointer step in the for header, mask constants (~3 and 0xFFFFFFFC), one and two copies of the post helper. 2026-12-12 (w7): no missing code. A multiset compare of calls, loads, stores, immediates and arithmetic matches retail. |
| snd/cmn/slib | `iSNDcalcvol__Fi` | 99.81% | equivalent | Two instructions: retail converts the volume table index through ft2 (`cvt.w.s`/`mfc1`), ours through fv1. Tried: an index or scaled local, operand order, a table pointer local, explicit pointer arithmetic 2026-12-12 (opus-hard-1): the table read through the PSP type (SCALINGTABLE::xlate), an explicit float cast, table and volume locals, 127.0f * vol: no change (the index conversion register only). 2026-12-16: Ten tests with the PSP SNDI_ftoifast helper, reference or value parameter, named index, scaled volume, master and scale locals, and wide conversion. A direct int conversion inside the helper keeps all 216 bytes except the scratch register used by cvt.w.s and mfc1. |
| render/ps2bezierman | `DrawSpecularPass__13cPS2BezierManPC17tBezierCacheEntryPC12tPatchRecordiPCiPC11tPatchEntryRPUl` | 99.64% | equivalent | Same instructions and order; only register numbers differ: the unpack tag, the 0x20000000 constant and the Unknown360 address, and the temporaries of the inlined defer-packet add (as in DrawProjTexPasses). Tried: the vif pointer computed before p[18] (98.64%; inline in p[19] 96.16%, after p[19] 97.60%), `entry->Flag * 8 + vif` (98.69%, other address forms 98.64%), constant-first tag operands, a matrix pointer local, and five forms of the defer add (no local for Unknown69CC0 96.13%, separate NumPackets++ 97.39%, the rest no change). 2026-12-10 (w6, was 98.69%): the defer add as a shared queueDeferPacket inline; only the 0x20000000 tag and Unknown360 address registers are left (DevvyDont pins a register there). Also: Same instructions and order; only register numbers differ: the unpack tag, the 0x20000000 constant and the Unknown360 address, and the temporaries of the inlined defer-packet add (as in func_0038D448). Tried: the vif pointer computed before p[18] (98.64%; inline in p[19] 96.16%, after p[19] 97.60%), `entry->Flag * 8 + vif` (98.69%, other address forms 98.64%), constant-first tag operands, a matrix pointer local, and five forms of the defer add (no local for Unknown69CC0 96.13%, separate NumPackets++ 97.39%, the rest no change). 2026-12-10 (w6, was 98.69%): the defer add as a shared queueDeferPacket inline; only the 0x20000000 tag and Unknown360 address registers are left (DevvyDont pins a register there). Also: Same instructions and order; only register numbers differ: the unpack tag, the 0x20000000 constant and the Unknown360 address, and the temporaries of the inlined defer-packet add (as in DrawProjTexPasses). Tried: the vif pointer computed before p[18] (98.64%; inline in p[19] 96.16%, after p[19] 97.60%), `entry->Flag * 8 + vif` (98.69%, other address forms 98.64%), constant-first tag operands, a matrix pointer local, and five forms of the defer add (no local for Unknown69CC0 96.13%, separate NumPackets++ 97.39%, the rest no change). 2026-12-12 (w2): DevvyDont's //100% body is a FAKEMATCH (an FM_REG("$8") pin on the 0x20000000 GIF tag constant); its plain form is 99.81%. Not ported. 2026-12-16: Replaced raw texture, blend and clamp writes with the existing setters at the same score. Ten tests including earlier tag locals, a matrix reference, store ordering and cached program indexing did not improve register allocation. |
| render/ps2bezierman | `QueuePatches__13cPS2BezierManiiPC11tPatchEntryRPUl` | 98.61% | equivalent | Same instructions. Left: register numbers around the DMA call tag, the texture stores and the program table load (retail loads D_0044B9D0[level] between the p[3] and p[4] stores), and the known register numbering of the inlined defer-packet add (see the LockFrameToTexture section). Found: the toggle tests need the disabled case first (bnezl, 93.59% → 95.79%); 0x80000 is clamp mode 2 and 0x100000 mode 1, in that case order; the call tag must be a local computed before the texture stores (97.40%). Tried: the table local before p[4] (97.35%), or with the call tag (88.49%), or right after the texture stores (92.75%). Also: Same instructions. Left: register numbers around the DMA call tag, the texture stores and the program table load (retail loads D_0044B9D0[level] between the p[3] and p[4] stores), and the known register numbering of the inlined defer-packet add (see the LockFrameToTexture section). Found: the toggle tests need the disabled case first (bnezl, 93.59% → 95.79%); 0x80000 is clamp mode 2 and 0x100000 mode 1, in that case order; the call tag must be a local computed before the texture stores (97.40%). Tried: the table local before p[4] (97.35%), or with the call tag (88.49%), or right after the texture stores (92.75%). 2026-12-12 (w2, DevvyDont //100% body): 98.25 -> 98.61% with the VU program row read after p[3]'s store, as DevvyDont orders it. Left: v0/v1 swapped between the draw-state pointer and the 0x5000 of the DMA call tag. Tried on top: p[2] before p[1], texture locals, the call tag built after the first texture store, an explicit UL constant, the buffer address as an unsigned int local (98.61 each); the call tag written straight into p[0] (96.60); the program word by byte offset (98.25). Also (member-local lead): the texture ids stored straight into m_pCurrentDrawState instead of through SetTexture's texid pointer (97.19; through int locals 98.61). |
| render/ps2bezierman | `DrawPatches__13cPS2BezierMan` | 97.18% | equivalent | Same instructions, size 4636 vs 4640 (one loop alignment nop). Left: the float registers (retail gives the constants 1/(2 pi), 1.0 and 2 pi f20-f22 and the angles f23-f25; ours the other way round), the spill slots of `unknown` and the defer manager + 0x68000 base swapped (0x23C/0x238), the cDetailSystem sparkle loads for Unknown430 scheduled before the Unknown420 store instead of after, and register numbers in the second defer entry add. Found: the A and B matrices are the 16-float column-order t4Matrix constructor, declared A then B in an inner block, then `rotation = b * a` and `Unknown360 = rotation * D_005049C0` as two statements (stack slots match, 89.74% → 91.19%); the cache loops reload Unknown0C and read entry->Patch into a local before the test (91.14%); the texture key is read before the SetTexture calls (93.84%); the defer entry find-or-add returns early when Find hits and fills a new entry through its own local (96.01%); the queued loop reads the program table and Flag into locals before p[4] (96.42%). Tried: Unknown430 after the draw state setters (91.34%) or before Unknown420 (no change); Unknown420 through a pointer (no change); `unknown` read after mViewIndex (94.78%), after the camera position (94.22%) or in the queued block (91.51%); the wrap helper assigning its result to its parameter (no change). 2026-12-12 (opus-hard-2): the angles as DevvyDont writes them (each variable holds the raw product, then `frac(angle * 1/2pi) * 2pi` back into it) give retail's float registers for both angle blocks: 97.18%. Left: the deferMan/unknown spill slots swapped, the v0/v1 order of the rotation product's two matrix addresses, and the sparkle-size loads, which ours schedules above the colour store; storing the colour first, or the sizes through float pointers (DevvyDont), changes nothing. 2026-12-12 (w2, DevvyDont's form): the wrap as a separate frac inline `x - (float)(int)x` or one expression, and the angle products computed into locals before wrapping (both angle pairs, either declaration order): all 96.42. DevvyDont's body copies the shine/sparkle matrices through a volatile helper (Mat4CopySetReorderVolatile), so it is not portable as is. |

## Precedent: file-local matching helpers (ruling of 2026-12-07, worker bulletin 388)

cRider::RenderShadow (task 1327, 99.55%) matches only when each foot's skeleton matrix comes through an inline that
returns it by reference; indexing `getSkelMatrices()[i]` directly puts the multiply first. The PSP's cAnimModel has
no such accessor. Ruling: a `static inline` helper local to the `.cpp` (never in a header, never a new class member)
with a descriptive name and a one-line comment saying it has no PSP counterpart is allowed, like the `Unk*` helpers
in lib/spch, but only when it reaches MATCH. Functions that already match without it aren't rewritten to use it.
- `SNDI_precalcaztospkrvol__Fv` (snd/cmn/satospkr, 72.86%, equivalent, first written 2026-12-07): 4 bytes longer. 2026-12-16 (manager): `half += value; return (int)half;` in the rounding helper puts the sum in half's register as retail does (`add.s fv1, fv1, fv0`), 72.80%; what stays different is reorg filling the bc1f slot with an annulled copy of the add (retail leaves a nop), the cvt.w.s scratch (retail f4, see MIX_setlowpass), and the store address computed before the conversion. The outputchannels == 1 store is also placed differently (retail jumps to a shared tail). 2026-12-12 (opus-hard-2): read end to end against the retail asm for missing behaviour: none; the clears, the three equalpower cases, their arguments and table stores, and the no-break speaker loop match.
  Same calls and table writes; the rounding's result register, the order the loop's addresses and `az + 1` are
  formed and the registers after them differ. Tried: forms of the inlined `SNDI_ftoiround`, a channel-count local,
  `continue` for the one-channel case, the position of the `angle` assignment, a reassigned `turn` local (needed
  for retail's `subu`).
  2026-12-12 (opus-hard-1, tail-merge screen): retail shares the one-channel 0x7F store with the first gain store (value in v1, row pointer loaded after it); ours computes the value after loading the pointer, so no merge. Value locals (int, unsigned char) and a row-pointer local per store: no change (72.86%).
| snd/cmn/sst | `SNDSTRMI_parsedata` | 98.86% | equivalent | 2026-12-13: was 95.33%. The per-channel swap is two arms that each store the sample pointer (`if (swap) { value = offsets[i]; swap; psamples[i] = samples + result; } else psamples[i] = samples + offsets[i];`), with one `result` shared by both swaps; that gives retail's stack slots (0x30/0x34/0x38) and loop registers. Left: the first sample pointer is in a0 in retail and v0 in ours, so the 0x7FFFFFFF mask is in a2 instead of a0. In ours the pointer is block-local (r212, live 3 insns) and takes v0; retail's got a0, so v0 and v1 were both taken over its life. Tried: the pointer read before the frame-count test (97.20%, the store moves up), a `- 1` tail pointer, a char* local, int casts, storing `words` (all 98.86%), the handle read first (90.42%), a frames local (93.46%), continuation first (87.88%). Not in the PSP debug build (different sound library). 2026-12-16: Ten tests with positive or negative frame branches, a sample reference, pointer arithmetic, and frame, handle or continuation locals. The positive branch shortened the function to 464 bytes. Other forms retained the register differences. |
  2026-12-12 (w7): no missing code. A multiset compare of calls, loads, stores, immediates and arithmetic matches retail.
| fe/festatemainmenu | `onWidgetEvent__16cFEStateMainMenuP8cUIThingUi` | 98.53% | equivalent | Same code. Only the second half of the popup vtable address load is scheduled two instructions later. Tried: the multi-mode member set in or after the constructor, setters, a constructor argument, a stack local, and store orders. 2026-12-11 (w2): the state stack fetched before the mCtrlBits store, an int bits local, an int or char cast on the shift, mMultiMode stored again after, the store through a cUIState*, setAllCtrlBits (all 98.53), an engine local for the constructor (95.91). No gain. The current build is 98.53%. 2026-12-12 (w2): the bits from mCurrentCtrl (98.25), masked `& 0xFF` or `1U <<` (98.53 each). 2026-12-16: Ten tests with getCurrentCtrl, base or derived pointers, constructor initializer lists, an explicit controller or stack local, and setAllCtrlBits. The signed char setter generated an extra shift. Kept the controller getter and direct mask store. |
| wscript/wscriptman | `__11cWScriptMan` | not kept | blocked | `cWScriptMan() { TheWScriptMan = this; World = cWorld::m_pTheWorld; MEM_fill(GlobalTables, 0, sizeof(GlobalTables)); init(); }` matches only when the default `tResourceID()` stores 0xFFFFFFFF (as the PSP build's does: MissionHeightInstId and each pool's InstIds[64] are set to -1) and cCollectPool gets `cCollectPool() { init(); }`. Giving tResourceID that constructor cost 14 other matching functions, so both were reverted. A fix needs the 14 users rewritten so they don't default-construct a tResourceID they then overwrite. |
| dirtysock/tags | `TagFieldSetString` | 96.14% | equivalent | Testing and copying `*src` directly (no `c` local) took it from 93.0%. Left: retail loads 0x25 into two registers (one for the '%' compare, one for the '%' store) where ours shares one, which shifts the constant registers by one. Tried: int, char and unsigned int `c` locals, an explicit unsigned range test, a c = *src copy inside the loop. 2026-12-12 (manager, 6 tries): a switch over '=', '"', ':', '%' after the range test, with continue (86.43%) or an escape flag (83.77%); `(char)0x25`, a separate end++, `'%' == *src` (96.14%); indexed end[0..2] stores (90.22%). 2026-12-12 (opus-hard-1): end[0..2] stores with one end += 3 (90.22%), the % store as 0x25 (no change). 2026-12-12 (w7): no missing code. A multiset compare of calls, loads, stores, immediates and arithmetic matches retail. 2026-12-13 (Fable D): cause found in the -dL dump: ours prints "Insn 159: regno 153 ... move-insn matches 150", i.e. loop.c combine_movables merges the QImode 37 of the store into the SImode 37 of the compare (allowed when the earlier movable is as wide or wider, both set once, the later one not live outside the loop); retail kept them apart. A store of any other constant gives retail's exact layout (diff of one immediate). Tried without effect: unsigned char* end, the condition negated, continue forms, a while loop, a char local set to '%' at the loop top or in the arm (it is an SImode pseudo and cse merges it with the compare). A local set in the for-init or at function scope gives two registers but a different one (t1) loaded before the loop guard; a separate `else if (*src == '%')` arm with the same three stores gives two registers but a different block layout. Open: what makes the store's constant unmatchable (live outside the loop, wider than SImode, or scanned before the compare). 2026-12-16: Ten tests with a literal string element, widened or signed comparisons, escape locals of different widths, a subtract-and-test and a separate pointer increment. GCC still merges the percent constants, or changes the comparison code. |
| fe/festatenetcreate | `onWidgetPair__17cFEStateLobbyMenuP7cUIPairUi` | 22.68% | equivalent | 2026-12-08: returns 0x101 on every path; for event 0 it walks the four channel pairs and on a match reads the list box's mNumEntries (0x318) without using it. Retail keeps that dead load and walks both arrays with pointers; ours drops the load. Tried: unused local, empty if on the count, break-then-return; 2026-12-10 (w2): `if (count) return 0x101;` before the return, `> 0`, `== 0` and an int local (all drop to 0% from the layout), a ternary, a switch on the count, a result variable (1.18%), a switch on the event (22.18%). No PSP copy. 2026-12-12 (w2): DevvyDont's //100% body gets retail's dead mNumEntries read with a volatile load plus FM_BARRIER (fakematch.h), which the port rules exclude. Not ported. 2026-12-15: Kept the inline getNumEntries() call. In ten variants, break versus return on the count retained the load but introduced extra branches or loop peeling. Explicit parallel pointers and a switch on event did not improve the score. |
| fe/messagecenter | `initMessageCategories__Fv` | 98.68% | equivalent | Same stores and the same first-item loop. 2026-12-09: one `int n` reassigned before each run of equal counts (`n = 6; D[1].Count = n; ...`) gives retail's reload of v1 per run (95.5%), and `D[0].FirstItem = 0` just before the loop puts that store last (97.9%). What still differs is the store order inside the runs: ours puts each run's last store first. Tried for that: a block-scoped variable per run (72.2%), chained assignments (72.1%), an unsigned variable, reversed and rotated store orders (97.8-98.1%), and Count[0] = 0 moved to the end (93.2%). Before: literal constants all went into separate registers at the top (72.06%). 2026-12-12 (w2): 97.90 -> 98.68% with the stores in DevvyDont's order (each run's first entry last; the zero and one tails interleaved; FirstItem[0] among the ones), without its FM_OPAQUE padding. Left: retail issues [52]'s store after [46]'s (DevvyDont delays the ones with five FM_OPAQUE); ours right after the `n = 1`. Tried on top: `n = 1` before [41] (98.68), [52] written after [46] (97.84) or right after `n = 1` (97.84). 2026-12-13 (manager, scheduler dump): the order is decided by the first scheduling pass. Zero stores have the lowest priority and only fill the cycle after each `n = K`; among the stores of one run the pass prefers the one where `n` dies (register-pressure rule), which is why the last-written store of a run comes out first. Retail's order is plain source order in every run, with no store pulled forward. Writing the ones run in retail's order ([52], [47], [53], [48] ... [60]) gives retail's sequence except that the last store ([60], where `n` dies) is pulled to the front (97.84%). So in retail `n` does not die at the last store of a run. Tried for that: the loop index started from `n` (`int i = n`, same 97.84%), the loop run on `n` itself (92.10%, n becomes the counter), `unsigned i = n` (95.15%). With the first scheduling pass off and natural ascending source the runs come out in retail's order, so the missing piece is whatever keeps the count variable live past its last store. Another ten variants using an inline count setter, local pointer or entry reference, a base at category 41, and natural or retail order reached at most 97.90%. The first store of one still precedes five zero stores in the retained version. |
| inline/ovstatehud_21CBA0 | `renderBigRadio__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefb` | 99.67% | equivalent | The big radio box (no DevvyDont body; the PSP draws it inside onRender2D). Same size, calls, constants, frame and slots. Left: two addiu in the loop setup are swapped (retail sets the widths array base before &mpGenTexElem[20]), plus the trailing alignment nop. Tried: the widths array declared before or after the vertex array (88%), a texture pointer loop (99.40%), the texture fetched after the x1 sum (99.59%), forms of the (1 - frame)^2 factor. Its second .lit4 float (14.00235653, 0x49DDE8) sits in the luno/lunovar lit4 split, so that split starts 4 bytes too early. 2026-12-12 (opus-hard-2, 8 tries): a `&mpGenTexElem[20]` pointer local declared before the vertex array, after it or before the corner (99.02-99.05%), pointer walks for widths and textures in both orders (98.92%), the width read into a local first (99.63%), `mpGenTexElem[i + 20]` (99.67%), widths assigned one by one (96.35%). 2026-12-15: Ten tests. With n = 336 and S = 169 the texture base hashes to 12 and the widths base to 27. A line reference (320), text pointer (328) or zero-initialized middle width assigned later (332) changed the generated code. Corner construction, chained vertex colours and recomputing bottom kept n = 336. |
| fe/ovstatehud | `onUpdate__13cOVStateHUD1P` | 99.70% | equivalent | The 1P HUD per-frame update, written from retail with the PSP members. 2026-12-12 (Fable RTL study): 98.23 -> 99.70 via a zero-initialised lineHeight (the shared 0.0 in fs0), a chained header-height store, the song-index store after the loop, two t2Vector(1,1) temporaries, if/++ in the timer and a split artist line. Left: the textSmartLimit destination is formed as this + (n*0x68 + 0x19c) where retail has (n*0x68 + this) + 0x19c; and retail copies `countDown = false` from the zero register of eventSet (daddu s2, s5, zero) where ours uses zero (countDown = eventSet and an int eventSet changed nothing). Five text destinations via a first-character address, pointer arithmetic, cast, line pointer or reference gave the same addition order. Initialising countDown earlier or as a bool changed other registers. |
| fe/ovstatehud | `onRender2D__13cOVStateHUD1P` | 94.06% | equivalent | First written 2026-12-10 (rough port, to refine): from the retail logic with the PSP build's onRender2D for structure and names (no DevvyDont body). Every retail call is in place in retail order. 2026-12-13/14: raised from 84.69% to 93.73% (19668 vs 19712 bytes, matching retail's `-0x470` stack frame) by initializing `shadow` before `one`, moving `int glowLayer = defs[5].layer - 1;` before `bool glowing = info->uberGlowFrame >= 0.0f;` and scoping the uber globe block before `tARGB colour; tRect rect;`, flipping `if (colourPtr != 0)` with `defs[15].layer`, writing `kHFX_LosePoints` interpolation with `t2Vector` operators `(toAt - fromAt) * t2 + fromAt` / `(toScale - fromScale) * t + fromScale` and inline `t2Vector(width, 0.0f)`, ordering `at, pos, size, scale` in `kHFX_SplitTime`/`kHFX_SplitPoints`/`kHFX_PotentialBonusPoints` (scaling `elemScale` before `size`), calling `renderBitmap(mpGenTexElem[10..13], at, size, one, iconColour)` directly in `case 3/2/1/0:` of both combo-icon switches (reusing `one` instead of a duplicate `iconScale` and letting GCC tail-merge the 4 calls in order 3,2,1,0 without `if (texture)`), passing `i | 2` / `static_cast<signed char>(i | 2)` directly instead of an `int reflect` local, replacing 14 constant-index `const tHUDDef* def = &defs[K];` locals with direct `defs[K].` accesses (eliminating `s2 = &defs[K]` live across calls, +1.53% alone), changing `signed char letter = 0;` to `int letter = 0;` and swapping `bkgdScale.x *= grow; bkgdScale.y *= grow;` in `kHFX_BuildUber`, sharing `char buf[32]` and `if/else` for `alignX`, reusing `buf` in `kHFX_EarnComboPoints`, flipping `kHFX_TrickMultiplier` (`char buf[16]` + `if (t < 1.0f)`), `kHFX_SplitPoints` (`char buf[32]` before `colour` + `if (points >= 0)`), rewriting `kHFX_BuildUber` as a clean `for (signed char k = 0; k < data; k++)` loop with `if (t < lo) break;` (no `bool more`), fixing `kHFX_AirUber` (`if (uberSpinFrame < 0.0f) break;` + `bkgdScale = one`), moving `char lines[5][50]` after `size/pos/scale` in mission tricks, computing `diff` before `colour`, and precomputing `hours/mins/secs` before `renderTime` in `kHFX_SplitTime` and the end-of-race timer. Left: register allocation and instruction scheduling in the remaining HUD-FX cases (largest diff run is 23 lines in boost-bar `tARGB` copies), and retail sharing one `renderBar` call between `PotentialPower` and `CurrentPower`. **2026-12-16 audit (verdict: equivalent):** compared against the retail asm call by call (every direct call, its constant and symbol arguments, field offsets and literal-pool reads, per stretch between calls). One behaviour fix: the opponent point difference value (`kHUD_OppScorePointDiffValue`) is drawn with the same `&colour` as its title (retail passes the stack tARGB as the colour argument; ours passed 0), 93.73% -> 93.81%. Then `int seconds = (unpause - 1) / 60 + 1;` computed before the frame maths, as retail does (94.06%), and `(part != 0) + ticks / 60` in retail's operand order (no change). Where the 44 bytes went: it is not missing code. Ours is now 19540 bytes against 19712; the size differences come from tail merging (cross-jumping) and allocation: retail shares one renderBar call between PotentialPower and CurrentPower (a merged tail of 4 insns) where ours has two, while ours merges the "%dX Combo" sprintf/renderText/setShadowOffset tail with an identical one elsewhere where retail keeps two copies; retail spills more (stack t2Vector temporaries sit at different slots, pos/size/scale rotated 0x60/0x70/0x80). Other instruction-level differences, all the same behaviour: retail compares `numViews < 2` signed (`slti`; ours `sltiu` on the unsigned m_uiNumView; an `int` numViews or a cast gives retail's `slti` but 93.95%); the eHUDDef event switch (cases 8, 0x3A, 0x50 = kHUD_CountGo, kHUD_MissionSuccessText, kHUD_Num) has no `> 0x50` test in retail, ours emits one (switching on the eHUDDef type removes it but loses the cost-table case order, 94.04%); the `&defs[number + kHUD_CountGo]` address uses madd in retail. |
| dirtysock/rpc-e | `RpcElapsed` | 97.24% | equivalent | Same instructions. Left: the discarded read-back of the count after the mfc0 goes to v1 in retail and v0 in ours. Found: the state pointer is volatile and the three snapshots are volatile locals. Tried: a bare read statement, assigning it to uNow or uTotal, a comma expression in the loop condition, a non-volatile or memory-clobbering mfc0, and swapping the compare operands. |
| fe/ovstateeventresults | `onGainTransition__24cOVState_FINAL_STANDINGSb` | 98.89% | equivalent | Same size; one spot differs. Retail sets up the "%d" format (the shared .sdata D_004A2138) before the score buffer address for the points sprintf; ours does it the other way round and keeps the uiFinalScores base in a1, not a2. Tried the points as an unsigned or int local, inline, and through a char pointer. The points, winner and option texts share one union buffer, which makes the stack frame match. 2026-12-12 (w2): it measures 98.89% on today's main (this row said 99.29%); the same spot, the points sprintf's format/buffer order. Tried: the shared .sdata "%d" through `extern char D_004A2138[]` as ovstatehud does (98.89, no change); DevvyDont's body has the same time local and order as ours. A format pointer at five sites from heat setup through the points call gave 98.47 to 98.89%. A separate 0x70 score buffer at five scopes from outside the loop through the call gave 97.57% and added eight bytes. Retained the shared buffer. |
| camera/camera | `avoidGround__7cCamera` | 95.58% | equivalent | Same logic, same size (1896 bytes) and frame. Three logic bugs fixed in the 2026-12-10 rework, all in the DevvyDont body too: the slope ratio divides by the sqrt of the summed squares (retail sqrt.s at 0x144), the side offset flips to -1 when the normal faces the side vector (it was inverted), and the 0.5 split and depth use the terrainIntersect hit fraction, not LastGroundMove. Remaining differences are register allocation in the setup block: retail keeps 1.0 in fs3 and 0.5 in fs4 (ours swaps them), loads LastGroundMove after the ratio division, and adds the raised position before the max.s/div.s. Tried: every order of the distance, ratio, raised-position and scalar statements, literal 0.0f/1.0f in place of the lowest/one locals, a normZ local, += for the move, and both orders of the sum of squares. 2026-12-12 (opus-hard-1): a half = 0.5f local for the line fraction and the overlap test, declared after or before one, or with 1.0f as a literal (all 93.67%). |
| intersect/worldinttypes | `IsPatchInt__19cWorldIntersectTypePC12tPatchRecordP10tAIFwdDiffR8t4VectorT3RfR8t2VectorP8tIntHint` | 98.45% | equivalent | Same logic; 2580 bytes against 2584. 2026-12-10, from the DevvyDont body: one `cell` local set per precision (no separate base pointer), the hinted cell taken from the mLowInfo/mInfo 2D arrays with its own row step, the four corner pointers set once per row and stepped together with the cell, the overlap test as an if around the triangles, the hint stored mPatch first, and each triangle normal through CellTriNormal (built on first use, returned by reference). Remaining: register naming (retail keeps this in s3, diff in s1, the cell in s0 and hint in s6; ours uses s0, s2, s1, s4), and for the second triangle retail forms &mNorm1 after the not-built test where ours forms it before (bc1fl/bc1tl swap). Tried: the normal reference declared after an inline build (95.67%), a member-pointer helper (95.67%), a reference without the helper (96.80%). The u/v constants are as before; the reject threshold 0.8 is confirmed. 2026-12-12 (w7): declaration order doesn't move the registers: cell first, i/j or v00 at function scope, uvScale/uvOffset first, a hint copy (all 97.51%). 2026-12-12 (w2, opus-hard-1's load/store screen): retail stores the triangle normal straight into the cell (`sqc2 vf5, 0x10(cell)`), so TriangleNormal's asm now takes the normal as an `"=m"(*out)` operand instead of a pointer register, and CellTriNormal is void with the members used directly (no reference locals). That removes ours' extra word store (a copy of hint->Clear() in a branch-likely delay slot) and the two missing float loads; the non-stack loads, stores and calls now match retail's. Left: the saved registers are permuted (this/diff/hint in s3/s1/s6 against ours s1/s2/s5). 97.51 -> 98.45. |
| decoder/ps2/rcmp_ps2_sony_codec | `CreateFrame__23PS2_SONY_CODEC_INTERNALUiUi` | 93.75% | equivalent | Same allocation, constructor call and head insert into the free list. Finding: retail's caller passes only width and height to `__Q24RCMP12Ps2SonyFrameUiUiPQ24RCMP12PspSonyCodec` (the codec argument is never set; a3 is whatever the allocation call left), which an `__asm__` label on a two-parameter declaration reproduced exactly (MATCH, reverted: no asm labels in game source). Honest three-argument form costs one extra move (a3 = this), 148 vs 144 bytes. Tried: this, 0, an uninitialised local (worse, 68.75%) as the codec argument. |
| fe/ovstatehud | `Render__16cBXLoadIndicator` | 83.97% | partial | Same flow (viewport, view and draw state pushed; default draw state with depth test 2, alpha test 0, ref 0x14, blend 5; identity view; window and 640x480 orthographic; font colour 1,1,1,0, scale 0.7, shadow colour and the (3,3)/(2,2) shadow offsets; text right-aligned at x=620-width, y=445-charHeight*0.35; spinner sprite sized by the pulse |anim-1|*18 with effect texture 70; pops). 1240 bytes against 1248. Remaining: retail keeps 1.0, 0 and 445 in saved float registers (fs0-fs3, mine allocates fs0-fs4 and loads 445 late) with a 0xB0 frame (mine 0xC0), and reads mpFont/this one register earlier. The shadow offset statics are a plain float pair (a class with a constructor adds a guard). The EffectTexMap index (70, from gfx+0x1068) and the pulse-size constants 18 and 17 are from the asm. Tried: cached gfx/font pointers, x/y statement order, the viewport window call as one expression (best).
| snd/mix/smixlowp | `MIX_setlowpass` | 90.41% | equivalent | Same logic (create/free the 0x28-byte filter on a voice, cutoff times the output rate rounded half away from zero, shifted by 7, with the 0x100 and rate<<8 values). Retail loads 0.5f once before the sign test and replaces it with -0.5f on the negative path; ours loads the constant on both paths and branches around the second (288 vs 296 bytes). Tried: if/else rounding, a ternary, a round variable declared early or late, ternary on the sum, statement orders (12 forms). 2026-12-11 (h2): `half = 0.5f` set before the rate is read, then `if (scaled < 0) half = -0.5f; half += scaled;` gives retail's branch (0.5 loaded early, bc1f over the -0.5) but scores 90.32%: the conversion lands in fv0 (retail ft2) and the values[2] store is scheduled before it. Also tried: an inline SNDI_ftoiround (89.99-90.32%), an int rounded local, values[2] set first (86.20%). 2026-12-12 (opus-hard-1): half = 0.5f, -0.5f when negative, then (int)(half + scaled) loads 0.5f where retail does (89.99%, values[2] first too); ratio *= rate with half += ratio gets the product into the parameter register and the sum into half (90.12%), the conversion through an inline (90.12%). Left: retail converts into ft2 (as iSNDcalcvol) and stores the 0x100 after the conversion. 2026-12-12 (w7): no missing code. A multiset compare of calls, loads, stores, immediates and arithmetic matches retail. 2026-12-13 (Fable E), no gain: reload picks the cvt.w.s scratch as the lowest float register that is neither live nor holding a live pseudo at that insn (reload1.c order_regs_for_reload); retail takes f4, so f0, f1 and f3 count as live there, in iSNDcalcvol and SNDI_precalcaztospkrvol too. No flag (-g, -O1/3, -mfp32, sched flags) or SN 1.14 gives f4. A diagnostic inline asm conversion with a $f4 clobber gives f4 and the 0x100 in v1 (93.08%, not kept: inline asm), still with the 0x100 store scheduled before the shift. Another ten variants with sndmix.smv, the PSP rounding helper, accumulator choice, integer result and separate scaling gave at most 90.32% with the helper. sndmix.smv alone changes the relocation name and scores 90.27%. |
| render/graphicsman | `GetTextureID__12cGraphicsManPc` | 90.84% | equivalent | Same work (copy at most 4 characters of the name, find it in the 0xC byte texture refs, else add a ref and load its texture from the first texture file with a shape of that name, -1 if none). Retail's frame is 0x80 with six saved registers (s0-s5): it keeps the refs base twice (s4 and a copy in s2 for the id writes), 0xC in a register for the mults, and the "charshp" string address in s5; ours uses five and a 0x70 frame. Tried: refs declared before/after the name copy, names through mTexRefs offsets vs the refs pointer, name copy as a do-while vs for. |
| render/ps2graphicsman | `TakeScreenGrab__15cPS2GraphicsManRC17tScreenGrabHandle` | 83.59% | equivalent | Same reads, packet words and calls (push draw state, clear its texture/context bits, a 19-quadword DMA/GIF packet: FRAME_1 at the grab texture, masked ZBUF, 256x256 scissor, TEX0 at the display buffer, a UV sprite, TEXFLUSH, scissor back; AddDMAToWorld, SkipNextPageFlip, PopDrawState). Only scheduling and registers differ: retail keeps the second SCISSOR_1 register number (0x40) and the XYZ2 corner (0xFFFF00000000) apart from the first uses (ours CSEs them into one register), stores the GIF tag after FRAME_1, and swaps two registers in the AddDMAToWorld tail. Tried: header stores in the order retail writes them (no change), the four GS member reads as locals before the ring call (from 25.88%), the display base as int (the TEX0 word is not zero-extended in retail). |
| render/ps2graphicsman | `ApplyDisplayMode__15cPS2GraphicsManUiUiUiUiUiUiUisssb` | 99.45% | equivalent | Ported from DevvyDont applyDisplayMode (the display mode set-up). Same code; only v0/v1 are swapped in `TIMER_setvideomode(dtv ? 3 : 1)` (retail loads dtv into v1 and 1 into v0). Tried: `!dtv ? 1 : 3`, `dtv == false`, `dtv != 0`, an int cast, a rate local set by if (either default), the rate hoisted above sceGsResetGraph, and the output mode as an if/else local or a negated test. Also: Ported from DevvyDont applyDisplayMode (the display mode set-up). Same code; only v0/v1 are swapped in `func_003E6690(dtv ? 3 : 1)` (retail loads dtv into v1 and 1 into v0). Tried: `!dtv ? 1 : 3`, `dtv == false`, `dtv != 0`, an int cast, a rate local set by if (either default), the rate hoisted above sceGsResetGraph, and the output mode as an if/else local or a negated test. 2026-12-12 (manager): `1 + 0 * dtv`, a mode set to 3 then 1 if !dtv, `dtv == 0 ? 1 : 3`, a `one` local, a bool copy, a videoMode local at the top (initialised there 87.57, assigned later 99.45), an `ntsc` local, the reset as an if/else (96.52), `dtv & 1` (97.03). No gain. 2026-12-12 (w2, user's idea): an int last parameter (renamed ...sssi in the source, symbol_addrs, INCLUDE_ASM and here) does not match. Plain int: 95.52 (mDTV = dtv gains an sltu, since mDTV is a bool). With mDTV made an int too (retail stores it with sw, so the field is a word): 99.45, the same v0/v1 swap; on top, `dtv == 0 ? 1 : 3` 99.25, `mDTV ? 3 : 1` 99.51, a rate local 99.45, `dtv != 0` in both selects 99.45. SetDisplayMode kept its match each time. All reverted: bool, ...sssb and the bool mDTV stay. Inline timer mode selection or assignment with bool, const bool reference or int parameters and a separate NTSC argument in either order retained the swap. |
| render/ps2graphicsman | `Init__15cPS2GraphicsMan` | 98.84% | scheduling | Fresh decomp (no DevvyDont body). Everything matches except: the stores of the aligned packet buffer to VifPtr/Unknown5A0C/VifBuff come out in another order (all six source orders and chained forms give the same code), and the low half of the scratchpad clear goes through a register in retail. Tried: u_long128, two unsigned long stores, a pointer local and volatile for the clear. 2026-12-12 (w2): the aligned address as an unsigned int or an unsigned long* local, VifBuff copied from VifPtr, the clear through a scratch pointer local or as two absolute addresses: all 98.84. |
| render/ps2graphicsman | `BuildPacket__12cPS2GridMeshiiP10tGridStripPc` | 85.38% | constant folding, regalloc | Fresh decomp (no DevvyDont body). Retail builds the GIF tag as (NumVertices | 0x8000) | (0xB900 << 38) | (3 << 60) with the two 64-bit constants materialised separately; every source form tried (one literal, SDK-style shifted fields, a 0 FLG field, a tag local, a variable NREG) folds them into one. The chunk index and the header base (0x1B / 0) swap registers, and the unpack addresses are added in another order. 2026-12-12 (opus-hard-2): read against the retail asm for missing behaviour: none; retail ORs the GIF tag's `0xb9 << 46` and `3 << 60` separately where ours folds them into `0xc0b9 << 46` (same value). Tried for the unfolded `3 << 60`: the tag in a local with `tag |= 3UL << 60` (79.64%), `+ (3UL << 60)` (79.60%), the term first (85.38%); retail also builds 3 << 60 a second time elsewhere. 2026-12-12 (w2, bitfield lead): a file-local GIF tag union with hardware-layout bitfields (NLOOP 15, EOP 1, PRE 1, PRIM 11, FLG 2, NREG 4): every field from a zeroed word 79.60%, NumVertices|EOP then PRE/PRIM/NREG 76.20%, only NREG as a field 79.34%. Retail has no and-masks there (plain `or` of 0xB900<<38 then 3<<60), so it is not bitfield stores. |
| render/ps2graphicsman | `RenderIndexedTriList__15cPS2GraphicsManiiPCUcPC8t3VectorPC8t2VectorPC5tARGBRC8t3Vector` | 94.65% | regalloc | Fresh decomp (no DevvyDont body) using the vector.h VU0 inlines (setIdentity, translate, matrix product, m * v, /=). The loops match. The two packet headers (DMA cnt, DIRECT, A+D PRIM, the list GIF tag) differ in register choice and in when the 0x10000000_00000001 A+D tag constant is built. Tried: header statement orders, a tag variable, the 1.0f as a literal, a float local or a union, and the odd count as a local. 2026-12-12 (opus-hard-2): read against the retail asm for missing behaviour: none; retail's second `andi 0x1` recomputes the same count & 1 later. 2026-12-12 (w7): retail evaluates `numTriangles & 1` a second time before the loop, where ours reuses qwords' term (CSE). `% 2` in the padding test 95.25%, an `odd` local for both 94.65% (base 95.31%). |
| render/ps2graphicsman | `GetTexel__15cPS2GraphicsManUiff13eGMFilterMode` | 94.53% | equivalent | Same instructions and control flow (texel clamp, the 32-bit / 8-bit / 4-bit swizzled reads, the VU0 bilinear blend, the 1/255 scale). Retail runs out of temporaries and keeps the return-slot pointer in s0 (a 0xE0 frame that saves s0); the C++ fits it in t9 (0xD0), so the loop registers are named differently. Computing the y bits before overwriting x/y in place got it from 87% to 94%. 2026-12-12 (opus-hard-2): read against the retail asm for missing behaviour: none; same calls, constants, stores and branches; retail saves one more s register (frame 0xE0). 2026-12-16: 94.53% with `bit` declared once at the top of the loop body (retail keeps the bit offset and its >>3 in separate registers). Frame cause: the return-slot pointer lives through the whole function, has few refs, so it is allocated last; in retail every caller-saved register (v0..t9) is busy at some point of the loop (the hoisted constant 1 is in t9), in ours t9 stays free. Ours has one value less live at the busiest point: in the 4-bit branch retail gives y&4 its own register t1, ours reuses a1 (y&1's), so the global y/type/x take t1/t2/t3 instead of t2/t3/t4 and info t4 instead of t6. Also seen: ours initialises the sample pointer from the array constructor loop's base (gcse/PRE makes one register of sp+0x10 before the constructor loop and copies it after), retail computes sp+0x10 fresh in the loop preheader after i = 0 and the hoisted 1, like a giv init made by loop.c. Tried: samples[i] indexed (88.31%, giv not reduced), a `t4Vector&` per iteration (94.04%, same as the pointer), new row/column locals with the bit tests inline (90.46%), index shared like bit (94.46%), width shared (91.41%), y70 before y2/y4 (94.52%). |
| render/ps2graphicsman | `RenderIndexedTriList__15cPS2GraphicsManiiPCUcPC8t3VectorPC8t2VectorPC5tARGBRC8t3Vector` | 95.25% | regalloc | Fresh decomp (no DevvyDont body) using the vector.h VU0 inlines (setIdentity, translate, matrix product, m * v, /=). The loops match. The two packet headers (DMA cnt, DIRECT, A+D PRIM, the list GIF tag) differ in register choice and in when the 0x10000000_00000001 A+D tag constant is built. Tried: header statement orders, a tag variable, the 1.0f as a literal, a float local or a union, and the odd count as a local. 2026-12-12 (w2): `numTriangles & 1` written at both uses (retail computes it twice), not an odd local (94.65 -> 95.25). |
| render/ps2glow | `BuildDepthFogTable__15cPS2GraphicsManPci` | 97.23% | regalloc | Fresh decomp (no DevvyDont body): view index's 256-entry depth fog CLUT. Same instructions and order; what differs is register allocation. The exp-series helper's Horner adds go to the other FP temp, and in the loops the CLUT slot and the clamped ramp swap registers. Tried: the series as one expression, one statement per step, a nested sum, and all 64 statement splits (best 97.23%); the slot as a local, inline or a helper, with 6 spellings of the swizzle; the alpha clamp as bracket, an if and two conditional forms. 2026-12-12 (w7): no gain. Case 0's ramp clamp: retail keeps 0x80 in a register and selects with movz (`0x80 < ramp ? 0x80 : ramp`), ours movn through bracket's `<?`. Explicit ternaries in four orders and `0 <= ramp ? (0x80 <? ramp) : 0` reach retail's size (1592 bytes) but 95.28% (the 0x80 hoist and the loop's scheduling change). |


## `ai/motion/railslidemotion` — `cRailslideMotion::step` (99.65%)

- Ported from DevvyDont. The only difference is scheduling around `SurfacePos = info.Ipos; GroundVelocity = info.Ivel;`.
  Retail loads the `lq` of Ipos before it reloads the rider pointer and stores via `a0`, then `v1`. Ours reloads
  the rider first. The code does the same thing.
- Tried: a plain assignment (99.39%); a scoped `t4Vector contact` copy (99.65%, but it spills to the stack);
  `t4Vector(info.Ipos)` (99.65%, kept); moving the 0.5 / speed locals before or after (99.39%, 97.43%); a const ref;
  a `cRiderState*` local; `t4Vector(info.Ivel)`; `+ t4Vector::Zero` (all worse).
- `tSplineRecord::m_RID` (PSP name) is now declared at 0x00 for `SplineID`.
| animation/animmodel | `cAnimModel::compile(bool)` | 99.62% | partial | Ported from the PSP compile(bool) (no DevvyDont body): trims and qsorts ModelRefs, lays out bone/morph offsets and part masks, allocates the skeleton arrays (tag strings from the asm; PartBoneOffset is the only one with flags 0x100), resolves each level of detail's blended matrices per variant or per LOD, builds InvDefaultMatrices from each bone's rest tPose (local * parent, then transposeInverse) and copies the texture refs. Same instructions and size (3600 bytes); what is left is the stack-slot order of six spilled values (&BoneOffset, &BoneQuaternion, numBones-1, lod+1, &InvDefaultMatrices, numBones*64): retail spills them in that order, mine puts numBones-1 and numBones*64 first. The PSP-only setAxisAngle/rotate block has no PS2 code. Needed: the morph weights as a ?: expression (an if gave 96.6%), header/data locals before the variant address, the mask as 64 - count - numBones, the pose built with the PSP tPose(as4Vector, asQuaternion) constructor (added to vector.h). Tried for the slots: graphics declared first, the mask through a part pointer, a reference variant. Declaring numBones at initialisation reached 99.62%. Current builds also differ at the initial part copy and share the mask and morph sentinel constant. Sharing loop indices, moving morphIndex, splitting numMorphs initialisation and changing the all-ones literal did not help. |
| realcore/file/ps2/cdvd | `CDVD_findfile` | 99.75% | equivalent | 2026-12-15: Using current for the first byte before initializing the buffer puts the slash in v0. Only lb, xori and movn differ. Retail uses v1 for the byte and comparison, ours uses a1 then v0. A separate first-byte local (char, signed char, const char or int) returns to 99.62%. Moving the cursor increments or the slash store did not help. Avoid register pins. |

## `snd/mix/sfxrevc` — `SNDMIXI_restorefx2__Fv` (95.38%)
- 2026-12-12 (opus-hard-1): the memset moved first (91.98%), after the bufa store (93.35%), after three of the four stores (93.87%): the stores retail leaves before the memset call are the unhoisted ones, but no placement gives its split.
- SNDMIXI_restorefx2: 2026-12-12 (w7): no missing code. A multiset compare of calls, loads, stores, immediates and arithmetic matches retail.

- Sound effects shutdown (FIFA 2005 sfxrevc.o SNDMIXI_restorefx2(void)). Code, sizes and every instruction match; only the `lui` registers differ:
  retail hoists `%hi` of D_00515D44, D_00515D48, D_005175FC, D_00515D50, D_00515D4C and D_00515D80 into s3, s4, fp,
  s7, s6, s5 before the first call but loads `%hi(D_005175F8)` late into v0; ours hoists D_005175F8 too.
- Tried: all 24 orders of the four clearing stores (best 95.38%, kept), array vs scalar declarations of
  D_005175F8/D_005175FC, `count != 0 && count > 0` (worse: the loop guard folds into blez).

## `snd/ps2/snddrv` `SNDPLATFORM_memalloc` (93.88%)
- SNDPLATFORM_memalloc: 2026-12-12 (w7): no missing code. A multiset compare of calls, loads, stores, immediates and arithmetic matches retail.
- SNDPLATFORM_memalloc: 2026-12-13 (manager): 21 forms of the gap computation (segment pointer taken before or after the arms or not held, gapStart as one expression, in either operand order, or `start` assigned in the arms): best 93.92% (`gapStart = prev->Unknown0 + prev->Unknown2`), the rest 83-93%. Retail has gapStart in v1 and the segment pointer in a2 (ours the reverse) and sets the call arguments after the length store.

- Sound memory allocator (devvy SNDPLATFORM_memalloc). Plain form; the only differing instruction is the copy of the
  hoisted `%hi(D_0050AD00)` into the loop's register (retail `daddu s5, v0, zero` and s6 in the loop, ours s6 and s5).
  The devvy body reaches 100% only with fakematch pins (an empty `do {} while (0)` barrier, a `do {...} while (0)` around
  the insert block and two register pins); not used here.
- Tried: `Count = Count + 1`, direct `Segments[i].Start` stores, a driver pointer local in the insert block.
## visualfx/lensfx: `cLensFxMan::DrawLens`, `ProcessLens`, `SampleLens` (MATCH)

All three match. They index the one-entry halo arrays through a local `int buffer = 0;`, a double-buffer index
(SampleLens reads `[!buffer]`, past the one declared entry: an out-of-range read in the original). Probably how it was
written (user-reviewed 2026-12-10); the real current-buffer variable is unconfirmed.
| intersect/riderspheretree | `sphTreeRLE__FPUcT0ii` | 97.65% | equivalent | Run-length encoder (DevvyDont: sphTreeRLE). Registers only: retail keeps the run length in s0 and the output pointer in s1, and the run byte in a0 with the cursor in a1; ours swaps both pairs. DevvyDont matches only with a FAKEMATCH `do { ... } while (0)` around the inner run loop. Tried: the four declaration orders of cursor/run/lit/runEnd (97.51-97.65%), the output pointer declared after end, the run byte declared outside the loop, the inner loop as while(1) with a break. `int one = 1` for the minRun test (li + slt) is kept. 2026-12-12 (w7): run/lit at function scope, out declared after min, the run byte read after run = 1, MEM_fill then out++ (97.65%); runEnd before run (97.55%); walking start with a begin copy (93.91%). 2026-12-12 (w7), no gain: DevvyDont's 100% needs a FAKEMATCH (a do{}while(0) wrapper on the run loop); its plain form is ours. The out/run s0/s1 swap stayed through run declared at the top, out declared after min, lit before run, cursor last, the run loop as for(;;) with a break, and the run/runEnd increments swapped (97.51-97.65%). Moving the out++ out of the final MEM_fill: 93.96%. 2026-12-13 (manager): cause found with the allocator dump. Global-alloc priorities: out 32 refs / 81 insns = 19753, run 48 / 128 = 18750, so out takes s0; retail has run first. run needs 51 weighted refs (one more use inside the middle loop) or a live length of 121 or less. The run byte: comparing `*cursor` directly instead of through a `runByte` local fixes the a0/a1 pair (the load is hoisted into its own pseudo), diff 37 to 29 instructions, but s0/s1 stay swapped, so the committed form keeps the local. A do-while(0) around the inner scan (not allowed) matches because it adds one loop level to run's uses. Searched 13,824 forms twice (declaration orders, scopes, out position, MEM_fill forms, loop forms: do/while/for) plus 30 loop shapes; `cursor[run]` indexing gives run s0 but adds an addu. PSP has only sphTreeUnRLE. |

| fe/all_in_one_fe2 | `func_002127E8__Fii` (static initialiser) | 91.33% | equivalent | The front end/HUD unit's static initialiser, 40536 bytes, generated from retail data by ~/worker-tools/static_init_gen. Same objects, values, calls and stack frame (0x310); all 256 gCareerMessageRecords match exactly. What differs is instruction scheduling and register allocation: about 50 rows in the first cfm_sav colour block, and from the end of the records on (the kAnimIDInvalid/worldpainterquery bitfield stores interleaved with the 77 colours, then the D_004C88D8/D_004C8940 hash tables, gTextPictDB, the text and map colours and the radar tables). Changing the definition order moves it by ±0.1% at most. 2026-12-12 (w7): no missing code. A multiset compare of calls, loads, stores, immediates and arithmetic matches retail (some hash-table and colour stores go through other base registers, same addresses). |
| render/ps2screentint | `DrawScreenTintPass__15cPS2GraphicsManiPPc` | 79.59% | equivalent | The screen tint pass packet (FRAME/ZBUF/TEST/XYOFFSET/SCISSOR/CLAMP/TEX1/TEX0, the 0x116 multiply strips, the optional 0x46 fill strips, then the FRAME/XYOFFSET/scissor restore), with the same values and stores as WriteFogBlend. 2026-12-13: declaring `x, y, left, u` before `framePage, zPage` and walking `u += 32; left += 32;` / `fx += 32;` in the strip loops keeps `left` from being copy-propagated into `x` and raises it from 74.68% to 77.72% (frame `-0x100` vs retail `-0x110`, 1576 vs 1592 bytes). **2026-12-16 (77.72% -> 79.59%, frame now retail's 0x110):** the frame difference was the fill strip loop's walker. Retail's spill slots are packet 0x0, x 0x10, y 0x20, left 0x30, framePage 0x40, zPage 0x50, fills 0x54-0x60, with u in s5 and the fill loop reloading x into s5: the fill loop reuses `u` (`u = x; ... u += 32;`) instead of a new `fx`. With a separate `fx`, GCC merged it into x, x took s5 and both `left` and `u` were spilled (u packed after left, 16 bytes less). Slots spilled with a paradoxical DImode subreg (x, y, framePage, used directly in a 64-bit `|`) are assign_stack_local(-1): 16-aligned and 16 bytes long, which is how the gaps arise. 78.94% -> 79.59%: `bottom` and `width` declared before x. Left: callee-saved register choice (retail s0 bottom, s1 width, s4 tint, s6 columns; ours s0 width, s1 tint, s4 columns, s7 bottom): global-alloc order, where bottom (7 refs over ~218 insns) ranks below width and tint. Tried: separate `height`/`bottom` pseudos (77.08%, bottom spilled), width before bottom (78.94%), bottom/width before tint (79.59%, same). |
| fe/all_in_one_fe2 | `func_002127E8__Fii` (static initialiser) | 91.33% | equivalent | The front end/HUD unit's static initialiser, 40536 bytes, generated from retail data by ~/worker-tools/static_init_gen. Same objects, values, calls and stack frame (0x310); all 256 gCareerMessageRecords match exactly. What differs is instruction scheduling and register allocation: about 50 rows in the first cfm_sav colour block, and from the end of the records on (the kAnimIDInvalid/worldpainterquery bitfield stores interleaved with the 77 colours, then the D_004C88D8/D_004C8940 hash tables, gTextPictDB, the text and map colours and the radar tables). Changing the definition order moves it by ±0.1% at most. |
## `render/vifpacket` — `func_00393048__Fii` (61.87%)
- 2026-12-12 (opus-hard-1, missing behaviour): retail also clears cIrradianceDataBase::TheDataBase.mData and mNumItem, the PSP inline constructor cIrradianceDataBase() (now in irradiance.h; mNumItem first): 59.95% to 61.87%. With it every non-stack load, store and call matches retail by count; what is left is scheduling and spills.

- The render statics' initialiser (PSP `__sti__all_in_one_render_cpp`), written as global definitions in retail
  order: cfm_sav.h's colours, the 25 DS_x_MASKf draw state masks (PSP names; the PS2 has no fog mask),
  sTextureState/sDrawState defaults, D_00504560[8], a 32-bit colour at gp 0x2928, cSplashToggles' tints,
  cDepthFog::m_Colour, D_00504730[3], two projection matrices and an axis swap, a cRandom, the irradiance database,
  cIrradiance::kv4White, the four bezier VU program tables (D_00504840..D_00504960), the [5][5] and [8][8] arrays,
  cPlants' sway matrices, the scratchpad ring D_00504F80, the sine table and cSnowfallToggles' colours. Values
  checked by emulating the retail function.
- Every object, value and call is there; the gap is scheduling. Retail computes all the VU program addresses
  right after cRandom::init and spills them (frame 0x120, ours 0xF0), and interleaves the stores differently.
- Tried: the VU tables before the irradiance statics (58.28%); bitfields for the gp colour (59.54%, a reload).
| lib/path/pathnode | `PATHI_calcwaitbeat` | 96.65% | equivalent | EA path library. Only register choice differs around the length-entry copy and the 0x200 compare. Tried a mode local, a bit-field mode (adds shifts), load order and index forms. |
| lib/path/pathnode | `PATHI_calcwaitbeat__FP12PATHFINDNODEP9PATHTRACKP12PATHBEATINFO` | 96.65% | equivalent | EA path library. Only register choice differs around the length-entry copy and the 0x200 compare. Tried a mode local, a bit-field mode (adds shifts), load order and index forms. 2026-12-12 (opus-hard-1): the record declared at its copy, timing read first (no change), timing read in the 0x200 arm (83.35%), a switch on the sync mode (91.27%). 2026-12-12 (w7): no missing code. A multiset compare of calls, loads, stores, immediates and arithmetic matches retail. |
| realcore/file/ps2/cdvd | `CDVD_scandir` | 86.29% | equivalent | Retail enters its record loop at the advance step (after one explicit advance: GCC cross-jumped the second advance into the loop's) and jumps back from a new sector straight to the length test, so its inner loop has no copied exit test at the top; ours copies the test. 2026-12-11 (h2, 85.19% to 86.36%): the record loop as a `for` with the advance as its step and the two kinds of record as if/else. Tried: goto into the advance (69%: right flow, but the loop invariants are no longer hoisted), one loop with the sector read as the else arm (83.68%: same prologue and entry as retail, but the read block is placed at the loop top), the read as the first arm with continue (63%), if + do/while (86.36%), while(1) with a break (86.36%). 86.29% after the split into cdvd.c (the state through gDiscState.Read instead of the cdstate alias). Also: Retail enters its record loop at the advance step (after one explicit advance: GCC cross-jumped the second advance into the loop's) and jumps back from a new sector straight to the length test, so its inner loop has no copied exit test at the top; ours copies the test. 2026-12-11 (h2, 85.19% to 86.36%): the record loop as a `for` with the advance as its step and the two kinds of record as if/else. Tried: goto into the advance (69%: right flow, but the loop invariants are no longer hoisted), one loop with the sector read as the else arm (83.68%: same prologue and entry as retail, but the read block is placed at the loop top), the read as the first arm with continue (63%), if + do/while (86.36%), while(1) with a break (86.36%). 2026-12-12 (opus-hard-2): read end to end against the retail asm for missing behaviour: none; the directory recursion, the path/sector-buffer save and restore, the file entries (cdfilelist pointer, 0x108 stride) and the sector walk match. 2026-12-15: Ten variants including a combined sector/length test, continue after advancing, a jump to the length test, post-decrement and early return gave 59.77-86.29%. The single loop with continue has 28 flagged rows but places the sector read at the top (524 vs 528 bytes). Kept the nested loops. |
| realcore/file/ps2/cdvd | `CDVD_readstep` | 91.33% | equivalent | 2026-12-15: Dividing the aligned chunk by 0x800 in NextStep restores saved s3 and the retail size (656 bytes). The chunk is a multiple of 2048, so shift and division agree. Retail reuses offset + 0x7ff across the Head branch and uses movz for the length clamp. Ours recomputes the sum and uses movn. Reversing the ternary did not fix it. An explicit if gives movz but drops to 91.02%. Rounding the chunk by division or remainder and storing the head in a local also scored lower. |
| lib/path/pathnode | `PATHI_calcwaitbeat__FP12PATHFINDNODEP9PATHTRACKP12PATHBEATINFO` | 96.65% | equivalent | EA path library. Only register choice differs around the length-entry copy and the 0x200 compare. Tried a mode local, a bit-field mode (adds shifts), load order and index forms. |
| dirtysock/lobbysort | `LobbyMSort` | 91.06% | equivalent | DirtySock merge sort (Burnout 3: LobbyMSort, lobbysort.o, 0x3EC bytes). 2026-12-13: raised from 80.08% to 91.06% with `compare(...) <= 0` in both the run split and merge, `for (pass = 0; runs[1] != 0; pass++)`, precomputed `src`/`left`/`leftEnd`/`right`/`rightEnd`, and `if (left == leftEnd) ... else if (right == rightEnd || compare(...) <= 0) ...`. Frame size (`-0x1d00`), `runs` spill (`0x1c20(sp)`), and all three caller-save spills now match retail; remaining diffs are `s7`/`s8` swap, `pass` vs `&stackElement` spill slots, and jump-threading of the `left == leftEnd` check in the merge loop (992 vs 1008 bytes). |
- 2026-12-12 (w7): the bitfield screen's or-count delta and the retail-only float stores are the same colour stores through other base registers (a static initialiser); no bitfields and no missing stores.
## animation/animmodel: getFrameRoot__10cAnimModelRC15tAnimBlendFramei (99.90%)
- 2026-12-16 (helper, 97.14% -> 99.90%, 1496 bytes and frame 0x110 like retail). What worked, in order:
  - The flip written as the PSP has it: `index < 4 ? q[index] : -q[index - 4]` with an operator[] on the
    quaternion, spelled out for each component (now the FLIP_QUAT_COMPONENT macro) instead of an inline function.
    Each `pose.Q[...]` gets its own (plus sp 16); loop.c hoists the first one (s5, used only for w) and gcse keeps
    a fresh `addiu v1, sp, 0x10` for x, y and z, which is retail's (and July 17's) shape. Needs no rotation pointer
    and no top-of-body pose (97.32%).
  - `const float& t4Vector::operator[](int) const` returning a reference: the index is added to the base as a
    pointer sum (`addu v0, base, idx`, retail's operand order). By value (`return (&x)[i]`) gives `addu v0, idx,
    base` (97.32% -> 97.54%). The PSP's t4vect/tquat::operator[] return a copy; a `const float* p = &x + i; return
    *p;` body by value works too.
  - A separate `tAnimID first` for the part count before the loop and `tAnimID id` / `cAdfDataSource* source`
    declared inside the loop (98.45%; fixes the int registers at the top).
  - DecodeQuat: qw, qy, qz computed in that order (98.59%; blend 96.25% -> 96.32%), and no "memory" clobber on
    its asm (99.86%: the frame's IsFlipped load is then free to move, so it gets a2 like retail and the float
    products allocate like retail).
  - `boneOffset` read before `bone` (PSP order; 99.90%).
- Left: the three rotation floats copied into DecodeQuat's input in y, z, x order (load and store) where ours
  copies x, y, z. Tried: the vector built member by member in all 6 orders, from float locals in all 6 orders,
  locals x members (36 combos), w first, a t3Vector, a float[4] (aligned or not), the PSP w-first tQuaternion
  constructor. None gives y, z, x with retail's registers (x=f0, y=f1, z=f2). blend has the same pattern (retail z,
  y, x loads, y, z, x stores).
- Not kept: a flip pointer local (96.78%), a `const tquat&` local for the flip (96.07-96.30%), the flip as an
  inline function with the ternary (96.58%), `chan += 3` (no change).
- 2026-12-12 (opus-hard-2, structdiff: retail reloads mFlipQuat[3] in the negated arm): a `flip = bone->mFlipQuat` pointer local for the four flip lookups, 96.84% -> 97.27% (8 bytes short). No change: a `const t4Vector&` to pose.Q, `*rotation`, the four components in float locals first.
- 2026-12-12 (opus-hard-1, pointer-local screen): ours keeps bone+0x18 (the flip local) for flip[0..2] where retail reads 0x18-0x1A(bone) directly (both read each byte twice). Reading bone->mFlipQuat/mFlipOffsetScale directly: 96.84% (one saved register fewer, frame 0x100); FlipQuatComponent(*rotation, ...) with and without the flip local: 96.84% / 97.27%.

- **What it is:** ported from the PS2 asm with the PSP's structure: find the part's chunk, read the position and
  rotation channels with getFramePartData, mirror them for a flipped frame, and put a root part into the frame's
  OrientationOffset (the PSP tPose::xform, added to vector.h). The rotation is unpacked by DecodeQuat, inline on
  the PS2: one EA hand-written VU0/MMI asm block (file-local in animmodel.cpp; blend uses the same block).
- **Differs:** only the three rotation floats copied into DecodeQuat's input (retail y, z, x; ours x, y, z).
- **Needed:** the tAnimID copied to a local (one lw, then andi/srl), the frame read through a tAnimSourceFrame
  reference (otherwise ld), the flip index read twice (the macro repeats `bone->mFlipQuat[n]`, as the PSP does).
- **Tried:** the flip index by value (unsigned char, int, unsigned int), a ternary, `4u`; the quaternion
  products in five orders and with an x*y local; the rotation vector built from a t3Vector or member by member;
  decoding into a local and copying.
| lib/path/pathinit | `PATH_createstream__FiPciPviiT1i` | 92.91% | equivalent | EA path library. Same code and length (1144 bytes); what is left is register allocation: retail spills the level record (built in a register from its uninitialised stack slot, 0x8(sp)) and keeps size in s8, ours keeps the level in a register and spills size, so the self/base/priority registers shift and the track setup stores are scheduled differently. 2026-12-11 (h2, 55.40% to 87.85%): the two bit searches written inline (the track one tests `((int)(id >> n) ^ 1) & 1` with an unsigned counter set at the top, the player one `(long)player >> (n + 28)` with a signed counter), the level as an int bit-field record (word stores), the chunk count stored as an unsigned char after the -1 fields, `mem` walked forward with a pointer to its start that is reused as the path and name walker, unsigned char reads of the path and name. Tried: the level declared at the top, the size update after the memset, the levels as a chained assignment. 2026-12-11 (opus-hard-2 split into lib/path/pathinit, C++ with -fno-force-addr): 92.91%. 2026-12-12 (w7): no missing code. A multiset compare of calls, loads, stores, immediates and arithmetic matches retail. |
| snd/ps2/snddrv | `SNDPLATFORM_set3dpos__Fi` | 90.07% | equivalent | EA sound library. 2026-12-13: raised from 21.48% to 90.07% by moving `int layout = 0;` to function scope (matching retail's `daddu a1, zero, zero` in the `outputchannels != 1` branch delay slot), replacing the redundant `if (outputchannels + outputlfe)` wrapper around the level-scaling `for (j)` loop with `D_0050AB20[layout][i].level` directly inside the loop (so `loop.c` hoists the level load after the single `for` entry guard), and using `if (...) layout = K;` instead of `? K : 0` ternaries (matching retail's `layout` block 100%). Left: ours still hoists `%hi(sndgs)` into `s1` in the prologue and `&sndgs` into `s8` in the `for (i)` preheader, while retail rebuilds `lui %hi(sndgs)` in each arm and reloads `outputchannels + outputlfe` for the inner `for (j)` limit (1444 vs 1480 bytes). |
| snd/mix/sfrsf | `SFILTER_rsf` | 77.16% | equivalent | EA sound library resampler with a hand-written MMI/VU0 loop. Retail keeps every argument on the stack (frame 0xE0, two copies of the object pointer) where ours keeps the object in fp, so the code around the loop differs. 2026-12-11 (h2): retail passes the asm operands in t9, fp, v0 and v1 and spills every value that lives across the asm, so its clobbers likely leave no saved register free. Adding $2, $3 or $25 to the clobbers fails to compile (no register for the operands); "$30"/"$fp" and "$31" are accepted but change nothing. |
| lib/path/pathnode | `PATHI_queuenode__FP9PATHTRACK` | 96.56% | equivalent | EA path library. Remaining: a few saved-register swaps (the branch value and the node offset), two stack slots swapped, and the two lead-timing arms laid out slightly differently. 2026-12-12 (opus-hard-1): 93.69% with the record index in its own local in the inlined PATHI_sampleoffset (retail subtracts the 1 before scaling instead of folding it into a -8 offset). The same local at the two mDuration reads, alone or together, is worse (92.79%, 93.47%, 93.24%); a sample local used for the > 0 test too, no gain. 2026-12-12 (opus-hard-1, tail-merge screen): 96.56%. Retail stores Unknown48 inside the Unknown10C arm (wait + milliseconds), where ours merged it with the other arms; writing the store in each sub-arm as wait + milliseconds keeps it apart (93.94%). Retail also reads self->node twice in the chunk record, because the Unknown0C store comes after PathNode(self->node) and may alias it: PathNode first, then the 0x0C store (96.56%). Tried: one shared store as wait + milliseconds (93.22%), the else arm as milliseconds + wait (96.37%: retail shares that arm with the mode-0x200 store from the milliseconds load on). Left: that shared tail and saved-register numbering. |
| av/cmn/avsubtitle | `Init__Q24RCMP17AV_SUBTITLE_ARRAYPvUi` | 96.02% | equivalent | RCMP subtitle text parser. 2026-12-13/14: raised from 86.10% to 96.02% by replacing `int columns[13]` with 13 scalar `int` locals (so reload spills them to retail's exact 4-byte-aligned `0x118..0x148` slots after address-taken locals and shrinks the frame to retail's `-0x240`), sharing `unsigned int index` across the first two loops, declaring `char saved = 0;` after the `strlen` loop (`0x150(sp)`), removing `int next` in favour of `column++` (`0x158(sp)`), using `for (len = 0; pos + len < length; len++)`, using `text[pos]` in loops 1–2, ordering `mSubTitle = 0; mNumberOfSubtitle = 0;`, assigning `left = length - pos;` before `at = text + pos;` in each `ReadNumber` branch, and moving `int n = count - 1;` after `rcmp_sys.Alloc(...)` (matching retail's `addiu s0, a5, -2` in the `jalr v0` delay slot, +0.71%). Left: `s0`/`s1` swap (`column` vs `pos`), `s6`/`s7` swap, and one extra strength-reduced `row * 0x34` GIV (`0x198(sp)`) on `mSubTitle[row - 1]` (2900 vs 2896 bytes). |
| snd/mix/sfrsf | `SFILTER_rsf__FPviT0T0i` | 96.04% | equivalent | EA sound library resampler with a hand-written MMI/VU0 loop. Retail keeps every argument on the stack (frame 0xE0, two copies of the object pointer) where ours keeps the object in fp, so the code around the loop differs. 2026-12-11 (h2): retail passes the asm operands in t9, fp, v0 and v1 and spills every value that lives across the asm, so its clobbers likely leave no saved register free. Adding $2, $3 or $25 to the clobbers fails to compile (no register for the operands); "$30"/"$fp" and "$31" are accepted but change nothing. 2026-12-12 (opus-hard-1, goto clean-up): 96.04% with the silent exit as an inline helper returned from both places (was a goto; a duplicated block gives the same). Left: argument spills and the history clear order. |
| lib/path/pathnode | `PATHI_queuenode__FP9PATHTRACK` | 93.69% | equivalent | EA path library. Remaining: a few saved-register swaps (the branch value and the node offset), two stack slots swapped, and the two lead-timing arms laid out slightly differently. 2026-12-12 (opus-hard-1): 93.69% with the record index in its own local in the inlined PATHI_sampleoffset (retail subtracts the 1 before scaling instead of folding it into a -8 offset). The same local at the two mDuration reads, alone or together, is worse (92.79%, 93.47%, 93.24%); a sample local used for the > 0 test too, no gain. 2026-12-12 (w7): no missing code. A multiset compare of calls, loads, stores, immediates and arithmetic matches retail (ours reaches the `milliseconds + x` store to +0x48 through a shared tail where retail repeats it). |
| snd/mix/sfrsf | `SFILTER_rsf__FPviT0T0i` | 96.04% | equivalent | EA sound library resampler with a hand-written MMI/VU0 loop. Retail keeps every argument on the stack (frame 0xE0, two copies of the object pointer) where ours keeps the object in fp, so the code around the loop differs. 2026-12-11 (h2): retail passes the asm operands in t9, fp, v0 and v1 and spills every value that lives across the asm, so its clobbers likely leave no saved register free. Adding $2, $3 or $25 to the clobbers fails to compile (no register for the operands); "$30"/"$fp" and "$31" are accepted but change nothing. 2026-12-12 (opus-hard-1, goto clean-up): 96.04% with the silent exit as an inline helper returned from both places (was a goto; a duplicated block gives the same). Left: argument spills and the history clear order. 2026-12-12 (w7): no missing code. A multiset compare of calls, loads, stores, immediates and arithmetic matches retail. |
| lib/path/pathnode | `PATHI_queuenode` | 93.69% | equivalent | EA path library. Remaining: a few saved-register swaps (the branch value and the node offset), two stack slots swapped, and the two lead-timing arms laid out slightly differently. 2026-12-12 (opus-hard-1): 93.69% with the record index in its own local in the inlined PATHI_sampleoffset (retail subtracts the 1 before scaling instead of folding it into a -8 offset). The same local at the two mDuration reads, alone or together, is worse (92.79%, 93.47%, 93.24%); a sample local used for the > 0 test too, no gain. |
| lib/path/pathnode | `PATHI_queuenode` | 96.56% | equivalent | EA path library. Remaining: a few saved-register swaps (the branch value and the node offset), two stack slots swapped, and the two lead-timing arms laid out slightly differently. 2026-12-12 (opus-hard-1): 93.69% with the record index in its own local in the inlined PATHI_sampleoffset (retail subtracts the 1 before scaling instead of folding it into a -8 offset). The same local at the two mDuration reads, alone or together, is worse (92.79%, 93.47%, 93.24%); a sample local used for the > 0 test too, no gain. 2026-12-12 (opus-hard-1, tail-merge screen): 96.56%. Retail stores Unknown48 inside the Unknown10C arm (wait + milliseconds), where ours merged it with the other arms; writing the store in each sub-arm as wait + milliseconds keeps it apart (93.94%). Retail also reads self->node twice in the chunk record, because the Unknown0C store comes after PathNode(self->node) and may alias it: PathNode first, then the 0x0C store (96.56%). Tried: one shared store as wait + milliseconds (93.22%), the else arm as milliseconds + wait (96.37%: retail shares that arm with the mode-0x200 store from the milliseconds load on). Left: that shared tail and saved-register numbering. |
## util/all_in_one_util: func_002D2988__Fii (76.61%)
- 2026-12-14: moved `#include "worldpainter/worldpainterquery.h"` back to after the curves and menu colours (its retail static-init order), recovering 46.14% → 76.61% (3576 vs 3584 bytes).

- **What it is:** the unit's static initialiser (no calls; called as (1, 0xFFFF) by util/all_in_one_util_stubs, paired
  through config/static_inits.txt). It builds cfm_sav.h's colours, 19 copies of a four-point curve (0, 0.004) to
  (120, 0.07) at D_004D5120..D_004D5360 (placeholder struct tUnknownCurve), the menu colours kBoxSelectedColor to
  kGraphCursorColor (kText* are tRGB: retail stores three floats and the PSP objects are 0xC bytes), then
  worldpainterquery.h's region types. Values were recovered by simulating retail's stores; every float
  constant now matches retail's .lit4.
- **Differs:** scheduling and register use, throughout, as expected for an unrolled initialiser of ~100 objects.
  The 8 extra stores (7 swc1 + 1 sw) were a 20th curve, D_004D5380, which retail doesn't have: without it the
  stores are the same (2026-12-11, h2: 68.00% to 76.61%, 3576 bytes against 3584).
- **Tried:** worldpainterquery.h before the curves (43%), the curves and menu colours before cfm_sav.h (33%),
  file-static curves (no change).

| lib/path/pathaction | `PATHI_serviceaction__FP9PATHEVENTP10PATHACTION` | 95.78% | equivalent | EA path library event item runner. Found in round 3: an unknown command sets the done flag (`default:`, also the shared tail the other commands jump to); the comparison switches list `case 0` last; the next-part compares are unsigned; the per-op null-check orders differ (op 1/5/6 node first, op 2/3/4 next first); `part` is `(int)(data << 8) >> 24`; `current` is read after the node search; the mode is unsigned. Left: the data==6 test's flag word (retail ors 0x20000, 0x400000 and 0x4000000 separately, ours folds them into 0x442 and reads the node with lhu instead of lh), and register choice in the loop head, the track copy and the setter cases 6/11/16 (retail's 7/8 share case 12's tail). 2026-12-12 (w7): no missing code. A multiset compare of calls, loads, stores, immediates and arithmetic matches retail except one spot: retail ORs 0x20000, 0x400000 and 0x4000000 in separately where ours ORs 0x4420000, the same value. |
| lib/path/pathaction | `PATHI_serviceaction__FP9PATHEVENTP10PATHACTION` | 96.43% | equivalent | EA path library event item runner. Found in round 3: an unknown command sets the done flag (`default:`, also the shared tail the other commands jump to); the comparison switches list `case 0` last; the next-part compares are unsigned; the per-op null-check orders differ (op 1/5/6 node first, op 2/3/4 next first); `part` is `(int)(data << 8) >> 24`; `current` is read after the node search; the mode is unsigned. Left: the data==6 test's flag word (retail ors 0x20000, 0x400000 and 0x4000000 separately, ours folds them into 0x442 and reads the node with lhu instead of lh), and register choice in the loop head, the track copy and the setter cases 6/11/16 (retail's 7/8 share case 12's tail). 2026-12-12 (opus-hard-1, reload/merge screen): 96.43% with the test-6 case writing Control through a bitfield view (Test = 2, Negate = 1, Done = 1): retail keeps the and-mask and the three ors as separate instructions, which only consecutive bitfield stores give (the constant expression folds to one or); and OperandHalves.Low from (short)track->Node, Low first (96.17% with the High store first; a signed Low field 96.2-96.43%). Left: retail still loads Node with lh. |

## render/ps2graphicsman: cPS2GraphicsMan::RenderModel (95.37%)
- **2026-12-16 (helper, 95.24% -> 95.37%, frame still 0x280 vs 0x290):** the frame gap is spill slots. Comparing the per-slot use counts of retail's 0x140-0x1D0 area with ours: (1) retail's 0x150 is the mesh-context counter `j` (4 refs), the first local spilled after the parameters, so `j` is declared at the top of the function (ours had it in the `for`, a late pseudo); now at 0x150 like retail. (2) The redundant `if (mesh->m_iNumContexts <= 0) continue;` before the `for (j ...)` gave a second `blez`; retail has one (removed; same behaviour). (3) The key pair is written as unsigned halfwords through a `tTexKeyPair*` (July 17 stores both halves through a hoisted `&pair` and reads with `lhu`; retail stores the first half at `0x144(sp)` and the second through the hoisted pointer): 95.37%. `set(unsigned short, unsigned short)` in the header gives 95.25%; plain `pair.Ids.U/V =` stores 91.44%. **Left (the 16 bytes):** retail hoists two more loop invariants into spill slots in the context loop: `&pair` (0x1AC) and alphaFix's 0xFF000 mask (0x1B4). In ours the mask's set has life 1 and is "not desirable" in the 928-insn loop (`-dL`), so it stays in the loop and combine drops the `and` (the `unsigned char` argument is already 8 bits); retail keeps `and a1, a1, v1`. For the mask to be hoisted its set must be far from its use (life about 11+), or shared with an earlier equal constant.
- 2026-12-12 (opus-hard-2): retail never stores `VifPtr = end` before queueing the packet; it writes `end + 2` once after. The July 17 out-of-line AddDMAToWorld has no VifPtr step, so the inline no longer steps and each caller does (`VifPtr += 2`, here `VifPtr = end + 2`): 90.48% -> 91.21%, every other caller unchanged.
- 2026-12-12 (opus-hard-2): read against the retail asm for missing behaviour: none; the extra halfword store, `andi 0x8` and 0xFF000 mask in retail are its halfword bitfield forms (the flag tested as bit 3 of the halfword at +2, the two draw-state halfwords stored directly, `(v & 0xFF) << 12` masked again with 0xFF000); ours does the same work through words.

- **Source:** none. The PSP build has no cPS2GraphicsMan::RenderModel and DevvyDont has no body, so this is written
  from the asm:
  - clipping: ClipBoundBox against Unknown58A0, then Unknown5800;
  - the irradiance (getInstanceLights);
  - the scratchpad work area (placeholder tUnknownRenderModelScratch at D_004A5B84);
  - the mesh hierarchy (animscalemult);
  - the reflection set-up (model flags bit 1, D_00504760);
  - per mesh context, the material switch: the clamp mode on flags 0x180000; the blend, sort and test settings on
    0x660000, or the deferred state slots Unknown57488/8C/90 when flags bit 11 is set;
  - WriteModelHeader, then the queueing: Find or a new entry for a state slot, AddDMAToWorld otherwise, and two
    blended passes when alpha < 1.
- **Differs:** register allocation and stack layout. Retail's frame is 0x290 and ours 0x270, and retail saves a
  t-register quadword around the ComputeNetMatrix__15cPS2GraphicsMan calls, so most of the gap is spills. Calls and branches line up.
- **Header changes:** the override is declared in ps2graphicsman.h, and tModelRecord::Unknown10 is now an int (flags).
- **Round 3 (81.80% to 90.48%):** the scratch struct had Bones at 0x50; retail has 0x30 bytes after Scale, so
  Bones is at 0x80 and Rows..ReflectTex at 0x680..0x7C0 (behaviour fix). Also: the clip boxes are temporaries
  built for each ClipBoundBox call; the scratch matrices go through local pointers declared in retail's order
  (rows after the packet data choice); Scale is built from four floats; the hierarchy loop tests the non-root case
  first and the identity shortcut is the else branch; the tex key is written to memory as two halfwords.
- **Left:** register allocation and spill slots (frame 0x290 against ours), the deferred-slot path's stack layout.
- **2026-12-12 (w2, read against retail):** the context flag is the PSP's `short m_sFlags` at +2 (retail `lhu 2` / `andi 8`, not the int at 0 with 0x80000; added to tMeshContextRecord's union), and the defer key is built as in cPS2DeferManager's addPacket, a tTexKeyPair set() then copied into the cTexKey (90.48% -> 92.41% alone; 93.15% with opus-hard-2's VifPtr step).
- **2026-12-12 (w2, load/store/call screen after the merge):** no missing behaviour left. Calls match; the remaining count differences are halfword signedness (retail `lhu` for the draw state's texture ids and `lh` for the material's, ours the other way), one more mpDeferMan reload in retail, gp-relative names, and the reflect matrix's offset row written through the view pointer (`view + 0x70` = `reflect + 0x30`) after a stack temporary for `world * view`.
- **2026-12-12 (w2, halfword signedness):** the material's two texture ids set through SetTexture(int, stage), which gives retail's signed `lh` reads (93.15% -> 93.36%, kept). The key's zero-extended reads fit tTexKeyPair::set taking unsigned short (93.51%), but that costs cPS2DeferManager a match in bxps2ds (14 -> 13 of 15), so not kept.
- **2026-12-14 (93.36% → 95.24%, 8488 vs 8520 bytes):** three fixes: (1) moving `slot->State.Unknown8 = ...` before `cTexKey key; key.Value = pair.Value;` and reloading `mpDeferMan` after it eliminated the 51-line `Find` diff and grew the frame `-0x270` → `-0x280` (93.36% → 94.43%); (2) fixed a real transposed-matrix bug in the reflection `turn` matrix (`t4Matrix`'s 16-float constructor is column-major, so passing row-major elements transposed it; 94.43% → 94.85%); (3) inlined `min`, `max`, and `centre` inside the `toModel` expression so `a`, `b`, and `turn` land at retail's exact `0x30(sp)`, `0x40(sp)`, `0x50(sp)` slots (94.85% → 95.24%).

## animation/animmodel: blend__10cAnimModeliPC15tAnimBlendFrameb (96.32%)
- **2026-12-16 (96.16% → 96.32%):** shares getFrameRoot's fixes: the flip through FLIP_QUAT_COMPONENT and
  t4Vector::operator[] (96.25%), and DecodeQuat computing qw, qy, qz in that order (96.32%; its float products
  now match retail).

- **What it is:** ported from the PS2 asm with the PSP's calls as a guide (getNumFrameParts/getFramePartID,
  getFramePartData, as4Vector/scale, tPose::xform, OffsetBlend, DecodeQuat, tquat::operator[], QuaternionBlend,
  asQuaternion). Three passes: split the bones into levels (local struct tUnknownBlendLevel, 0x110 bytes, 64 of
  them) and give each frame its share per level, with lower priorities getting what the higher ones left (0.03
  and 0.97 thresholds); blend each frame's morph, offset and rotation channels into the model; put unset bones
  back to their rest pose. OffsetBlend and QuaternionBlend (PSP names) are EA hand-written VU0/MMI blocks, inline
  on the PS2 (file-local, next to DecodeQuat from getFrameRoot).
- **2026-12-13 (88.70% → 90.21%):** reading `int morphIndex = ref->PartMorphIndex;` once and computing
  `float invW = 1.0f - w;` outside the morph blend `for (k)` loop drops `1.0f` from loop nesting depth 4 to 3,
  stopping GCC from hoisting `1.0f` into callee-saved `fs1` (now only `fs0` is saved, matching retail).
- **2026-12-14 (90.21% → 96.16%, 3704 vs 3696 bytes):** replacing `tChanMask& level = levels[l];` and
  `tChanMask& split = levels[numLevels];` with direct `levels[l]` / `levels[numLevels]` accesses and moving
  `levels[numLevels].Weights[f] = 0.0f;` after `Total`/`Pending` eliminated the shifted `-0x8(s1)` strength reduction,
  aligned the entire `MEM_copy` loop and its caller-save spills (`-0x4dc0` → `-0x4df0` vs retail `-0x4e00`), and
  jumped `blend` from 90.21% to 95.54%. Computing `ax`, `ab = ax * a.y`, `qw`, `qz`, `qy` in `DecodeQuat` and storing
  `q->x, q->y, q->z, q->w` in field order pushed `blend` to **96.16%** (`getFrameRoot` 97.27% → 97.14%).
- **Differs:** one fewer caller-save quadword spill (`t5` vs `t6` reused across `MEM_copy` and `getFramePartData`,
  frame `-0x4df0` vs `-0x4e00`), and minor register numbering.
- **Needed:** the offset channels assigned member by member (lets w = 1 fold into the flip scale), a
  morphOffset local used for both morph pointers, the bone mask bit tested with `== 0` (no sign extension).
- **Tried:** a ternary for the morph pointer, a pointer walk for the morph blend, the priority declared apart,
  the level count as a loop variable.

## sound/musicsys: `__9cMusicSysiii14eSOUNDDEF_MODE` (99.29%)

Same behaviour. The only difference is the ADDTOFE test: retail loads 1 into v0 and branches with `bne`; ours
(through the `func_unknownIsSame(addToFE, 1)` inline) compares with `xori`/`bnez`. A plain `addToFE == 1` makes
the 1 one constant with the `1L << mNumSongs` shift and the `SongGroups[..][category] = 1` store, and that shared
DImode 1 is hoisted into s7 for the whole song loop (97.96%); retail loads 1 at each of the three uses.
2026-12-16 (manager): tried `1 == addToFE`, `switch` with one case, a bool local (99.29%), `== true`, the
category store as `true`, `1 << mNumSongs` (97.87%), the bit in an `unsigned long bit = 1` local (97.93%), and
`!= 1` with an else arm. No gain.

## bx/math3d: `fATan__Q22EA4Mathf` (96.84%)

Same behaviour. Only the first branch (x < -1) differs: retail fills the `bc1f` delay slot with the
`kASinCoeff1` load, so its first coefficient load sits above the compare; ours loads `kASinCoeff4` first,
after the branch. The function has no loop, so haifa schedules each block alone (no cross-block motion), and
the delay slot can only take an insn from before the branch.
2026-12-16 (manager): tried the coefficients read directly in the expression, `c0` declared after `t`, the
locals in reverse order (all 96.84%) and `c0` hoisted above the first compare (92.41%; it also changes the
float constants). The same pattern is in `fASin`.

## main/crowdman2d: `renderFlashes__11cCrowdMan2d` (93.56%)

Same calls and writes. The five draw-state masks now live in s3-s7 across the flash loop, with the
started flag saved around DrawSprite. Register choices and scheduling differ around the default state
copy, started flag, clamp, sort, layer and blend masks. Ours is 628 bytes against 632 with the trailing nop.
Earlier attempts varied the flag type, flash traversal, graphics pointer and setup helper. Retain the
per-stage SetTextureClamp(3, 0) for the separate AND and OR. Const masks gave 75.22%, unsigned masks
81.76%, and naming all shifted values gave 86-90%. An earlier clamp word load scored 93.66% but folded
away the retail AND with -13. The current version retains that operation.
2026-12-16 (manager): the writes, their order and the loop-hoisted masks in s3-s7 already match. Retail materialises -0xD, -0x3E1 and -0x7D right before each AND (what reload does for a constant pseudo it didn't keep), and 0x400000/-4 early; ours holds -0xD, -0x3E1 and -0x7D in a3-a5 from the top of the block and loads -4 late. Scheduling flags don't help (-fno-schedule-insns 77%, -fno-schedule-insns2 73%). Not tried further.

## goto kept: snd and realcore stream (opus-hard-1, goto clean-up 2026-12-12)

Matched functions keep their goto where no structured form (early return, break/continue, a flag, nested or combined
conditions, an inline helper; never do{}while(0)) still matched; each % below is the best structured attempt.
- snd/cmn/smemman `SNDMEMI_allocz` (MATCH with goto): retail jumps from the gap loop straight to the found block,
  past the above-the-last-allocation block. Tried: early returns with the found block in an inline helper (74.8%),
  break then retest the loop bound (88.6%) or the size (88.7%), a fits flag (89.9%), the end case moved into a
  `for (;;)` (75.1%), the whole search as an inline helper returning a bool (35.3%).
- snd/cmn/spktplay `SNDPKTPLAY_create` (MATCH with goto): break then test the slot (74.1%), handle set before the
  break (69.8%), handle = -1 sentinel (61.5%), the set-up as an inline helper returned from the loop (60.7%).
- snd/cmn/spktplay `SNDPKTPLAY_submit` (MATCH with goto): `return -13` (98.2%: jr ra where retail branches to the
  shared return), break then if/else (79.0%), a full flag (74.5%), the test in the loop condition (79.0%).
- snd/cmn/srender `SNDI_validrendermode` (MATCH with goto): `for` with `(*index)++` and continue (97.2%, the first
  test's branch is inverted: retail jumps forward on a kind match), the same with `if (result != 0) {} else continue`
  (97.2%), an else-if chain (81.9%), the result preset (69.6%), nested conditions (81.4%), `(*index)++; continue` in
  the while (80.1%).
- snd/cmn/sst `SNDSTRMI_isheld` (MATCH with goto, the `ready` exit): the ready block repeated (87.1%), one combined
  condition (87.1%), nested ifs falling into it (87.1%), the same with a combined first test (87.1%), a ready flag
  (71.7%), an inline is-buffered helper (70.3%).
- snd/cmn/stagpat `SNDBANKI_findfreekey` (MATCH with goto): `for (;;)` with a search loop and bound test (22.5%), a used
  flag in a do loop (38.2%), an inline key-used helper in the do condition (38.3%).
- snd/cmn/stagpat `SNDBANKI_playpatch` (MATCH with goto, the `stop` exit): break then skip the compaction on a
  negative result (98.7%: one extra `bltz` after the loop, retail jumps straight to the stop loop), a failed flag
  (94.7%), an inline stop helper with early returns (17.1%).
- Partials kept as they were (a structured form dropped them): snd/cmn/sst `SNDSTRMI_create` (break then test the
  slot: 94.7% to 87.0%), snd/ps2/snddrv `SNDPLATFORM_memalloc` (`if (length < size) return 0` 79.3%, a fits flag 77.0%;
  the same shape as SNDMEMI_allocz).
## Gotos kept in the goto clean-up (opus-hard-2, 2026-12-12)

No structured form keeps these functions' match (or percentage), so their gotos stay:
- input/inputparse `parseTerm__15cInputMapParser` (MATCH): the unary plus jumps back to the token switch. A
  `for (;;)` or `while (true)` around the switch with `continue` gives 99.71%: GCC aligns the loop head with a nop
  that retail does not have. Skipping leading pluses in a `while` before the switch gives 96.22%.
- main/memcard `UpdateReadingCard__17cMCOverlayManager` (MATCH): with no card and no poll for one, the goto skips the
  invalid-card test. A flag (95.48%), the load tail repeated in the branch (96.97%), the `& 1` test as
  `!(state & 8) && (state & 1)` (96.94%), one combined outer condition (95.99%) and a `loadNow` flag (96.35%) all
  lose it.
- mem/memcontain `MEM_findcontaining` (MATCH): the block walk is a goto loop, and the empty `do {} while (0)` before
  its label gives retail's loop-label alignment. `while (block != 0)`, a `for` over the blocks and `for (;;)` with
  an `if (block == 0) break;` all give 93.24% (no alignment nop).
- shape/cmn/shpsubs `SHAPE_findblock69` (MATCH): m2c's goto form. A `while` walk with an early return (53.04%) or a
  `break` (37.50%), a file-static walk helper (45.19%), retail's shape of a separate first test and a bottom-tested
  `do`/`while` (67.88%), and that with a separate next-block temporary (52.12%) do not match.
- util/huffread `HUFF_decompress__FPUcT0` (99.49%): EA's decoder enters the quick-decode `do`/`while` in the middle.
  The four jumps back to it from the 16-bit decoder are now `continue`s of the outer loop (still 99.49%); turning
  the entry jump into a rotated `for (;;)` with a `break` gives 95.71%, so that one goto stays.

## goto kept: w7 goto clean-up (2026-12-12)

The gotos still in src/ai/focusbox, src/lib/path and src/sound. Every structured form tried lost the match (or, for the
partial UpdateMusic, its percentage). The others in these files are converted.

- **ai/focusbox `update__9cFocusMan`** (MATCH; the goto is in the inlined focusVisitCell): `goto found` out of the
  box loop. Tried `break`, the found block inside the loop with `return`, a `for` with a test after it, a `while (!near)`
  loop, and an inline helper returning whether any box is near. Best 93.58%.
- **lib/path/pathcontrol `PATH_status__FiP10PATHSTATUS`** (MATCH): the `goto done` out of the request loop. Tried
  `break` with an `i >= NumRequests` / `i == NumRequests` test on the debug print, repeating the unlock-and-return, and
  an inline helper for the loop. Best 96.55%. The other goto, on a null track, is now a combined condition.
- **lib/path/pathinit `PATH_destroy__Fi`** (MATCH): `goto done` out of both loops, which keeps the project index. Tried
  `break` plus a `j < 24` test, a closed flag tested in the outer loop (two placements), the flag in the loop
  condition, and an inline helper taking the index by reference. Best 79.60%.
- **sound/soundsys `PATHI_serviceplayers__Fi`** (MATCH): `goto done` when a bank request has no time left. Tried an
  ended flag, an inline helper with the times by reference and by pointer, the slot stores repeated in an else, and the
  epilogue repeated before `continue`. Best 97.73%. (The same goto in pathxSND_getposition is converted: the slot
  stores repeated in an else.)
- **sound/ssxMusic `UpdateMusic__9cSSXAudio`** (98.80% partial): the two `goto have` after the air time is picked. Tried
  if/else chains with the 0.0f in each else, 0.0f set first, `!= MS_Air` first, an `air` bool, and an inline helper
  (two shapes). Best 98.20%.
