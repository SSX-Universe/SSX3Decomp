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
| sound/ssxSFX | `Lift__9cSSXAudioP6cRider` | 98.57% | equivalent | Same calls and stores. The volume clamp `max(min((int)(speed * 127), 127), 64)`: retail ends it `bnez a0, end; s7 = v (delay); s7 = 127` with the first `v < 127` test jumping to that final `s7 = 127`; ours makes the second min a conditional move (`s7 = 127; movn s7, v, a0`), 8 bytes shorter. Tried: the clamp on an `int` local (both tests become conditional moves), the whole expression as the macro argument, an if/else on the min, the PSP inline `getAudioSpeed_0_to_1()` as the argument (the current form; it gives retail's first two tests), a min statement before the clamp, `int twoPlayer`, the max as an if/else, a ternary and an if over a default of 64 with the min expanded in each arm (95.65–98.57%), and the clamp as `long`, with `127L`, on a named `int` and as `const int`. Retail's redundant second `v < 127` branch says the min is expanded twice; nothing tried keeps it a branch. 2026-12-12 (manager, 6 tries): the g++ `<?`/`>?` operators for both (96.41%), only the min (97.81%) or only the max (96.83%); MIN outside MAX (98.35%); the clamp in float (92.56%); a nested ternary on a raw local (96.83%). |
| sound/speechsys | `FindBank__15cSpeechInstancei` | 99.12% | equivalent | Same code and size. At the first unknownSlot1 call retail keeps gpSpeechSys in t0 and loads request->sampleOffset before mStream and Unknown8CC; ours uses a3 and loads it last. Tried 2026-12-12 (manager, 8 tries, DevvyDont's shape): a gpSpeechSys local before one or all three calls (99.12%), a bank slot pointer (99.02%), an offset local at the top (91.81%) or in the if (98.81%), a stream local (99.12%). Retyping Unknown8CC/8D0 as pointers needs casts in 18 other places, not tried. Also: Same code and size; registers and load order only. Before the three unknownSlot1 calls retail holds the cSpeechSys pointer in t0 (ours a3) and loads request->mOffset before mStream and Unknown8CC. Tried: a non-const request, a reference, request[0] and int-array indexing for the offset, an offset local (92%), int/unsigned/pointer/enum types for mOffset, C-style casts, &path[0], a lang local, declaring bank first, a shared MONITOR_Create after the branches (86%) or one unknownSlot1 call (83%); a return in each branch (kept) gives retail tail layout. 2026-12-10 (agent-1): a cSpeechSys* local loaded before each unknownSlot1 call (DevvyDont) and the handle declared outside the if: 99.12%. 2026-12-12 (opus-hard-1, DevvyDont //100% body): a kept `slot = &mBanks[bank]` / `mBanks + bank` pointer for both name reads plus a local for GetSpeechVolumeIdentifier (99.02%), and a fresh cSpeechSys local before each play call (99.02%); the play-call argument registers still differ. |
| realcore/file/ps2/filesys | `iFILESYS_ExecCommand` | 98.31% | equivalent | 2026-12-12 (manager, 10 tries): dequeuing with the Unknown30 store before the count decrement gives retail's load order (97.6% to 98.31%, kept). Left: in the open/exist case retail tests `name[0] == '|'` with a branch-likely that loads '|' in the delay slot and reloads handle->name for the strchr, where ours keeps name+0x10 in a register (the trailing nop is padding). Tried `*name == '|'`, `'|' == name[0]` (97.61%), type = 4 before the strchr (97.64%, 98.34% with the swap but a worse branch), `!= '|'` first (97.64%), type = 2 as the default (98.34%), length declared first (98.31%). |
| realcore/file/ps2/filesys | `iFILESYS_ExecCommand` | 98.31% | equivalent | 2026-12-12 (manager, 10 tries): dequeuing with the Unknown30 store before the count decrement gives retail's load order (97.6% to 98.31%, kept). Left: in the open/exist case retail tests `name[0] == '|'` with a branch-likely that loads '|' in the delay slot and reloads handle->name for the strchr, where ours keeps name+0x10 in a register (the trailing nop is padding). Tried `*name == '|'`, `'|' == name[0]` (97.61%), type = 4 before the strchr (97.64%, 98.34% with the swap but a worse branch), `!= '|'` first (97.64%), type = 2 as the default (98.34%), length declared first (98.31%). 2026-12-12 (opus-hard-1, DevvyDont //100%): retail reloads handle->name for the second strchr where ours reuses it (DevvyDont calls strchr through an asm-renamed plain declaration). A `bar` local with the type set before the subtraction (DevvyDont's order) and -fno-builtin on the unit give no change (98.31%). |
| fe/festatecharequip | `buildItemList__17cFEStateCharEquipi` | 98.98% | equivalent | Register allocation only: retail gives the profile s3 and &mItems s4, the first loop's counter s5 and the item copy s6; ours swaps both pairs. Tried 2026-12-12 (manager): MEM_fill before the count store (96.76%), the profile fetched before the database (93.04%), `&mItems[0]` and declarations at the top (98.98%). DevvyDont matches it only with a FAKEMATCH (duplicated `if (self) {...} else {...}` arms in the second loop that stretch a live range); their plain form is 99.01%. Also: Callee-saved register names only: retail has the profile in s3 and the mItems address in s4 (ours s4/s3), and the store-mode loop counter and mItems base in s5/s6 (ours s6/s5). Matching loop shape: both loops as index for loops, the store-mode add guarded by `!(flags & 0x20) ? (entry->Unknown2 & 2) : hasOwnedItems(...)`. Tried: MEM_fill(&mItems), split declarations of profile and count, no equipping local, loop 1 as one || condition (fixes the registers but hoists the -1 compare constant into s8: 95.19%), loop 1 as a ternary, nested ifs or goto; earlier: pointer and countdown loops in eight forms |
| sound/ssxMusic | `UpdateMusic__9cSSXAudio` | 98.80% | equivalent | Same code and size. Retail gives the inlined isSimDone flag a1 and the AirPredictor copy a2 (ours the reverse), and the two level clamps use fv1 where ours uses fv0 (max.s scheduled earlier). Tried 2026-12-12 (manager, 9 tries, DevvyDont's shape): a done local, DevvyDont's `int state; int done = 0; if (...) done = 1` and a bool form (98.80%); a predictor local (98.57%); `level` as char (98.80%), int (96.36%), short (97.96%), unsigned char (96.92%). Also: First written 2026-12-10 from the DevvyDont body (cSSXAudio_UpdateAirTimeVolume): same size (1152 bytes), calls, stores and branches. Left: register allocation only: the sim-done flag and the air predictor swap a1/a2, and retail fills the volume clamp's max.s into the branch delay slot where ours puts the 127 load, with the two level clamps using fv1 where ours uses fv0. Tried: isSimDone() and the explicit SimState test (same), a named predictor local (98.57%), the volume as its own variable (98.95% at 1156 bytes), chained or in-place clamps, a separate raw level, and `max` declared before the ratio. |
| util/menu | `render__14cGraphMenuItemRC5tRect` | 97.05% | equivalent | Same code and size. Ours keeps %hi(kGraphLineColor) in s7 from the plot-box setup on (an extra saved register, frame 0x10 bigger); retail builds it with lui right before the curve colour loop. Tried 2026-12-12 (manager, 8 tries): non-const colour externs, a pointer in setGraphColour, scoped loop counters (all 97.05%); the colour loop written inline (92.87%), a pointer walk (92.70%), the colour by value (78.89%), the colour set before SetDrawLayer (86.57%). DevvyDont's body is not a matching reference (it never stores the line positions). 2026-12-12 DevvyDont's //100% form: line strips through TheGraphicsMan and draw state through GrMan, non-const colour externs, and the colour loops written out at each site (92.87%/82.02%): no gain; ours keeps %hi(kGraphLineColor) in s7 from early on, so the frame is 0x10 bigger. |
| sound/musicsys | `__9cMusicSysiii14eSOUNDDEF_MODE` | 97.94% | equivalent | The cMusicSys constructor (was func_002B28C0). Same operations; only register allocation differs: retail keeps %hi("GLOBAL") (D_004A3570) in s8 from the top of the body, CSE'd for both FindSection and the strcasecmp in the song loop, and rematerializes the constant 1; ours keeps 1 in s7 (shift, ADDTOFE compare, CATEGORY store), so 0x420 moves to s8 and the GLOBAL high part is recomputed. The compiler-generated virtual-base setup and stack vtables match. Tried: a local for the GLOBAL pointer (at the top and before the parser), `section` starting as GLOBAL, a sized extern (goes gp-relative), non-const externs, 1UL / cast / local mask, for/while/break forms of both parser loops, statement order around rewind. `*DisplaySongName[i] = *D_004A35A8` (non-const extern) gives retail's single-pointer init loop; `Songs[i] = song` after the new gives its store order. Also: The ADDTOFE test goes through a unit-local inline equality, which stops the constant 1 being held in s7 and gives retail's registers throughout (97.94% before). Left: that test itself compiles to `xori; bnez` where retail has `li v0, 1; bne`; and retail's cBankMonitor vtable is still the unnamed D_00483B48. Tried for the test: plain, switch, ternary, casts, a const local and other helper operand orders (all hoist the 1 again or give xori); changing the shift or the category store has no effect. |
| be/beintsavefile | `loadSaveGame__16cBESaveInterfacePc` | 96.94% | equivalent | Same reads, copies and calls. Retail keeps the pointer past the options (`in + 0x288`) in s1, the parameter's old register, and copies it back to s0 after the copy loop, with the `%hi(highScores)` in s2; ours puts it in a0 and uses two saved registers. Tried (4): `in += size` on a local, the first copy from `data` with `data += size; in = data` (91.65%), `data += size; in = data` after copying from `in` (96.94%), and the plain `getThis()->discard()` calls (93.96%; the reused `cBEInterface*` local is what gives retail's `daddu a1, v0`). The matched neighbours: generateSaveGame needs the high-score size in an `int` local (retail calls memcpy there), generateSaveProfile and loadSaveProfile copy the character ID with a 1-byte memcpy |
| be/bedbprofile | `updateMedalStats__16cBECharProfileDB13eBELocationID12eBEGameEventi` | 97.79% | equivalent | Callee-saved register names only: retail has this in s1 and the medal in s2 (ours the other way round). Same instructions otherwise. Tried: nested and early-return forms, count pointer forms, counts as a struct array (best) |
| visualfx/boardwakefx | `update__12cBoardWakeFX` | 97.80% | equivalent | DevvyDont port with a local cWakeParams (w7) and the double-evaluating MIN/MAX speed clamp. The clamp needs the limit as `kph2cps(60.0f)` (path/pathsys.h): with a plain 1666.67f g++ folds the MAX test and CSEs the second length (94.01%). Same size now; only registers differ: the three board rows for the spray position build their addresses as index + base (retail base + index), and the fMin/bracket temporaries of the turn use other float registers. Tried: one const t4Matrix& per row, before the expression (94.99%) or in its own block (96.68%); a t4Matrix* local (96.53%); the forward row through a reference (kept, +0.1%); grow before fade (kept, 97.60% from 96.65%); `>` exit test, a line reference; 64 MIN/MAX spellings and argument orders (all 93.4-94.2% without kph2cps) |
| visualfx/sunfx | `Process__8cSunHaloR9tViewInfoi` | 99.48% | equivalent | Only stack slots: retail puts the sun position (and the transform result) at sp+0x10 and the getOffset/negation temporaries at 0x20/0x30, ours the other way round. Tried: sunPos declared after camPos, sunPos as the transform result, both declared first, a block for the transform, a by-value or by-reference helper, one expression; 2026-12-09 (opus-2): retail has camPos at 0x0, the transform result and the sun position sharing 0x10, and the negation temporaries at 0x20/0x30. One vector for result and sun position 98.10% (97.66% uninitialised, 97.11% as one expression); both vectors declared before `camPos = -getOffset()` 89.44% (98.09% without the copy); a `const t4Vector&` to the negation 90.46%; result declared early 90.71%; the negation and transform in a block with a separate offset 99.50% (not kept) 2026-12-10 (agent-1): DevvyDont's layout (camPos and sunPos declared first, the transform written into sunPos, camPos = sunPos with w 1, sunPos reassigned): 98.09% with the 4-float constructor, 99.38% with component stores, 99.39% with the negation in an inner block. 2026-12-12 (w7, DevvyDont //100% shape): the negation in a block into a pre-declared camPos (99.50%), plus sunPos built by components or assigned (99.50%), sunPos declared up front as well (99.35%), sunPos by components (99.48%) or declared at the top (98.71%), the matrix product written into sunPos through a reference (90.75%, 89.44%). |
| visualfx/lensfx | `DrawLens__10cLensFxMani` | 97.61% | equivalent | A `cSunHalo* sun = mSunHalo[0]` local gives retail's this + 0x6070 before the view offset (93.47% with `(mSunHalo[0] + view)`). Left: the halo loop forms the object pointer as (this + 0x68) + view*0x3000 and the mbOnScreen pointer as (view*0x3000 + 0x94) + this; ours the other way round. Tried with the sun local: a row pointer (78.33%), a `cLightHalo (*)[256]` local for both or either use (85.62-93.94%), pointer forms for the flag or the Render call (no change); earlier: inline accessors and other array shapes 2026-12-09 (agent-1): a `cLightHalo* halo = &mLightHalo[0][view][i]` local declared before the flag test and used for Render gives retail's loop registers (97.92%, below the partial bar; the same with `mLightHalo[0][view] + i`, a separate flag local, `!= 0`, `(*mLightHalo)` or a lights row pointer for the flag), but the two bases stay swapped. The flag through that pointer or a reference 83.38% (228 bytes); a lights row pointer for the halo 94.17%; an `int* num` count pointer 90.33-93.59%; while, continue, `!= 0`, `(mLightHalo[0][view] + i)` and `(*mLightHalo)` without the halo local 97.61%. |
| fe/ferider | `updateModelsLoad__8cFERider` | 98.47% | equivalent | Only getBolt's `index * 0x38 + base`: retail loads the table pointer before the multiply and keeps the index in a0, ours loads it after with the index in v1. The first loop needs its slot pointer taken inside the body (`&career->Unknown290[i]`); that gives retail's reload of the spilled career pointer. Tried for the rest: getBoltAt as `mpCharBolts + index`, `index + mpCharBolts`, a ternary (93.87%), the test inverted (93.87%), a local table pointer, and in the caller a local database pointer (96.83%), a local index, and getBoltAt called directly. 2026-12-11 (w2): getBoltIndex then an if on the index with a byte-offset add, a table local or unsigned index (all 87.58: the if form loses the inline's early return), a db local with getBoltAt(getBoltIndex()), bolt declared then assigned, an int cast on the bolt id (98.47 each). No gain. 2026-12-12 (w2): getBolt as two free inlines of the database pointer, as DevvyDont's //100% body writes it (getEnt/getEntK): 98.47, no change. |
| render/irradiance | `AddDirectional__11cIrradianceffffRC8t3Vector` | 54.19% | equivalent | Same arithmetic and constants. The nine SH projections per channel (0.282095, 0.488603, 1.092548, 0.315392, 0.546274) are stored to a stack array, and the cosine-lobe factors (0.858086, 1.023328, 0.886227, 0.247708, 0.429043, 0.743125) fold them into the ten rows. With the source using the constants in retail's literal-pool order, all 11 are hoisted in the same order. What's left is register allocation: retail moves x to $f16, keeps scale and x^2-y^2 in callee-saved registers (11 saved; ours 9), reloads sh[0] from the stack, and addresses rows 0 and 1..6 through two stepped pointers. Tried: the rows through Row(k), a stepped channel pointer, the array outside the loop, the scaled terms as separate locals (38.31%), and the natural sh store order |
| render/irradiance | `Rotate__11cIrradianceRC8t3Matrixii` | 57.06% | equivalent | Rotation of the lighting of channels first to last: rows 7..9 as a vector (M v), rows 1..6 as the quadratic form (M Q M^T). Every term and its order of addition were taken from retail's instructions. What's left is register allocation and scheduling: retail's frame is 0xA0 (ours 0xB0) and it spills fewer subproducts. Tried: matrix locals by row or column and const, row loads in retail's order, the linear rows first, doubled values as locals. No PSP copy of it. |
| fe/ovstateeventresults | `onCreateScreen__30cOVState_PEAKCHALLENGE_RESULTS` | 97.99% | equivalent | Register allocation (retail keeps event-6 late in s7, human in s8) and the 0..3 medal test: retail is a four-compare chain (`beqz`, `== 1`, `== 2`, `!= 3`) over one body, ours folds to one range test (sltiu 4). Writing the help text's time/score test as `event - 6` again instead of the `kind` local gave 95.62%. Tried for the chain: `medal == 0 \|\| medal == 1 \|\| ...` on a local, on the array element, nested, negated and on a local enum (all fold), an else-if chain or a switch with the body repeated per case (92.53–94.93%, not merged back), and a volatile local (95.94% but 32 bytes longer). 2026-12-11 (w2): 95.78% -> 98.15% with the 0..3 medal test as four separate `if (medal == N) goto won;` statements (fold-const cannot merge separate statements into the sltiu range); retail's beqz/==1/==2/!=3 chain now matches. Left: retail moves the help text pointer into s0 in the beqz delay slot and builds the ranking address in a0; ours moves it first and uses v0. Tried for that: iRanking[human] in every test, an unsigned medal, help and medal declared before assignment (98.15% each); also nested won bools (97.14%) and a fall-through switch (95.51%). 2026-12-12 (w2): the medal chain's gotos replaced (no-goto rule) by the place read through an inline call in an || chain, as CheatToggle does it (97.99, same as the goto form); a bool helper with separate returns 95.41. DevvyDont's //100% body uses goto for it. Left: the place load's registers (retail a0, ours v1) and where s0 takes the help text. Also: the help text kept as cUIThing* and cast at each call, and the last test as `!(... != 3)` (97.99 each); the place in an int local, which folds the chain to a range test (95.62). |
| camera/camera | `updateCamMat__7cCamera` | 95.2% | equivalent | 2026-12-10: 95.2% with the register-based translate (was 93.67%). 2026-12-09: 95.15% before 6bd2bfa6c (12-07) made t4Matrix::translate take the offset row as an input operand; GCC now also keeps the CamMat row addresses this+0x50/0x60/0x70 in two more saved registers (1620 bytes against 1584). Tried under it: tPose::setIdentity (PSP name), t4Matrix& locals, the PSP translate expression, offset locals (93.02-93.67%). Before: Same logic, calls and stack layout. Retail keeps sp+0x20 (the getPose/rotation temp slot) in s2 from the prologue and copies the 0.0/1.0 identity constants into the blend loop (mov.s); ours rematerialises the address, and the float and s registers shift from there. The inlined view matrix starts from D_004C53A0, the racealgorithms axis-swap matrix, as in retail. Tried: the PSP translate(t4Vector(-t3Vector(Pose.P), 1.0f)) expression (95.12%; the named locals stay), tPose pose at function scope or per iteration, a block around the inlined updateCamMat, t4Vector(0, 0, 0, 1) for the identity, a 1.0f local, a by-value blend helper (same score as the explicit locals), the two w stores swapped, totalWeight per loop (91.98%) |
| camera/race/racealgorithms | `updateDropWithSpeed__21cLookAtChaseAlgorithmRC11cChaseSetupfffff` | 98.20% | equivalent | Float register choice only: the speed-factor block uses ft1/ft2 for fastSpeed and the shared 0.0f where ours uses ft0/ft1 (see the racealgorithms details) 2026-12-12 (manager, 13 tries incl. DevvyDont's shape): a 0.0f local, inline kph2cps constants with no locals, `>=` tests, a clampLow helper (all 98.20%); factor initialised to 0 (95.70%), fastSpeed first (95.78%), an if clamp (85.88%), `>?` (74.11%), fMax (86.31%), reordered factor tests (84.51%), a reversed ternary (87.81%). 2026-12-12 (w7, DevvyDont //100% shape): retail's float registers are numbered one higher (0.0 in ft2, kph2cps(30) in ft1). All 98.20%: DevvyDont's shape (no speed locals, `>= kph2cps(30)`, the smoothed drop as one expression stored then subtracted), it with our tail or `kph2cps(30) <=`, the zero clamp as an if, `>?`, `< 0 ? 0 :` and `>= 0 ? :`; the zAxis reference inlined. |
| camera/race/racealgorithms | `updateHalfPipeCam__21cLookAtChaseAlgorithmRC11cChaseSetupf` | 99.64% | equivalent | Store order of two assigned vector results (HalfPipeFullOut and HalfPipeRotator against their return temporaries); which product register the shared angleInRadians inline uses for (a.a)(b.b) (retail keeps the inbound look's; the (b.b)(a.a) form fixes it but breaks calcPitchHeading); two float registers in the inlined tquat::setAxisAngle. Tried assignment expressions, scoped and named quaternion temporaries, locals in the helper and both argument orders 2026-12-12 (w7, DevvyDont //100% shape): `ZAxis * 100.0f` (99.67%); angleInRadians written out in the function as (in.in)(ex.ex) (99.67%) or (ex.ex)(in.in) (99.68%: retail's load order, but the mul.s operands stay swapped); aa/bb locals (99.67%), a len2 local (99.68%), a rotator temporary (99.68%). Not kept. |
| luno/lunotable | `set__Q24luno10cLunoTableRCQ24luno8cLunoVarT1` | 94.18% | scheduling | retail needs saved registers s0-s4, ours s0-s5 (12 bytes more); code is the same (task 4806) 2026-12-12 (opus-hard-1): DevvyDont's //100% body needs a `do { ... } while (0)` around the chained entry's data clear (FAKEMATCH) and the entry construction spelled out by hand; not ported. |
| ai/motion/wipeoutmotion | `resolveItemMotion__14cWipeoutMotion` | 98.85% | equivalent | Same size as retail. The only difference: -fforce-addr keeps the address of the temporary used by the first push (sp+0x3E0) in s0 and reuses it for the applyForce argument of the bounce, so retail's two argument set-ups come out in the other order. `push = ...` as an assignment removes the reuse but adds a temporary; an if block around the rest, other multiply orders, a reference or direct-init for push, a local for the timer rate and an inline board move did not help. |
| ai/motion/wipeoutmotion | `stepGroundMotion__14cWipeoutMotion` | 99.08% | equivalent | Same size as retail. Two spots differ: in the applyForce call on the ground instance, retail keeps the active node in a4 with a plain beqz and sets the info argument in the delay slot, where ours keeps it in a1 behind a beqzl; and the call's argument set-up is scheduled differently around the force temporary. Tried: `info.Inst && info.Inst->m_pActiveNode`, an assignment in the condition, a named force or change vector (all 97.99-99.08%). The patch reset test goes through a short parameter (PSP tIntersectInfo::isPatchResetSurface(short)), which gives retail's lh |
| intersect/overlaplist | `gettyped__12cOverlapListRC9tBoundBox` | 99.98% | equivalent | Same code; only the stack slots of four spilled octant addresses differ (retail 0x18-0x24 in one order, ours two pairs swapped). Tried: either order of the two invalidating stores, deletecount after the callback, a local nash pointer 2026-12-12 (w7): the spilled addresses are Nash::query's octants 4-7 (this+0x50..0x8C). The two invalidating stores swapped, a temporary callback, deletecount after the callback, a while-loop callback body (99.98%); the stores before the query (0%), typed[number] = ...; number++ (94.25%), a local count (97.04%). |
| intersect/overlaplist | `getpatchesandinstances__12cOverlapListRC9tBoundBox` | 99.99% | equivalent | Same code; only the stack slots of four spilled octant addresses are rotated (retail 0x28-0x34, ours starts at 0x34) |
| main/memcard | `SetState__17cMCOverlayManager22tMCOverlayManagerState` | 93.17% | equivalent | Only the kMCOverlay_CreateFile case: in the Settings branch our allocator swaps the registers of format and mFileName (s1/s2), so it keeps mFileName in one more saved register (frame 0x670, not 0x660) and the three sprintf tails are not cross-jumped into one. Every other case matches, in retail's case order (not enum order). Tried: a single sprintf after the if/else with argument locals (91.80%), a switch on mFileType (92.07%), a local mFileName pointer (91.83%), &mFileName[0], buffers at function scope, all six buffer declaration orders. 2026-12-06, from the RTL dumps: the extra register is the copy PRE makes for `this + 0x134`. The address is computed in each arm and again for CreateFileSlot, so gcse puts `shared = this + 0x134` at the end of each arm; cse2 turns that into a copy of the arm's register and sched1 moves the copy up above the sprintf, where both are live. Retail has no copy (one register, s2, in the arms and the tail), which is what you get when the copy sits right after the arm's computation. Tried: the four tail statements written in each arm (frame 0x660 and retail's registers, but the tails are only merged at the last call: 86.47%), and a local pointer set in each arm (frame 0x660, but this/pointer and format/prefix swap registers) |
| main/gamerender | `renderVideo__5cGame` | 90.89% | equivalent | Same calls and draw state bits. Retail hoists the depth test, alpha test, alpha ref and draw layer masks into saved registers before the view loop (frame 0xE0); ours hoists the first two per-context masks instead (frame 0xB0). The per-context blendMode(7, 1) and clampMode(3, 1) setters give the unfolded masks (87.74% with direct bit writes). Also tried: the cGraphicsMan SetBlendMode/SetTextureClamp forms, a while loop, a cached cGraphicsMan pointer. Also: Same calls, stores and order. Retail keeps the draw-state masks in saved registers across the view loop (s3-s7 and fp); ours reloads them inside the loop, so the frame is 0x90 instead of 0xE0. After the loop only register names differ. |
| main/gamerender | `render__5cGame` | 94.42% | equivalent | Same calls and draw-state bits, same frame (0x83E0); 92 bytes shorter. Inside the view loop retail hoists the pixel-test masks (~0x1800000, ~0xFFF00FFF, ~0x300000) and spills them to the stack at 0x8314/0x8318(sp); ours keeps them in s6-s8. DevvyDont's //100% body (2026-12-12) writes the bound box corners out and uses raw vtable slots (RETAIL_VTABLES) for StreamFocusRender and SetViewportWindow; not ported (large, and its vtable form isn't portable C++). |
| fe/festatebigradio | `updatePlayListCheckMarks__19cFEStateRequestLine` | 88.76% | equivalent | **MATCHES with -g** (flag on hold; see docs/notes/compiler_versions.md). Same size; only the row test block differs: ours schedules `li a1,1` and the loop increment above the branch and keeps the icon in a2 (retail a3). Tried: index local, the sum written twice, reversed compare, swapped operands, continue form, a song getter, unsigned song, setVisible before reading the song (worse) 2026-12-12 (opus-hard-2): no source form moves it (all 88.76%): DevvyDont's body (a this copy, `int i` outside the loop, int setVisible arguments, shift-and-mask song tests), the PSP form without the `index` local, and setVisible(int) in uithing.h. Consistent with the -g note. |
| object/flexbridgenode | `setupGrid__15cFlexBridgeNode` | 99.74% | equivalent | Same code and frame; only the stack slots of four spilled values are rotated (retail: &BoundBox 0xF0, &colours 0xF4, numFaces-1 0xF8, &oldBox 0xFC; ours puts &BoundBox last). Tried (12): a BoundBox pointer taken early, oldBox declared first or assigned later, a lastFace local, the local arrays in other orders or declared later, the pad inline or BoundBox.expand, the node from the instance local, numVerts/numFaces/graphicsMan in other orders, the grid pointers declared apart 2026-12-12 (w7, DevvyDont //100% shape): numVerts before numFaces, vert++ before index += 6, `t4Vector*&` references for Verts/FaceNorms, an Instance copy for the movenode node, `if (p) delete[]`, C casts, box corners from components (all 99.74%); `MinPoint = MinPoint - pad` (98.09%). Its local vector structs with `const float&` operator* were not ported (ours stay t3Vector/t2Vector/tARGB). |
| fe/festatecharequip | `onWidgetMenu__17cFEStateCharEquipP7cUIMenuUiUi` | 97.65% | equivalent | Register choice only in event 6: retail keeps the selected index in a0 and the item in a1, ours the other way round. Tried: no item local, the item declared first, a menu local, a function-scope index, a default label before the case 2026-12-11 (w2): same instructions (size gap is the alignment nop); a0/a1/a2 swapped for selected, the entry and the row-width sum. Tried: mItems[selected] re-read instead of an entry local, a row local (97.65 each), mMode == 1 inline (96.32), a signed char selected (97.06). No gain. 2026-12-12 (w2, DevvyDont's //100% form): a menu local read for mScrollItemCurrent and the scroll offset, the row test written `gMaxRowWidth >= ...`, the price test as `cost >= mPrice` break, no index local (item cast in place), and these together: all 97.65; the mode test without the bool local 96.32. |
| fe/festatecharequip | `__17cFEStateCharEquipP9cUIEnginecbT3` | 97.60% | equivalent | 2026-12-11 (h1): 97.57% (was 85.79%) with the texture lookups through cUIEngine::getElement (retail keeps the engine in s0 and adds 0x58 after the hash call), mStoreNum assigned in each switch case (a store local lets GCC merge the equal cases; retail keeps all five bodies), and mCharPos.w set before mBoardPos.w. Left: the zero stores to mNumItems/Unknown960/mLoaded and the run of -1 stores are scheduled in another order. Tried for those: mPreviewTexture = -1 at each position of the run, mNumItems and Unknown960 swapped, a store local initialised to 1 or without default (93.8%). Earlier: mpEngine/getEngine(), an engine local, a hash local, a file-static lookup helper, store-run reorderings, the vector stores in three orders, a path local before the file-manager call 2026-12-11 (w2): same instructions (the 4-byte size gap is retail's alignment nop); only store scheduling (retail puts the mNumItems/Unknown960/mLoaded stores after the gRootBoltFolder load, and the -1 stores in field order from mOldPreviewTexture). Tried: those three stores moved next to MEM_fill (97.51), mPreviewTexture first, mCameraState first, chained mPreviewTexture = mPreviewSlot = -1 (97.57 each). No gain. 2026-12-12 (w2): the -1 run in DevvyDont's order (Unknown95C, mFileSlot, mIconTexture, mPreviewSlot, mPreviewTexture, mOldPreviewTexture, then mCameraState = 1) now schedules as retail (97.60). Left: the mNumItems/Unknown960/mLoaded zero stores, which retail puts after the MEM_fill argument set-up. Tried: the three just before MEM_fill or after mBoardRotation (97.54), before the mode test (94.87), mLoaded before Unknown960 (97.60); mCharPos.w/mBoardPos.w orders (97.52-97.60). |
| bx/math3d | `fATan__Q22EA4Mathf` | 96.84% | equivalent | Only the x < -1 branch differs, in scheduling: retail loads the first coefficient in the bc1f delay slot, the compiled code the last one. Tried: inline Horner forms, coefficient locals per branch and at the top, all 24 declaration orders, six forms of that return |
| bx/math3d | `fASin__Q22EA4Mathf` | 96.31% | equivalent | The same delay-slot difference as fATan, in the x < -1/sqrt(2) branch: retail loads the first coefficient (D_004A3EE0) in the bc1f delay slot, ours the last. Tried: t first, an x*x local, no coefficient locals, a 1.0f local |
| ai/rider | `doLegIK__6cRiderRQ26cRider8tLegInfoRC5tPosef` | 99.67% | equivalent | Stack slots only: retail reuses the knee quaternion's slot (sp+0x30) for the later temporaries (kneeFoot - thigh, the normalised vectors); ours keeps them 0x10-0x30 higher. 2026-12-11 (h1): the PSP's tPose::xform on the knee pose (`kneeWorld.xform(t4Vector(calfLength, 0, 0, 1))`) brings the frame to retail's 0x1B0 (99.52% -> 99.67%). Tried: a block-scoped bend, setAxisAngle straight on knee.Q (99.14%), a static inline returning the quaternion (99.21%, slots shift the other way), a legDir local, no kneeFoot/calfEnd locals, two unit-vector locals, reusing bend for the turn 2026-12-12 (w7, DevvyDont //100% shape): a named dir = kneeFoot - thigh->P (98.54%), dir straight from the xform (99.63%), no kneeFoot local (99.50%), turn * thigh->Q without the tquat copy (99.17%), the -pi/2 at the setAxisAngle call (99.67%), no kneeWorld local (98.51%), a calfEnd point local (99.52%), a footDir local (95.53%). |
| ai/rider | `loadRider__6cRider` | 97.85% | equivalent | The rider load state machine (no DevvyDont body; written from retail with the PSP names). Same size within a word, calls and constants. Left: stack slots in the case 6 posing (retail builds the inverted board pose in a temporary at 0xD0 and copies it, putting the operator* temporaries 0x30 higher; it also keeps the &BoundBox and array addresses in two more spill slots), the two identity poses stored in the other order, and register naming in the second loader loop. Tried: the board pose assigned instead of initialised, the inverse rotation kept in a named local, the poses filled in a loop or reverse order, the arrays at case scope or inside the posing block. The inverse rotations here copy the quaternion then negate it (retail stores the original x, y and w first), so they use a local invertRotation, not tquat::invert. 2026-12-12 (w7), no gain on the second loader loop (retail keeps &loader->DataPtr as s1+0x104 per call and a 1 in s7; ours strength-reduces the pointer): isLoadDone by reference, its body written inline (97.33%), the loader indexed in the call, and `loaded` as an expression, an int, or a ternary (97.60%). |
| main/sectionman | `activate__11cSectionMan13eBELocationID15eSectionManMode` | 98.23% | equivalent | Only the `sky != 49` test after setSky differs: retail does `xori v0,s6,0x31; beqz`, ours `li v0,0x31; beq` (one instruction shorter). Everything else matches with `int sky = 49; if (...)`, which may help load too. Tried: bool and int locals, inline predicates, `sky ^ 49`, `== false` forms and ternary sky declarations; separate locals get hoisted above the loop 2026-12-06 (8 more): `sky ^ 49`, `(sky != 49) != 0` and eBESectionID casts fold back to `li`/`beq` (98.23%); a bool local or an inline bool helper does give `xori`, but GCC computes it right after `sky` is set and spills newMode (92.93%), where retail computes it after setSky. |
| main/sectionman | `load__11cSectionMan13eBELocationID15eSectionManMode` | 98.17% | equivalent | The sky default as `int sky = 49; if (id >= 0) sky = id;` (the PSP build shape, 2026-12-09, was 92.90% with a ternary) gives retail's registers. Left: the sky test: retail has `xori v0, s6, 0x31; beqz` (476 bytes against 480), ours `li v0, 0x31; beq`. Tried for the test: a bool or int local before the `if` (92.69%, right size, but GCC computes it where sky is set and spills newMode), the bool declared before the unload loop (91.03%) or after mbLocationIsActivated (90.90%), `!noSky`, `sky - 49`, `sky ^ 49`, `!(sky == 49)`, `(sky != 49) != false` (98.17%). Tried for the default: a skyID local with a ternary or an if, `sky < 0 ? 49` on the read value, `>= 0 ?` ternary (92.90%; skyID with the if gives 98.17%); earlier: mode in place or a new variable |
| main/gamestate | `preloadUpdate__18cGFTrackStartState` | 98.96% | equivalent | One scheduling difference: in the else branch of the first-time back-country video, retail loads ScriptEngine after `li 31` (just before `li 30; movn` for `location == 15 ? 30 : 31`), ours before it. The lists-loaded flag matches as a `long` set in nested ifs through an inline `state == 1` helper (DevvyDont's form); the event range needs its bounds in locals at the top of the case. Tried for the ternary: a local, if/else assignment both ways, `(location != 15) + 30`; if/else calls (96.43%). 2026-12-12 (opus-hard-2): `location != 15 ? 31 : 30` (98.76%), `31 - (location == 15)` (98.96%). |
| main/gamestate | `update__18cGFUserSelectState` | 99.27% | equivalent | Only the mMode read after the inlined cPauseState::pop(): retail loads it again for the lodge test, ours keeps the value loaded for the pause-menu test in a2. The pause-menu test needs a bool local to get retail's `xori`; the map style flag must be declared before the interface lookup. Tried: bool locals for both tests, a switch for the first, mMode as int or as the PSP enum. 2026-12-07: the cause is in cse (cse_end_of_basic_block / invalidate_skipped_set): it reuses the first mMode load after the `if` only when it can skip the block, and it gives up when the block holds a store that is in a struct, goes through a pointer or reference or has a varying address (or a call, or the join label has a second use). Stores to the static scalars StackIdx and Flags do not count. pop() with an indirect store (`int& idx = StackIdx; idx--;`) makes this function MATCH but breaks 7 callers that match today; pop() as `StackIdx--; set(Stack[StackIdx]);` gives the reload (99.60%) but breaks 12. So pop() stays as it is and the extra store belongs to this block in the PS2 source (PSP has a plain `if (mMode != 1) pop();`, no bool). set() is a game.h inline on the PS2 (its copy is at 0x244240, called only from the cGame constructor). Also tried: the flag built from false or true (97.91%, 98.19%), `(cond) == false` (98.47%), do-while with break (99.44%), a ternary, and the PSP pop() shape with `old = Stack[StackIdx--]` and a return value (no change). 2026-12-10 (agent-1): DevvyDont's `eUserSelectStatus ns` local set per case with one `mCurrState = ns` at the end 99.32%; with their lodge early-out and a mode local in the first case, no change. DevvyDont gets the reload by reading mMode through an `int*` local. |
| fe/festatenetaccount | `challengePlayer__11cFEStateNetPCcP8cUIStateUii` | 95.60% | equivalent | Only the order of four instructions around the cBXString temporary: retail stores D_004A4E8C before the constructor call and sets its this in the delay slot; ours the reverse. Tried the store before and after taking the lobby pointer, inline setters and a const reference temporary 2026-12-12 (w2, DevvyDont //100% body): left is the order of the gNumAIRidersToPreselect store and the cBXString constructor call (retail stores into the jal's delay slot path the other way round). Tried: the lobby pointer and store outside the string's block, as DevvyDont has it (95.61, no change), assigning a temporary cBXString (86.93). |
| fe/festatenetchallenge | `setRankedSettings__22cFEStateChallengePopupb` | 94.50% | equivalent | Same code; at the end retail loads the AI count (D_004A4E8C) before the list box pointer, ours after. Tried: the count in an `unsigned char` or `int` local, a cast, one call after the if/else with a count local (83.80%), an early return (81.90%) and the test inverted. 2026-12-12 (w2, DevvyDont //100% body, its setOptionListBoxes): left is the last call's argument order (retail loads gNumAIRidersToPreselect before this->Unknown6E0 and puts the list-box load in the delay slot; ours the other way round) and the alignment nop. Tried: the ranked case as an early return (DevvyDont's form), the point-icon bit through an int local of the rules word (needs a Flags view of the bitfield word; not built), an int local for the AI count, early return plus that local (94.50 each), the event test inverted (81.90). |
| object/crowdman3d | `removeSection__13tCrowd3DBlockUi` | 95.76% | equivalent | The inlined remove() loop: retail forms the slot pointer inside the outer loop, ours hoists it and saves one more register (frame 0x80, ours 0x90). Comparing m_ID by hand gives 92.8% but breaks remove, which shares remove(). Tried a by-reference parameter, continue, a local ID 2026-12-10 (w5): the instance ID copied into a local before the empty and section tests (85.22% -> 95.76%); a reference local gives 93.06% at the right size, tResourceID::Invalid() forms 87-90%. 2026-12-12 (manager, 10 tries): retail tests a loaded copy of the ID (slot address i*8 + this) and then reads the section byte and the ID for remove() from memory again through this + i*8, so the source has two different address expressions. The ID local for the test with the section (and remove) from Instances[i], this->Instances[i] or Instances + i gives retail's size (93.14%, 344 bytes); Instances[i].Id throughout (85.22%), `!= Invalid()` (87.31%), `!= 0xFFFFFFFF` (76.88%), nested ifs (85.22%), remove(Instances[i].Id) only (95.76%), an instance pointer after the test (84.90%). 2026-12-12 (w7), no gain: retail tests the word, byte-loads m_Section from Instances[i] and reloads the id for remove. Reading Instances[i].Id directly (85.22%, 24 bytes bigger: &Instances[0] is hoisted), the id local for the test with Instances[i] for the section or remove (93.14%), a const reference (93.06%), a tCrowd3DInstance& (93.06%), nested ifs (85.22%), and the id for the test plus remove(Instances[i].Id) (95.76%). |
| wscript/wscriptman | `doOnCollideScript__11cWScriptManPC12tCollideInfoPC14tIntersectInfoP6cBeing` | 99.89% | equivalent | Only the script ID's stack slot: retail has the ID at sp+0x24 and the cLunoVM at sp+0x20, ours the other way round. Tried: other ID declarations and comparisons, and an inline for the local-table branch 2026-12-06: the ID declared at function scope (before or after `previous`) changes nothing; reordering func/result/vm is far worse (84-93%). |
| wscript/wscriptman | `checkGate__11cWScriptManG11tResourceIDN21` | 98.48% | equivalent | The second instance lookup goes through a1 in retail (a bnel/b shape the other two lookups don't have), and the registers for the from/to instances and for the distance and factor floats are swapped. Tried: every declaration order, a temporary for the second lookup, other places for the factor |
| fe/ovstatemap | `setupMenus__15cUITemplate_MAP` | 99.66% | equivalent | Only the ConfirmMenu_Yes/No tail: retail keeps the widget pointer in s1 (the menu-text pointer's register), ours in a2. Writing it with the function's `text` variable gets s1 there but swaps s0/s1 in the first half (98.6-98.8%). Tried: a loop-local text pointer, declaring the goal-loop counter first. The `empty` flag, assigned twice, gives retail's two xori/beqz tests of the 0x17 empty-slot marker 2026-12-12 (manager): now 99.66% (4 bytes short at the end). The tail with `text` (99.03) swaps text and the goal loop's i + 1 between s0 and s1; with it, tried `int i` declared before text, text declared before race, a `number = i + 1` local (all 99.03), a 1..3 loop (98.10). With `thing`: declared at the top, before text, separate yes/no locals, assignments in the if (all 99.66). 2026-12-12 (w2, from DevvyDont's //100% body): the empty-slot test through an inline helper called twice (99.66, no change); the tail through a function-scope cUIThing* declared at the top, or block-scoped locals (99.66); the tail through `text` (99.03); mMapStyle < kMAPSTYLE_PAUSE_MAP tested directly instead of isSelectPeakEvent() (99.35; 98.73 with the `text` tail). DevvyDont reaches it through a `self = this` copy, which the port rules exclude. |
| fe/ovstatemap | `onWidgetEvent__15cUITemplate_MAPP8cUIThingUi` | 97.65% | equivalent | Block merging (cross-jumping) only: retail keeps its own copies of the peak popup's "no" tail (setupMenuFocus, setupLayout, setupPopup) and of the goal menu's locked sound, which ours merges with the case-6 and location copies. Retail also tests the free-ride game mode (`!= 4`) with xori/beqz where ours loads 4 into a register, sets up the SPG_Peak%dGoals sprintf arguments in the other order, and has one nop in a struct-copy loop. Tried: `return 0` in the unmerged blocks, `!(mode == 4)` 2026-12-11 (w2): current 97.37%. Retail keeps two duplicate tails (the transport popup's close: setupMenuFocus/setupLayout/setupPopup + return 0 at +0x44C, and playSound(4) + return 0 at +0x4B8) that ours cross-jumps into the later copies. `return 0;` in those arms instead of break (each and both): 97.37, no change. 2026-12-12 (w2): the free-ride test through a bool inline `isFreerideMode()` gives retail's xori/beqz (97.65); the static newRace.cGameMode or kGAMEMODE_FREERIDE in place of 4 do not (97.37). Left: the two unmerged tails and the sprintf argument order. |
| ai/ridercollide | `checkHandplantCollisions__6cRiderb` | 97.51% | equivalent | Retail has a 0x10 larger frame (the handplant info at sp+0x10 and the query point at sp+0x90) and loads the climb-speed limit before Velocity.z. Tried: a conditional expression for the direction, one or two point variables, an offset local and the reversed comparison 2026-12-12 (manager, 12 tries): `info` declared right after `direction` gives retail's frame (0x110) and layout (97.44%), and `Velocity * (info.Ipos - Orientation.P)` 97.51% (kept). Left: retail loads the -555.55554 literal before Velocity.z, a ft0 copy of the speed for the bracket, and one more copy of the toward-hit vector. Tried the climb test as `>`, `!(>=)`, negated, through a local; a toHit local either way round; all declarations at the top (96.94%); point declared late (96.88%). |
| ai/ridercollide | `checkOpponentCollisions__6cRider` | 99.96% | equivalent | Identical but for one scratch register: the `toOther / distance` shove direction uses v1 for the float bits where retail uses v0 (two instructions). Tried: `(1 / distance) * toOther`, a separate declaration and assignment, one combined range test, and `theirs` hoisted (worse) |
| ai/ridercollide | `checkRailBodyCollisions__6cRider` | 99.82% | equivalent | Only the stack layout and one saved register differ: retail has a 0x10 larger frame, keeps &info in s3 and sp in s2, and places the collide info at sp+0x150 and push, oldVelocity and delta at sp+0x90..0xB0. It also branches straight out of the `speed > 0.001` test, where we set a flag first. rider.h now declares it as returning bool (retail returns 0/1). Tried: declaring delta, push, oldVelocity, landInfo and collide right after info (96.59%) 2026-12-12 (manager, 13 tries): `axis` as a `const t4Vector&` to the getYAxis() temporary gives retail's s2/s3 and frame (98.88%, 12 bytes long from the flag), and the dot product in a `toward` local drops the flag (99.82%, kept). Left: the stack slots after the along test (retail reuses delta's 0x90 for the distance temporaries; ours keeps it). Tried: info declared before axis (97.77% / 95.97%), the speed tests joined with && (98.88%), delta first (92.98%), the test as `>`, `-0.2f * speed`, divided by speed (99.29%), depth from a recomputed offset (98.22%). |
| fe/festatenetconfig | `readNetSettings__17cFEStateNetConfig` | 94.98% | equivalent | Registers (the loaded count and the loop bound) and the order of the last two stores in the no-settings branch and at the end. Tried: a count local, name pointer placements, store orders; 2026-12-10 (w2, 96.25% on main): the numbered test flipped (91.81%), `> 1`, the source string read in place (89.84%). Retail reloads mNumSettings into v1 for the `>= 2` test after the name table address 2026-12-12 (manager, DevvyDont structure): a `return` inside the Unknown70C == 0 arm, and the adapter name pointer read before the decode: no change (96.25%). 2026-12-12 (w2, DevvyDont //100% body, its loadConfigs): retail keeps the settings count in v1 and rebuilds %hi(D_005367D2) after the loop test; ours holds the count in a0. DevvyDont reads both names through one net-connection record array (name4 / name42 of a 0x100-byte struct) where we have two parallel arrays; that data retype was not tried. Tried: the scale through a direct mScale copy, a reversed clamp test, the adaptor name read before the decode, swapped width/length declarations, `> 1` for `>= 2` (96.25 each). |
| fe/festatenetconfig | `readNetSettings__17cFEStateNetConfig` | 94.98% | equivalent | Registers (the loaded count and the loop bound) and the order of the last two stores in the no-settings branch and at the end. Tried: a count local, name pointer placements, store orders; 2026-12-10 (w2, 96.25% on main): the numbered test flipped (91.81%), `> 1`, the source string read in place (89.84%). Retail reloads mNumSettings into v1 for the `>= 2` test after the name table address 2026-12-12 (manager, DevvyDont structure): a `return` inside the Unknown70C == 0 arm, and the adapter name pointer read before the decode: no change (96.25%). |
| fe/festatenetchallenge | `showRiderFrame__29cFEStateOnlineCharacterSelectiib` | 96.27% | equivalent | The char digit adds three shift instructions; with an int digit retail's instructions match less well (92.86%): retail keeps one widget name pointer on the stack, ours in a saved register. Tried: declaration and assignment orders, a shared loop counter, number inside the loop |
| ui/uimenu | `onInput__7cUIMenuPC8cUIInput` | 98.0% | equivalent | Retail tests the inlined cUIThing::isEnabled and isHorizontal as bool values (sra/andi, xori/andi). With both defined in the class in uithing.h the function MATCHES, but inline/uithing_3A4900 and cUIThing_isHorizontal define them out of line, so this needs those two stubs folded into the header (a split with #pragma implementation). Tried casts, == 0, ^ 1 and negated forms on the mAttr reads |
| render/bxshadow | `CalculateShadowProjection__13cPlayerShadowRC8t3VectorN21PC8t4MatrixPC8t4Vector` | 96.6% | equivalent | Three things left. (0) Retail loads the FLT_MAX / -FLT_MAX bounds (`D_004A431C` / `D_004A4320`, this unit's .sdata) with lui/%lo, not gp-relative, so the original declared them in a way GCC did not treat as small data; defined here as plain floats the loads are gp-relative (97.26% while they were `extern float []` with no size; as 1-element arrays they are 8-aligned and move the rest of the .sdata). A legitimate form that gives lui/%lo would bring that back. (1) mProjPos = pos - t3Vector(0, 0, 0) (PSP: pos - norm * distance, distance a local 0): retail has no sub.s there but keeps both temporaries, ours subtracts; a named zero local drops the subs but costs a 16-byte frame slot (95.39%), mul by a literal 0 keeps the muls. (2) Stack slots of the translation and loop vectors (retail reuses the rotate temporary's slot for the loop's p) and the FLT_MAX loads come earlier. Tried: column 3 cleared before the rotate (88.58%), a named projPos (95.61%), bounds declared at the top or per axis (89-92%), block or helper scopes for the translation (95.95-96.67%) 2026-12-12 (w2): for (1), `mProjPos = pos` alone (95.51), `pos` then `-=` the zero vector (93.84), the PSP's `pos - mProjNorm * distance` (95.73). |
| ai/control/handplantcontrol | `update__17cHandplantControlRC13tHandplantCmd` | 98.7% | equivalent | Only the balance-mode tilt rate differs: retail loads 5.5 before 4.0 and keeps the fast term (t*5.5 + s*1.5) in $f1 and the slow term (t*4 + s) in $f0, with abs.s before the Terminus store; ours swaps the two registers. The PSP order (t = min(EnterSec / X, 1); slow; fast; t reused for fAbs(tilt); fast*t + slow*(1-t)) gives 97.7-98.3%. Tried: both declaration orders, constant-first products, a named rate, a separate tilt local, the blend in both operand orders, dt first or last (97.1-98.7%) 2026-12-12 (w7, DevvyDont //100% shape): (the tilt-rate block: retail loads 5.5 before 4.0 and reads |tilt| before the Terminus store) its whole block with an inv local, |tilt| first, slow then fast and fast*a first (97.27%), without inv (97.27%), with our sum order (97.18%); only the sum order swapped (98.56%), only slow before fast (98.19%), |tilt| first (97.09%); Terminus and Rate written out instead of RateSlide (95.90%, 94.14%). |
| ui/uilistbox | `render2D__10cUIListBoxff` | 94.20% | equivalent | Same calls, stores and stack layout. The loops count with `unsigned int` (the PSP uses sltiu), which gives retail's unsigned pointer compare, and store the position through `*reinterpret_cast<t4Vector*>(vertices[i].p)`, so the position pointer starts at +0x20 as in retail (an inline accessor kept the offset as a displacement; 93.17% to 94.20%). Still different: retail ends each loop against the vertex pointer plus 0xF0/0xC0 (ours a constant stack address), sets a2 = vertices (and a1/a3) before the outline/fill branch, and reloads TheGraphicsMan after the draw-layer store where ours reuses it. The vertex type is local because retail runs no constructor loop (tBxVertex's t4Vector would). Tried: pointer loops (88.04%), a vertex pointer or reference in the body (90.33%), a walked pointer (90.63%), a separate position pointer (93.35%), a `v = vertices` pointer for both branches (88.81%), scoping and placement of the rect and vertex array. |
| ui/uiicon | `render2D__7cUIIconff` | 99.79% | equivalent | Same calls, stores and stack layout; 4 bytes short. Only the colour loop differs: retail walks a pointer at `&vertices[i].Position` (offsets -0x18..+0x8) with a separate counter running 3 down to 0, ours walks the vertex pointer (offsets 0..+0x28). Tried: `int`, `unsigned int`, `unsigned char`, `short` and `char` counters, a do/while, a `tUnknownMenuVertex&`, a `t4Vector*` to Position for the z store, a cast z store, Uv.z in a second loop (94.91-98.36%), and a count-down `for (i = 3; i >= 0; i--)` (99.84%, retail counter but walks backwards). The corner transform must be a call-shaped x/y-only inline (RotateXY); writing it out gives 84%. |
| scripter/scriptobjevent | `OnInSeqKeyEvent__15cScriptObjEventP19cScriptPlayerEntityifi` | 99.82% | equivalent | The PSP statements plus the PS2-only music and speech event loops; same instructions. Left: in those two loops retail keeps the counter in s1 and the constants (0xFF, then 1) in s0, ours the other way round. Tried (7): a non-const kNoScriptHashID (97.30%: retail keeps it in s5 across the world-script loop, so it is read as const), a local copy of it (99.32%), one shared loop counter, the event ID without a local, the counter set before bxAudio(), and event pointers for the music and speech loops (best) |
| decoder/ps2/rcmp_ps2_sony_codec | `PS2_SONY_CODEC_INTERNAL::Init` | 99.90% | equivalent | Only the first free call differs: retail keeps the address of rcmp_sys in v1 and the function in v0, ours the other way round. Statement order and an inline helper do not change it. 2026-12-12 (manager, 8 tries): `(*rcmp_sys.Free)(p)`, a buffer local, a `tRealMemFuncs*` local, `!= 0`, the decoder store last, a chained zero store (all 99.90%), the frees before the stores (96.27%). Same v0/v1 swap as the AV_SUBTITLE_ARRAY destructor; the second free here already matches. |
| av/cmn/avsubtitle | `RCMP::AV_SUBTITLE_ARRAY::~AV_SUBTITLE_ARRAY` | 96.90% | equivalent | Same code. The first free call keeps the rcmp_sys address in v0 where retail uses v1. 2026-12-12 (manager): a `tRealMemFuncs*` local and a function-pointer local in AV_SUBTITLE::operator delete[] (no change); clearing mSubTitle outside the if (92.14%). |
| ai/motion/railslidemotion | `step__16cRailslideMotion` | 99.65% | equivalent | Same code. `SurfacePos = t4Vector(info.Ipos)` leaves a copy at sp+0x80 that retail doesn't have; DevvyDont's plain `SurfacePos = info.Ipos` removes it, but then the loads of the SurfacePos and GroundVelocity stores are scheduled differently (99.39%). Also tried: t4Vector(info.Ivel) for GroundVelocity (99.38%), both changed (99.28%). 2026-12-12 (w7). |

<!--
Template for the details section of an entry:
| render/bxps2ds | `BuildChain__16cPS2DeferManagerPPUlPUiPPcT3` | 99.73% | equivalent | Builds the frame's DMA chain layer by layer. Same logic and order; 1932 bytes against 1936. 2026-12-10, from the DevvyDont body: the draw state reset through a resetDrawState(&Unknown69CA8) helper (retail forms the address separately), and the upload end tags written [0] then [1] (GCC emits them in the reverse order, as retail does). Remaining: three spill slots in another order (&ends at 0x50 where retail has 0x58) and one alignment nop. Tried: the reset loops counting up (no change), ends declared before the layer table or at the top (93.96%), the tex key copied as an int. Tried 2026-12-12 (manager, 8 tries): ends declared before layers (93.96%), start set by an if (98.90%), end read first (96.17%), a pointer into ends (96.36%), `seg == 0 ? 0 : ...` (99.73%), a layer local at the loop top (97.19%) or before the switch (99.73%), index reset just before the loop (99.72%). |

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
| fe/feboltfilemanager | `loadNextSlot__18cFEBoltFileManageri` | 92.57% | equivalent | Same loops. 2026-12-09: walking each group with a slot pointer (`file = mSlots[g]; for (i = 0; i < 256; i++, file++)`) gives retail's hoisted 0x12000 stride and per-search constant 3 (79.25% -> 92.43%); keeping the parameter as the original group with a separate bestGroup result gives 92.57%. Left: register allocation (bestUsed and the outer index swap a5/a6), and retail copies the group argument before the first multiply. Tried with the pointer form: the four declaration orders of original/best/bestUsed/file (92.35-92.43%), an `original` copy. Worse: the two searches as one inlined helper (62-64%), a per-group slots local (88.75%). Before: a bestGroup local, reassigning the parameter, `continue`, direct indexing |
| fe/feboltfilemanager | `compareModelFiles__FPCvT0` | 88.94% | equivalent | Retail loads the manager pointer after both index multiplies and uses other registers. Tried: key locals in either order, pointer arithmetic, a slots pointer, a static inline accessor |
| fe/feboltfilemanager | `compareTextureFiles__FPCvT0` | 88.94% | equivalent | As compareModelFiles (type 0xB) |
| be/bedbbolt | `compactTables__9cBEBoltDB` | 99.42% | equivalent | Ported from DevvyDont draft. Retail reads the flags word for the first loop and copies it (`lw v0; daddu a0, v0`) before testing bit 7; ours loads it straight into a0. That one copy shifts the rest by 4 bytes (loop alignment nop) and two spill slots (0x3C/0x40) swap. The kept test needs a signed 1-bit bitfield (lbu, dsrl 7), and the four 0x100-0x800 tests need the inline helper (fold merges them into 0xF00 otherwise). Tried: test-then-copy, flags declared outside the loop, numRecords declared first/late, unsigned and wider bitfield types 2026-12-12 (opus-hard-2, 6 tries): the 0x80 test through hasFlag (copy of an inline parameter) or a raw local copied into flags, `unsigned int` flags, `(bolt->Unknown34 & 0x80) != 0` (all 99.42%), isKept (99.21%), `long` flags (98.96%). |
| network/gamecomm | `updateMessageDisplay__9cGameComm` | 97.90% | equivalent | Same instructions and branches; retail keeps this in s3 and the hud state in s2, ours the reverse. Tried: a cUIStateStack* local, declaring the hud/text locals in other places, one chained expression for the hud lookup, !ui |
| network/gamecomm | `__9cGameCommii` | 97.38% | equivalent | Same instructions; GCC hoists two more constant stores to the front of the member initialisation than retail does: ours stores `mOverlayTimeout` (0x64) and 0x9C first, retail keeps them where the source has them (after 0x2C and after 0x90) and hoists only 0x68, 0xAC, 0x0. Moving those two statements, a separate statement order and a read-queue pointer loop were tried. |
| render/bxps2tex | `AddTexture__10cPS2TexManPCcT1UiUiUi14eGMTexelFormat13eGMClutFormatT114eGMTexLockTypebi` | 99.81% | equivalent | Same logic, size and instruction order (1824 bytes). 2026-12-10, from the DevvyDont body: the header stores in its order (mBlock[1] last), the 256-byte minimum as an if on the level size, and TEX0 written as one expression (CLD bit from `depth <= 8`) through a pointer taken before the log2s. Remaining: retail packs its spill slots at 0x4-0x1F of a 0xE0 frame where ours uses 0x8 and 0x40-0x4B of a 0xF0 frame, and this/lastLevel/clutFormat sit in s6/s5/s4 where ours uses s5/s4/s6. Tried: a clut entry-size helper with one combined clut test (97.48%), the CLD bit as `depth < 9`, flags locals in the lock branches. 2026-12-12 (w2): 99.52% -> 99.81% with the bit depth, clut entry size and CPSM read through small inline helpers that return from a switch (DevvyDont's psmBpp/clutEntryBytes/clutPsm), and the clut test as `clut && (entrySize = ...) != 0`. Left: stack layout only (frame 0xF0 vs 0xE0): retail puts three loop-invariant ints (the TEX0 pieces hoisted out of the mip loop) at sp+4/8/C next to id, ours after the 64-bit ones at sp+0x40-0x48. Tried on top: DevvyDont's argument-to-local copies (99.80), an int mip count (local 99.81, typed int 98.71), TEX0/TEX1 with unsigned long casts on every field, the locked/window blocks in its store order through a flags pointer, `(unsigned)(format - 11) <= 1` for the clut entries (99.81 each), and earlier the PSMT8H write as an explicit 64-bit mask (94.89). |
| world/ps2chunkresolve | `resolveInstanceChain__16cPS2ChunkResolveP15tInstanceRecordP12tModelRecordP10tDmaTagVif` | 99.15% | equivalent | In the branch for a chain that ends after one pair, the block address is built in the other register (retail a0, ours v1), which also swaps the registers of the packed tag stores. Tried: int, unsigned and pointer locals, either operand order, a two-step add, reusing the address pointer 2026-12-12 (w7): int block, chain[2] stored before chain[1], count | 0x30000000 (99.15%); chain->Word[1] + m_iPacketData (99.08%); the add in place on chain->Word[1] (98.51%); count read first or block taken from last (97.03%); block = m_iPacketData then += Word[1], or the reverse (93.3%); an unsigned long block (94.28%); the two halves of the tag or-ed the other way (95.40%). 2026-12-12 (w7, DevvyDont //100% shape): the 0x60000000 store first with `(0x30000000 | count) | (block << 32)` (95.40%, 16 bytes shorter, also with long casts or an int block); 0x60000000 first with our operand order, an int block, a long shift (99.15%); the last qword as `block + (count - 1)` (96.87%). |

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
`init__9cBlockManiPC21tUnknownBlockPoolDesci`: only the free-list loop differs. Retail keeps the block
size in $t0 and copies it to $a1 as the loop's stride; ours uses $a1 directly, so it is one instruction shorter
and the following registers shift. Tried: index, pointer-stepping and inline-helper loop forms, a separate
stride local, a cached loop bound, and the order of the statements before the loop. 2026-12-11 (h2): the last block written `blockSize * (NumBlocks - 1)` (retail's mult operand order) gives 96.47%; an unsigned blockSize, a stride local, a hoisted bound, a walking block pointer (82.9%) and `j * blockSize + blockSize` (91.2%) don't remove the stride copy.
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

## object/parentmodifier: `intersect__15cMagnetModifierR19cWorldIntersectTypeP14tIntersectInfoii` (97.43%), `update__15cMagnetModifier` (97.37%)
- intersect: only the loop's registers differ (retail leaves a0 free for the loop constants). Calling
  `unknownSlot7(min = BoundBox.MinPoint, max = BoundBox.MaxPoint, info, mesh)` gives the rest; a `tIntersectInfo&`
  per element doesn't change it, and a walking pointer is worse.
- update: retail copies the `operator-` result (`lq`) after loading the 50.0f, ours before it (the same placement
  problem as `calculateTargetPos__9cComputer`). Putting the constant in a local, or splitting the assignment, is worse.

- 2026-12-12 (w7), intersect, no gain: only the loop constants' registers differ (retail a3=-1, a7=2, a6=1, a4=&Zero). A per-hit reference or i declared outside: 97.43%. A walking pointer: 89.38%. `i != count`: 90.12%. count declared at the call: 88.85%. min/max assigned first: 74.93%.

## util/huffread: `HUFF_decompress__FPUcT0` (99.49%)

EA's Huffman decoder, written from the later version in the C&C Generals source (Compression/EAC/huffdecode.cpp)
with this version's differences: no 32-bit size field, no `if (n)` guard in SQgetbits (the zero-bit fetch is a
plain refill), no 0xb2fb/0xb4fb undelta types. Same reads, writes and branches; the rest is two spilled locals in
swapped stack slots (0x4cc/0x4d0), s5/t9 swapped, and retail reloading the constant 1 for `leap[nextchar] = 1`.
Tried: dropping the bitnum, cluelen and bitsunshifted initialisers (no gain).
2026-12-10 (agent-1): DevvyDont's body is ours (the same EA source) except a FAKEMATCH `leap[nextchar] = !leapdelta` for the literal 1; nothing legitimate to port.

## camera/trigger/cameratriggervolumes: `get_camspline__FPPcRP9cCTSpline` (95.67%)
Retail's inlined `cCTSpline` constructor stores `_vt$9cCTObject` twice (one address load, reused). With `cCTSpline`
derived from `cCTObject` (the PSP layout) GCC loads its own `_vt$9cCTSpline` for the second store, 8 bytes longer, and
the register numbers shift. Behaviour matches.

## main/ssxapp: `init__7cSSXAppiPPc` (MATCH, only with `volatile`)

Matches, but only with the new cPadCache pointer declared `cPadCache* volatile`: retail keeps it in a stack slot
across the `init()` call. The original source probably did something natural that spills it (took its address,
passed it by reference); a later pass should look for that form.

## fe/festatenetcreate: functions left in asm
- Partials: `isFormComplete` (93.85%) and `validateFields` (chains of conditions; see their section below).
- Partial: `isFormComplete` (a chain of conditions; see its section below). `validateFields` matches.
- Left in asm: `onWidgetPair__17cFEStateLobbyMenuP7cUIPairUi`. When the pair is found, retail loads that channel list's
  entry count and never uses it; the load disappears from every form tried here.
- `handleEvent__21cFEStateNetAccountMemiPv` and `getStepForOption` are methods of the popup with vtable 0x004687D0 (fe/festatenetconfig.h).

## luno/lunovm: cLunoVM::run, both overloads (partials)

- `run__Q24luno7cLunoVMRCQ24luno9cLunoFuncRCQ24luno10cLunoTableRQ24luno8cLunoVar` (98.84%) and `run__Q24luno7cLunoVMRCQ24luno9cLunoFuncRCQ24luno10cLunoTableRCQ24luno8cLunoVarRQ24luno8cLunoVar` (98.82%): same instructions; in the inlined `cLunoVar::remove()` for `Registers[1]`, retail stores `Type` through the element pointer (`sw zero, 0x8(s1)`) where ours uses the array base (`sw zero, 0x14(s0)`), the same address. Tried: a reference to `Registers[1]`, `*(Registers + 1)`, a local copy of `Registers` (81%), and `remove()` with its two stores swapped (98.79%) or through `this->` (no change). 2026-12-12 (manager): DevvyDont's body shows retail's split (type test and value store through the array base, the destructor call and type store through `&regs[1]`). remove() as a table local, as release()+clear() inlines, through a `self` pointer or storing the value through castTable(): 98.94%, no change; an early-return form 76.57%.
  2026-12-12 (opus-hard-1, DevvyDont //100%: it spells the inlined assignment out with mixed bases): a reference local, a pointer local and a Registers local for Registers[1] give no change (98.94%); -fno-force-addr on the unit is worse (96.8%).
## `luno/lunovm` — `cLunoVM::execute` (85.74%)

- `execute__Q24luno7cLunoVMRCQ24luno9cLunoFuncRQ24luno8cLunoVar` (9264 bytes): ported from DevvyDont. All 43 op codes
  are in place, with the same calls per case (inline add with the index path, out-of-line `operator+` only from
  `+=`). The cLunoVar operators are now inline in `luno/lunotable.h`, under PSP names.
- The difference is the frame. Retail gives every int or float it assigns its own stack slot (0x30 to 0x6C:
  comparison results, loaded words, pushed values) and also spills code, numOps, args and the argument count.
  So each case keeps its own `remove()` before a shared store tail, and the frame is 0x140. Ours keeps those
  values in registers, the cases share one tail, and the frame is 0xF0.
- Tried: block-local copies of the loaded words (85.74%, kept); a `const int&` bound to the comparison (85.59%).
  Next: find what makes retail keep the `const int&` temporaries in memory (perhaps the operator= signatures).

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

## sound/ssxMusic: `EnterMap__9cSSXAudio` (97.4%)
Only the registers for the last `cMusicSys` virtual call differ (retail loads the vtable pointer into v1, ours into
v0), the same difference as `cFEStateLobbyMenu::onCreateScreen`.


## render/ps2graphicsman: `EnumerateDisplayModes__15cPS2GraphicsMan` (83.87%)

Same calls, arguments and stores. Retail reads each mode's 0x90 word through its own induction variable (i * 0xA4
plus the table address + 0x90, kept in fp), while ours reads it through the same pointer as the other fields. That
frees a register, so ours keeps the format string address in a saved register instead of rebuilding it before
each sprintf, and the saved-register allocation differs. Tried: a tDisplayMode reference or pointer per mode, mixing
the reference with `D_0044B440[i].Unknown90`, a sized and an unsized extern table, the bpp choice as if/else, a
ternary and a switch, computing the size before the bpp, and `/ 1024.0f` versus `* (1.0f / 1024.0f)`.


## fe/debugfe: `load__8cDebugFE` (98.48%, identical bytes)

Matched until #3152 added cDebugLobbyScreen's cBXString members and handlers to debugfe.h/.cpp. Since then the only
difference objdiff reports is the relocation of the second `lui a0, %hi(D_0045D4F8)` (0xF8): ours pairs it as
`%hi([.rodata])` with `%lo([.rodata]+0xa0)`, retail as `%hi(D_0045D4F8)`. The instruction bytes and the linked ELF are
identical. Likely fixed once the unit's rodata strings are split out as named symbols.
## movz/movn of a constant 1 (lead; the cFEStateCreateStep1 pair is still open)

A `long` (64-bit) result gives retail's `addiu v1,1; movz v1,zero,v0`: it solved `BuddyMan::isConnected` and
`cFEUseExistingAccount::validateFields`. `cFEStateCreateStep1::isFormComplete` is still 93.85% with long locals.

## render/ps2graphicsman: `AddVertex__12cLineBuilderRC9tBxVertexRC8t4Vector` (81.6%)

Same three packet words. Retail moves the S float to an int through the stack (`swc1`/`lw`, sign-extended) and T with
`mfc1`. Ours uses `mfc1` and zero-extends S. A signed S (`*(int*)&s` or a signed union) crashes cc1plus ("insn does not
satisfy its constraints", a sign_extend from an FPU register). A {float, float}/unsigned long union is worse (64%).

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

## fe/festatenetaccount: `checkConnection__11cFEStateNetP8cUIState` (94.42%) 2026-12-06: a `result` local copied from state at the top and returned (83.44%, 94.42% with an early `return 0`), and `state = 0; return state` (83.44%) don't move retail's early copy of state into a2.

Same instructions; retail copies the state argument into a2 in the second instruction, ours after the saves. Tried: a result local, nested ifs, a local hash name and returning 0 or clearing the argument.

## wscript/wscriptfunc: script functions (partials)

- `IsGamePathFunc__FiPQ24luno9cLunoCArg`, `IsGameModeFunc__FiPQ24luno9cLunoCArg`, `IsGameEventFunc__FiPQ24luno9cLunoCArg` (99.34% each): only the registers holding `numArgs` and the result pointer are swapped (retail s1 = numArgs, ours s1 = result). Tried: the helper returning bool and int, a result local, a bool local, returning the cLunoVar through a local, and passing the argument through a local. 2026-12-06: `return func(...)` directly, an implicit `return result;` and a named cLunoVar local: no change or 76%. 2026-12-12 (opus-hard-2): numArgs through a local, `data.Path` without the params pointer, the bool result (as bool or `!= 0`), the two-argument `cLunoVar(kLunoVarInt, ...)` constructor: 98.37-99.34%. The same shape matches in AIRandomFunc and CurrentTrickFunc; the difference is the bool returned by isGamePath/isGameMode/isGameEvent.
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
## sound/speechsys: `SPEECH_StreamEndCallback__10cSpeechSysP16cMonitorInstance` (98.32%)

Same instructions; retail keeps `this` in s0 and the channel in s1, ours the other way round (and the same sibling,
`SPEECH_SampleChangeCallback`, matches). Tried: a local for mStreamSys, declaring then assigning the channel, a void* copy of
instance->mPtr, a float delay, a switch and an early-return form (all the same or worse).
- 2026-12-07 (opus-2): the re-armed monitor passes &cSpeechSys::SPEECH_SampleChangeCallback (retail loads D_004A37D8, the
  same pmf 1811 uses for it); the earlier &SPEECH_StreamEndCallback only looked equal because check_func ignores data names.
  Also tried: `> 1` (96.2%), instance->mPtr as the monitor argument (94.3%), a const channel, a C cast,
  this->SPEECH_SampleChangeCallback, an if/else on STREAM_Playing (65.1%), && conditions (80.3%), a result local.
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
## fe/festatenetchallenge: `fillPlayerRow__16cFEStateChatRoomib` (87.79%)

In the loop that clears the six entries retail builds sprintf's arguments in another order and ends with `bnezl`; the
last lines also differ in where the entry's colour is built.

## be/beintbagt: `getUberVariants__C16cBEBAGTInterfaceiiPi` (79.00%) 2026-12-06: four more orders of the two reads and the store (45.00–75.50%).

Stores the grab's uber variant count and returns its table. Retail loads both fields before the store and forms the
two entry addresses separately; every form tried (locals in either order, a reference or pointer to the entry,
pointer arithmetic) uses other registers or one address.
2026-12-09 (opus-2): 17 more forms. Mixing the address forms (`kGrabDB[grab]`, `(kGrabDB + grab)->`, `grab[kGrabDB]`, a
byte-offset cast) does not keep two addresses apart. Storing `*count` first gives 58.50% (store before the second
load); loading num, then vars, then storing gives 75.50%; num then `(kGrabDB + grab)->UberVars` (or vars that way first)
gets retail's order (84.50%) but shares one address, 36 bytes. An `int&` to the count: 58.50%.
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
there left the stores misordered). updateDropWithSpeed (91.20%): float
registers and instruction order.
forms, up to 98.07%). updateFollowDistance (92.67%): `<?`/`>?` for the distance clamp gets the code; left are the
LastBoostWarp store against the max.s, the LastDist store against the div.s, and where `this` moves to a0 (tried a
named position local, a chained assignment, a length local, a kick local). updateDropWithSpeed (96.20% with `>?` for the
crouch/boost max; 91.20% with fMax): two differences left. (1) The speed-factor block uses ft1/ft2 for fastSpeed
and the shared 0.0f where ours uses ft0/ft1 (tried fastSpeed first, factor = 0.0f up front, a zero local). (2) Retail
keeps the `Position -= ...` sqc2 out of the delay slot of the verify() call: solved by giving operator-= in
vector.h the same noreorder wrap as operator+= (opus-1, 98.20%; (1) is left).

The camera helpers' "t4Vector::ZAxis address" difference is solved: the VU0 vector operators in include/vector.h take
their vectors with the "o" (offsettable memory) constraint, so a global's address is formed in a register as in retail.

## sound/icepick/worldsound: one partial
- `update__17cAudioOverlapListRC8t4Vector` (98.39%): one `lq` of the difference vector is scheduled before the 10.0f constant load instead of after it.
- Not attempted: `CalcAudioVolumeBox` (246 instructions, oriented-box cross products) and `TriggerGridAudioNode` (546).

## sound/ssxMusic: one partial and one operator match
- `ResetMusicLevel__9cSSXAudioP6cRider` (84.29%, different behaviour fixed 2026-12-08): retail clears Unknown628C on both paths: the store follows the branch label, with 0 in a0 from the delay slot, and v0 is 1 or the level's own 0. The old 76.79% form cleared it only for a non-zero level and is kept commented out in the source. The correct form `bool restart = level != 0; Unknown628C = 0; return restart;` gives `sltu` and `sw zero` (63.93%). Tried: if/else bool and int results, a merged zero local, `restart - restart`. Round 3: `int restart = level; if (level != 0) { restart = 1; level = 0; } Unknown628C = level; return restart;` (the same stores and result) gets retail's copy of the level, the beqz and `v0 = 1` (84.29%); only the stored 0 is still the level's register instead of retail's own zero register set in the delay slot. Also tried a separate count variable (same 84.29%), `= false`, and return 1/0 with the store on both paths (52.50%).
- `UpdateMusicFadeIn__9cSSXAudio`: matches only with the g++ `<?` and `>?` operators for the 0 to 1 clamp (fMin and fMax leave other registers).
## visualfx/lensfx: `__10cLensFxMan` (89.6%)

The halo and sun-halo constructor loops, the callback registration and the flags match. The difference is the loop
that clears the halo counts: retail runs it once over a leading dimension of 1 with two separate pointers (this+0x60
and this+0x64, both stepping 8, spilled to the stack before the constructor loops); ours folds them into one base.
Tried: `mNumHalo[i * 2]`/`[i * 2 + 1]`, an `int (*)[2]` view with nested and unrolled stores, a two-int struct view,
and Reset calls.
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
- `SetCurrVolume__9cSSXAudio14eVolumeControlf`: matches only with the g++ `<?` and `>?` operators for the 0 to 1 clamp.

## bx/ps2main: cPS2ExecutionMan thread flags (MATCH, only with `volatile`)

`Quit`, `Halting` and `LoadModule` are declared `volatile`. The timer thread, the load thread, the interrupt
handler and the main thread share them, so this is probably what the original did. Without it, `halt` and
`init` fill a delay slot that retail leaves empty (91.67% and 97.99%), and the load thread `loadThread`
uses `beqzl` (88.97%).

## visualfx/splashfx: `update__14cSplashManager` (97.15%)
What differs: `this` and the loop's byte offset swap s0/s1, the 0.036f load comes after the 59.999996f one at a
different point, and the AddDrop argument set-up is ordered differently (4 bytes shorter). `randomBelow` is
frand(count) with the count read after BXrand(), as retail does.
2026-12-12 (manager, DevvyDont structure): two early returns give 97.15% (kept). No gain from element pointers (94.7%), one shared counter for both loops, size computed before the increment (95.3%) or a nested size test. Left: `this` in s0 where retail has s1 (the crystal index swaps with it), and retail forms &size (a2) before the numSpawned store; ours in the AddDrop delay slot.
2026-12-12 (w2): the speed through path/pathsys.h's cps2kph (as one expression or after a local), a const position, the drop size built per component (96.34%), size declared before the increment (94.83%): no gain.
## fe/festateruleselect: `updateBE__22cFEStateBraggingRightsiii` (95.23%, assembler layout)

The function's source did not change and it matched before the rest of the unit was decompiled. cc1plus emits no nops
(checked with -S); ee-as inserts four, one before each `b` back to the shared store tail. The result depends only on
what precedes the function in the compiled object: removing any earlier SKIP_ASM body, or adding a small dummy function
before it, gives MATCH. The linked build uses the INCLUDE_ASM, so the binary is not affected. Retry whenever the
unit's earlier code changes.

## ai/motion/groundmotion: setupGroundVectors__13cGroundMotionR14tIntersectInfoRf (97.68%)

Same behaviour and frame. Only the registers differ in the no-hit branch: retail sets the false return value in v0
right after loading the rider pointer, before the GroundNormal/GroundVelocity stores, so the copies there use
a1/a2/v1 where ours use v0/v1. A single `bool hit` returned at the end is worse (96.92%).

## ai/motion/groundmotion: step__13cGroundMotion (99.87%)

2026-12-12 (w7): 97.62% -> 99.87% with more of DevvyDont's statement shapes, same behaviour. The lean force is taken off snowForce in its own statement. The turn kick is divided by the crouch term in its own statement. The head-adjust rate is computed before the downhill side vector. The low-speed turn is `frontDot = frontDot - 0.1f >? 0.0f` with the curve in a local. The chatter amount is a new local after the clamp. The surface-align tilt angle is a local. What is left: the across/zero float registers in the head-multiplier block (ft1/ft0 swapped) and the spin test's abs register. Tried for those: the head multiplier split into speedRatio/slope/headMult (with SlopeFactorHeadMult doubled or added to itself), the rate test in DevvyDont's ternary form, the spin decay as an else-if chain, `kPi < fAbs(spin)` and `!(fAbs(spin) <= kPi)`, a lowSpeed local, and across divided in its own statement.

Earlier: 2026-12-12 (w7): 97.33% -> 97.62% with the knee block in DevvyDont's shape (heightAfter, the clamp bounds and the soak in their own statements, `knee *= 1 - dt * 20` separate). About 150 rows still differ (float registers in the speed-factor and turn blocks).

96.49% (94.87% before) with the g++ `<?` / `>?` operators for nine of the ten EA::Math::fMin/fMax calls (item 200;
the `frontDot - 0.1f` one stays fMax: 96.01% with `>?`). About 186 rows still differ: float registers, the
speed-factor and knee blocks, and where the -1/1 constants of a clamp load. Notes from the 92.36% version:

Same behaviour, frame (0x210), size and float constants (all 46 .lit4 loads in retail order). What is left is
scheduling and register allocation: the turn and relative-speed floats swap f23/f24, which shifts registers
through the turn and spin blocks, and the knee block's constants (20, 10, 1, -20) load before the
`Velocity - GroundVelocity` subtraction in retail. Making vector.h's binary operator- non-volatile fixes that
knee block (91.44% vs 90.22% at the time) but breaks a matched function in each of fe/festateoptions,
intersect/worldsphtree and object/movenode, so it stays volatile. Statement order follows the PSP debug build
(the flare is read before the kick curve; kick *= the speed curve).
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

## sound/speechsys: `LoadSlot__15cSpeechInstanceiPcii` (98.33%)

- **Differs:** only two pairs of argument set-up instructions: around the strlen call retail copies the path into the
  event-file pointer before the call and sets the length before the loop index, and before strncpy it loads a1 before a0.
- **Tried:** the pointer declared before and after the length, a non-const pointer, the length declared in the for
  statement, an unsigned-cast length, while and do forms of the loop, strncpy from the other pointer.
- 2026-12-06: five more loop forms (`path[i++]` in a while or for, a char local, `i` declared outside the for,
  `i + 1` in the three uses): 91.8-98.33%, none better.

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

## ai/airpredictor: simStep__13cAirPredictor (99.50%)
The only code difference: retail keeps the address of the line's first endpoint (sp+0x40) in s5 and of the
second (sp+0x30) in s6; ours swaps the two registers (the stack slots and all values agree). Tried: other
declaration orders and split declarations for the two endpoints, a reference to the first one, and building the
extension with the compound operators; the others move the stack slots or add copies.
2026-12-09 (opus-2): the PSP declares lineEnd (sp+112) before lineStart (sp+128), as ours does. Also tried: startPos
itself as the end point (95.09%), `(lineStart - lineEnd) * 0.02f` (98.58%), `lineStart +=` before `lineEnd -=`
(98.98%), the extension from `CurSimPos - startPos` (99.47%).
2026-12-12 (w7, DevvyDont //100% shape): its matched body reaches the match only through a FAKEMATCH (an `else if (self)` arm repeating the else arm), so it can't be ported. Its do-while loop (`if (maxTicks < ticks) break; } while (!(speed * 0.99f > dir * vel))`) stays 99.50%.


## be/belibrary: `readFromData__10cBELibraryPv` (99.34%)
Same copies, sizes, order and calls. 2026-12-10 (agent-1), following the DevvyDont body: each character index read
into an `idx` local first (this alone matched writeToData), the pointer advanced after each `discard()`, and the
last four `discard()` calls made through one `cBEInterface*` local (89.39% -> 97.73% -> 99.34%). Left: ours puts
two nops before the branch of the unaligned-copy loop for the second player's career (8 bytes long). Tried since:
struct assignments in place of the inlined memcpy copies (74.12%; 97.37% for the race data alone). Earlier: a second
pointer variable for the first copy, `unsigned char*`, advancing the pointer inside the next call, inline and
template pack helpers, a packer struct, and the memcpy return value.

## animation/animmodel: `transform__10cAnimModeliPC5tPose` (59.82%)
pose->matrix(SkelMatrices[bone]) matches. Retail then scales SkelMatrices[bone] by ScaleVect row by row straight
into SkelMatricesScaled[bone]; t4Matrix::scale returns a temporary, so ours adds the copy (lqc2/sqc2 x4) and a
bigger frame. Needs an in-place form of the scale (the PSP name isn't known) or return-value elision into the
array element.

## fe/ovstateeventresults: cUnknownOVState473E00/473D28 `onWidgetMenu` (88.12%) and `handleEvent` (91.67%)
onWidgetMenu: same instructions, v0/v1 swapped around the `movz`. Tried `?:` (76%), a result local (88%), early
return with an if (76%). handleEvent (events 0 and 1 set Unknown0A0): retail shares the `return 0` delay slot.
Tried a switch (91.67%), if/else storing `event` (39.6%).

## fe/ovstatereplay: the save screens' `onWidgetEvent` (96.02%, 93.09%)
Same calls, tests and stores as retail (cFEStateOptionsDeviceSelect::onWidgetEvent's shape, one file type).
Retail keeps 1 and 6 in s-registers across the switch and stores mState/mIsProcessing/mIsSavePressed in a
different order. Tried: the status in a local or read directly (no change).

## object/railmodifier: cRailModifier partials (0x0035B708 ctor, 0x0035C0E8 buildXform)
- `__13cRailModifierRC12tAddRailDataP15tInstanceRecord` (99.47%): the box comes from a file-local inline returning a 2026-12-12 (w7, DevvyDont //100% shape): the box helper filled by components (97.00%), returning tBoundBox(min, max) directly (97.61%), BoundBox = tBoundBox(...) inline (97.61%), a named box local (96.21%) or copied from the helper (97.39%), the expand written out with a margin local (99.47%), an m_pActiveNode local (99.47%).
  named tBoundBox (as DevvyDont), which gives retail's second copy. Left: the two box slots are the other way round
  (retail builds at sp+0 and copies to sp+0x20; ours the reverse). 2026-12-10 tried: a copy constructor around it,
  identity inlines by value and by reference (all 99.47%), a named box in the constructor or a set-box inline
  (97.39-97.61%). Earlier: chained assignments, a const reference and a copy-initialised local (96.21-97.39%).
- `buildXform__13cRailModifier` (96.61%): same instructions; the pointer temporaries of the parent-chain loop (matrix temps at
  sp+0x30/0x70/0xD0) are allocated to different registers (t4/a6 instead of a6/a5). Tried: local `xform` pointer, the scaled
  offset declared before/after the copy (the order in the file fixes the stack layout).
  2026-12-10 (w5): the mesh as an index into the hierarchy (not a pointer) gives 96.61%.
## shape/cmn/shpgetoffset: swizzle offset code (partials)
- SHAPEI_pixeloffset8 (76.62%): the 8-bit offset. Same operations; what is left is register choice (retail copies both arguments with daddu first and keeps the terms in a3/a4). 2026-12-06: computing `lx` and `lo` first, then folding the block terms back into `y` and `x` and the product into `width`, moved it from 57% to 76.62%; SHAPEI_pixeloffset4 next to it matched by writing `lo` before `lx`.
  2026-12-12 (opus-hard-2, at 88.38%): 14 more forms, none better: x folded into one statement (57.29%), lx before lo
  (76.62-82.21%), the y term unparenthesised (50.38%), x before y (57.29%), lx terms swapped (83.76%), the lo terms
  reordered (85.15-86.03%), the y terms swapped (82.94%), `x + y * width / 2` (88.09%), row/col locals (63.50% /
  79.12%), the result in y (81.76%).
- SHAPEI_pixeloffset16 (58%): the 16-bit offset (retail branches on page x < width / 128 with a delay-slot add). Same arithmetic; scheduling and registers differ.

## shape/cmn/shpsubs: shape file helpers (partials)
- SHAPE_findblock69 (62%): same length and logic as retail (104 bytes); retail keeps an extra copy of the shape pointer in a1 and uses bnel with the type constant in v0, we put the constant in v1 and add one more addiu. Tried a plain while loop (55%), a do/while with the type test duplicated before the loop (62%). Retail facts (2026-12-06): the pointer being walked is in a1 (copied from a0 at entry and again in the loop), a0 is reused for the next pointer (`a0 = 0; movn a0, node + off, off`), the result is in a2, the 0x69 constant is reloaded in the loop instead of hoisted, the found code exists twice (once on a1, once on a0) and there is one return. Tried about 30 more forms in the scratchpad: inline next/find helpers, goto loops, do/while and while loops, the parameter reused as the next pointer or as the walking pointer, a separate `next` local, and different declaration orders. Reusing the parameter as `next` gives the a0/copy pattern but GCC then merges the two found blocks and uses a0 at entry; a separate `next` local keeps both blocks but puts it in a1.

- `set__Q24luno10cLunoTableRCQ24luno8cLunoVarT1` (94.18%): one more saved register than retail. Retail reuses the register holding `index` for the `&entry->Value` pointer once `index` is dead and fills the head-match delay slot with the hoisted constant 4. Tried: early returns vs a single exit, a prev/entry for-loop vs while, setIndex/setValue inlines, reference locals for the assigned slot, `prev` declared first.
## shape/cmn/unpackf: DXT decoders (partial)

| visualfx/avalanche | `renderLines__20tActiveAvalancheNode` | 99.88% | equivalent | Same instructions, registers and stack offsets up to 0xD0; retail's frame is 0x40 bigger (0x1D0 vs 0x190), so fSinCos's s/c slots sit at 0x110/0x114 instead of 0xD0/0xD4: one unused t4Matrix-sized slot after preRotate's saved offset. Tried: the copy-constructed rotation (PSP form), position declared first, the axis as a named local or a temporary, a named angle local. Unused locals are dropped, so a dummy can't fill it. 2026-12-09 (agent-1): an unused `t4Matrix` local in eamath.h's preRotate, between the saved offset and setRotation, makes renderLines match (the extra slot sits exactly there), but it breaks calcPose and calcLookVectorFromPitchAndHeading in camera/race/racealgorithms and the PSP t4mat::preRotate has no such local, so the slot is specific to renderLines. `*this = *this * old` in preRotate 89.55%; a separate rotation matrix copied into *this 90.89%. 2026-12-12 (manager): preRotate as `*this = *this * old` in eamath.h (89.55%, and it costs racealgorithms and irradiance a match each, reverted), a copied matrix in a block (91.71%), `rotation = t4Matrix(rotation)` (90.86%). 2026-12-12 (w7): DevvyDont's //100% body explains the missing 0x40: its matrix `*=` is declared to return the matrix BY VALUE (with no return statement), and the ignored 64-byte return temporary is retail's extra slot. The PSP DWARF shows t4mat::operator*= as `void operator*=()`, the same display it gives the struct-returning operator*, so a by-value return fits. Ours is `void operator*=` in include/vector.h (about 38 .cpp users; calcPose and irradiance match with it), so this needs a whole-tree check; not changed. 2026-12-12: t4Matrix::operator*=(const t4Matrix&) returning a t4Matrix (as DevvyDont has it, but legal: `return t4Matrix();`, an empty-constructed temp, which reserves the 0x40 bytes without stores) matches renderLines but loses 18 matches across the tree (camera algorithms, cPS2GraphicsMan::RotateView/SetView/AppendView, cIrradiance::AddSunTerm, OnStartObjectUse, CalculateBaseTransform); `return *this;` adds a copy (93.68%). On Tour's DWARF has it as void. Not kept. 2026-12-12 (w2): matches only with a dummy by-value return; rejected (a file-local preRotate whose product-assign step returns an unused default-constructed t4Matrix gives the 0x40 slot). |
| visualfx/avalanche | `getFrameData__20tActiveAvalancheNodef` | 97.63% | equivalent | 2026-12-09 (was 96.20%): the emitter loop's time step as the PSP writes it, a ternary that repeats `time + cAvalanche::m_UpdateTimeStep * m_node->m_speed` in both the test and the chosen arm (the PSP calls UpdateTimeStep() twice), against a `last` local (the same with `last` written out); now 24 bytes short (was 28). Left:`this` in s0 instead of s1 (renames registers throughout) and three history-pointer stack slots in another order. Earlier notes: Same control flow, frame size and stack layout; register allocation only. Our inner emitter loop keeps the 30.0f constant in a callee-saved register (an extra fs7 save) where retail reloads it in the loop test, and `this` lands in s0 instead of s1, which renames registers throughout. Tried: do-while with an explicit precheck, while, for(;;) with a break, frameTime assigned in the test or carried between iterations (drops fs7 but CSEs the int frame), the test operands swapped, 30.0f * time, a local rate variable, passing true for the emitter's bool, one history pointer. The time/nextTime split (retail's mov.s fs3, fs0) needs nextTime as its own local. |
| visualfx/dynamicsprayfx | `updateRockSpray__15cDynamicSprayFX` | 99.49% | equivalent | Only the 1.0 of the three clamps: retail keeps it in its own temporary (ft3) and the `across` value in ft4; ours folds it into the saved 1.0 (fs0) one register lower. The chance is `braking < clamp(carve) ? clamp(carve) : braking` with the clamp evaluated twice, as retail does (a single local gives 83%, `>?` 79%). Tried: if/else, ternary and minf forms of the `across` cap (99.26-99.49%). DevvyDont's body only matches with a fake `if (self)` branch. 2026-12-12 (w7, DevvyDont //100% shape): a dt local for the speed factor and the update, the side flip through a `* -1` temporary, carve before brake, the two conditions nested, nested with the dt local (all 99.49%); the dot the other way (99.44%); a carving local clamped once (83.49%). |
| visualfx/dynamicsprayfx | `updateChunkySpray__15cDynamicSprayFX` | 97.73% | equivalent | All 25 float constants and the carve/brake and off paths match apart from two register swaps (s6/s7 for `&position` and the 0xE8 stride; fv0/fv1 for B8 and 1250.0). The gap is the landing loop: retail counts it up (`slti s7, 2`) and hoists 2.52 and 1.0 into fs9/fs0, so its two `<= 1.0` clamps compare against fs0 and preset a fresh 1.0 (`bc1tl`); ours turns the loop into a down-counter, leaves 2.52 in the loop and shares one unhoisted 1.0 between the clamps and the second jitter. Tried: preset, if/else and ternary clamps, do-while, unsigned, `<= 1`, `!= 2` and short counters, one function-scope `i` for both loops, `cps2kph(70)` for 2.52, and removing the jitter, scale or velocity block (the loop stays reversed every time). In the brake branch `FXRand(1.0f) * 200.0f` (not `FXRand(200.0f)`) keeps 200.0 out of a saved register, as retail does. 2026-12-12 (w2): the landing loop's emitter as a reference local (96.31%); no confman value matches 2.52, 1200, 55, 500 or 0.4 under a spray name. |
| visualfx/renderstateman | `update__15cRenderStateMan19eRenderStateQueryIdfff` | 93.33% | equivalent | Same logic and calls; the differences are register allocation and frame size (ours saves s6/s7, frame 0x360 vs 0x330), the early `id >= eRSCamera0` return (retail beqzl), the in-tunnel blend (retail keeps &m_inTunnel in a0 and picks between x*0.9 and x*0.9+0.1), the patch-resource inline (retail `andi 0xFF` on the RID, ours lbu) and the air-predictor bracket (retail max.s/min.s). Tried: reference/pointer/temporary forms of the tunnel blend (all 89.15% or worse), holding m_state[id] in a reference 2026-12-10 (w6): the first air bracket as `(total * 0.5f >? 2.0f) <? total` and a local copy of rider->PatchRID gave 91.82% (the max.s and the andi on the section now match). 2026-12-12 (w2): the patch-lit blend as one expression with no `target` local (93.33%, kept). Then: lit computed before the light/shadow copies (90.16%; as const references 84.38%), the irradiance getters used in place (84.90%), the old irradiance's term first (90.87%), the id test without the unsigned cast (91.68%). Note cIrradiance has a non-const member `operator*(float)` that scales in place as well as the free one, so which applies depends on the operand's constness. |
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

## sound/ssxAudio: `LoadMixes__9cSSXAudio` (96.68%)
Same instructions, stack slots and constants. Retail spills the hoisted `&mAudioMixes[0].musicLevel` to
`paLevel`-style addresses through a0/v0 in a different order in the prologue, and each `mAudioMixes[mNumAudioMixes].x =
value` store puts the index in v1 and the value in v0 (ours swaps them). Tried: `value` at function or loop scope, the
config-file object declared before `mNumAudioMixes = 0` (94.82%), a per-branch copy of `value`.
| render/ps2glow | `WriteFogDraw__15cPS2GraphicsManiiPPc` | 75.56% | equivalent | Fresh decomp (no DevvyDont body): the depth fog draw packet. Same packet words and loop; only register allocation and spills differ. Retail keeps 0x1000 in a saved register across the calls, spills x and the scissor bottom to separate stack slots (frame 0xD0 against our 0xB0) and keeps the column count in s5. Tried a scissor pointer local (68.10%), direct Unknown59B0[index] fields Y first (71.39%), and the screen height read early with the Y offset computed late (71.39%). 2026-12-11 (h2, 71.39% to 72.60%): the Y offset computed into the 0x1000 local, so the constant and the offset share retail's register. Also tried the height as its own local, an int 0x1000 with unsigned casts (both 71.39%). 2026-12-11 (w2): BEHAVIOUR FIX, 72.60% -> 75.56%: the closing XYOFFSET used `full`, which by then held the Y offset; retail reloads 0x1000 (now a literal). Left: retail spills x and bottom to sp+0x10/0x20 (caller-save around the GetScreen calls) and keeps the column count in s5. Tried: `full = 0x1000;` again (72.93), a height local (75.56), unsigned long x/y/bottom (70.75), unsigned long x and bottom (65.05). |
| inline/uithing_3A4900 | `__8cUIThing` (and `__Q28cUIThing10tAttrThing`) | not attempted in source | - | Both match with an inline `tAttrThing()` that sets mOrientation, mActive, mEnabled, mVisible = 1 and mPivot = 9 (the rest 0), as #pragma implementation copies of ui/uithing.h. But adding that constructor makes cUIThing(cUIScreen*, cUIThing*) in ui/uithing stop matching (it would run it too), so it is left out for now. |
| inline/rider_140738 | `__11cRiderState` | missing | equivalent | The constructor is now the implicit one: PatchRID and IntersectRIDList are tInvalidResourceID (whose constructor stores -1), which gives retail's array-constructor loop, and synthesizing it where cRider::cRider first needs it is why that calls it instead of inlining it (cRider::cRider matches). The objdiff build of inline/rider_140738 doesn't emit it because nothing in that unit uses the constructor. |
| object/instancenode | `buildMeshMat__13cInstanceNodePC15tInstanceRecordiR8t4Matrix` | 99.48% | equivalent | Only stack slots in the parent walk differ. Retail multiplies `transform * scaled` (the reverse of vector.h's animscalemult, which puts the parent first) and passes both that product and the final `transform * root` through an extra 0x40 temporary, as an inline returning a matrix would; the explicit scaled-matrix code here has no such temporary. Tried: animscalemult (98.21%, product reversed), named result matrices. The parent index reuses `mesh` (retail keeps both in s0) 2026-12-10 (agent-1): the PSP's `animscalemult(const t4Matrix& local, const t4Vector& scale, const t4Matrix& m)` overload (returns m * scaled local) as a static inline in the parent walk: 98.25%, also with a named chained local (DevvyDont). 2026-12-12 (w7, DevvyDont //100% shape): 99.15% -> 99.48% by scoping the first mesh's scaled offset in its own block, as DevvyDont does. Retail's frame is still 0x20 bigger: it keeps two more vector temporaries in the parent walk. Tried with the block: a chained matrix local (99.48%; declared outside the loop 94.31%), the scaled offset in its own block, scaledLocal declared before localOffset or before the axes, the offset built through a t4Vector constructor (all 99.48%), the offset scaled before the axes are copied (91.11%). 2026-12-12 (opus-hard-1): the scaled offset built with the four-float constructor (99.44%). |
| inline/ovstatehud_21CBA0 | `renderFinishMessage__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPQ213cOVStateHUD1P13tHUDRiderInfoib` | 95.50% | equivalent | Same instructions and constants. Retail multiplies size by elemScale into fv0/fv1 and loads the two pivot bytes (`lb a6`/`lb a5`) after the size stores, next to the calcElemPos jal; ours swaps fv0/fv1 and schedules the `lb`s between the multiplies. Tried y-before-x (93.8%) and an inline `scaleSize(t2Vector&, const t2Vector&)` helper (no change). |
| inline/ovstatehud_21CBA0 | `renderFinishMessage__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPQ213cOVStateHUD1P13tHUDRiderInfoib` | 95.50% | equivalent | Same instructions and constants. Retail multiplies size by elemScale into fv0/fv1 and loads the two pivot bytes (`lb a6`/`lb a5`) after the size stores, next to the calcElemPos jal; ours swaps fv0/fv1 and schedules the `lb`s between the multiplies. Tried y-before-x (93.8%) and an inline `scaleSize(t2Vector&, const t2Vector&)` helper (no change). 2026-12-12 DevvyDont's //100% form (the font pointer cached in a local, the game mode as a signed char): no gain; the difference is where the pivot loads sit around calcElemPos. |
| inline/ovstatehud_21CBA0 | `renderUberChar__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPQ213cOVStateHUD1P13tHUDRiderInfoiiR8t2VectorRC8t2Vectorii` | 93.39% | equivalent | Same frame and calls (1512 bytes against 1520). 2026-12-10, from the DevvyDont body: the element colour goes through a `tARGB* c = &colour` pointer (getColour, renderBitmap), which gives retail's spilled &colour. Remaining: in the inlined renderGlow retail copies the glow colour (info+0x54) to the first stack slot and then the position and size, where ours copies the position and size first; a caller-side colour copy puts it first (94.08%) but adds a second copy (1540 bytes). Tried: a letter def pointer (89.61%), glow copies declared at the point of use (90.93%). |
| util/menu | `render__21cUnknownGraphMenuItemRC5tRect` | 97.05% | equivalent | Same instructions, size and frame layout apart from one register: GCC keeps `%hi(kGraphLineColor)` (the curve colour) in s7 from early in the function, which costs an extra saved register (frame 0x1F0 vs 0x1E0) and shifts a few registers in the curve block. Tried: setGraphColour for the box colour too (91.5%). Block-scoped uv/position (sharing retail's sp+0x110 slot) and the const tARGB& helper (colour reloaded after the draw-layer store) got it from 81% to 97%. |
2026-12-06: eight while/for forms with `cur != 0 && !(key < cur->mKey)` as the loop condition and the step through
`(*link)->mHashLink` or `cur->mHashLink`: 72.97-78.91%, none better.

## fe/festatenetmainmenu: onWidgetEvent__13cFEStateStatsP8cUIThingUi (94.76%)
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

## ai/riderhandler: `__13cRiderHandleri` (97.89%)

- **Best:** 97.89% (`scripts/check_func.py ai/riderhandler __13cRiderHandleri`).
- **Matches:** frame (0x1270), every base ctor call, the cRailslideMotion inline body, and the hand-written tail
  (RiderHandler = this, MotionState = MS_Num, ControlState = CS_Num).
  - 2026-12-09: abd9fd436 gave cHandplantMotion and cWipeoutControl inline ctors in their headers, which GCC inlined
    here (68.59%, 6068 bytes). Their ctors are now declared in the class and defined out of line in their inline/
    units (both copies still match), so this ctor calls them as retail does (97.89%).
  - cGroundMotion, cHandplantMotion and cWipeoutControl have explicit out-of-line ctors (retail calls them; renamed
    from func_0013C650/func_00141480/func_00142388).
  - cRailslideMotion has an inline PSP ctor (SplineID = Invalid, RailOffCenter = 0, RailNorm = ZAxis).
- **Differs:** register/stack-slot allocation and scheduling of the compiler-generated virtual-base vtable fixups (the
  stack vtable copies), which adds two short-loop nops on our side. Also, retail stores -1 to SplineID (0xD4) twice: the
  PSP tResourceID() sets m_ID = -1 while ours is empty. Making it -1 here gives only 85.44%, so it is left alone (that
  header is project-wide).

## ai/motion/railslidemotion: checkTerrainCollisions__16cRailslideMotion (98.51%)

- **Best:** 98.51% (`scripts/check_func.py ai/motion/railslidemotion checkTerrainCollisions__16cRailslideMotion`).
- **Differs:** same size, logic, calls and constants; only the stack slots of the stuck-rider block differ. When the
  front is not straight into the terrain, retail builds the slid direction with its temporaries at 0x3D0-0x400
  (Inorm*into at 0x3E0, front - that at 0x3D0, the normalised direction at 0x3F0); ours puts the named locals at
  0x3D0/0x3E0, and retail keeps the rider pointer in a register across both branches where we reload it.
- **Tried:** a single expression (97.80%), named along/normal/dir locals (98.12%), a local only in the first branch
  (98.28%), a ternary for the stuck velocity (95.47%). The PSP keeps getFront() in a const reference and copies
  Inorm*into into a named vector (kept here).


| util/gamelink_real | `gameLinkCreateThread__FPFPv_vPvi` | 95.74% | equivalent | Same calls, stores and results. Retail does not thread the failed stack allocation past the final `if (!thread->Stack)` (it branches to the reload at 0x88) and keeps the reloaded Stack in a0, so the inlined free re-tests a0 without a load; ours jumps straight to the `if (thread)` test and reloads Stack into a0 there. Tried: an inline destroy helper (second half of gameLinkDestroyThread, and all of it), a single `return thread` with `thread = 0`, and the test inverted (`if (thread->Stack) return thread;`). |
| sound/midisys | `MIDI_Play__9cCrowdSys` | 98.43% | equivalent | First written 2026-12-10 from the DevvyDont body (cMidiSys_PlayMidi): same calls, stores and loop. Left: retail computes the MIDIBANKS entry address (inst*8 + Unknown10) again for the data read inside the radius test, keeping only Unknown10 in a register (a3); ours reuses the entry address from the bank read, which frees a register and shifts the allocation (1124 bytes against 1136). Tried: the data read straight into the SNDMIDI_play call (93.44%), offset-first address order, an int-array view (90.04%), a typed 8-byte entry, the handle declared after the bank (95.12%), the radius and bank tests split. 2026-12-12 (manager, 7 tries): retail recomputes the bank entry address inside the if and reloads the play-options pointer after BANK_Handle. An entry struct indexed or through a pointer helper (96.53%), an int array (90.04%), no data local (93.44%), handle declared after bank (95.12%), nested ifs (96.53%), data read after SNDSYS_entercritical (93.44%). 2026-12-12 (opus-hard-1): 98.43% with BANK_Used/BANK_Handle going through the PSP accessors cBankInstance::GetStatus()/Handle() (as DevvyDont's inline helpers do); registers only now. DevvyDont's BANK_Used returns bool, but the PSP DWARF has int, so not tried. |
| render/ps2graphicsman | `__12cPS2GridMeshiiP15cPS2GraphicsMani` | 80.18% | equivalent | Same stores and calls. Retail stores the members in the order m_iStripLen, m_pGfxMan, Scale, PackScale, m_iWidth, m_iHeight, m_iNumStrip, and stores Unknown1AC[1] and Unknown1B4[0] as soon as it computes them, then reloads Unknown1B4[0] for the first BuildPacket call (4 bytes longer). Ours keeps them in registers and stores them after Unknown1B4[1]/mbOK. Tried: an initializer list (72.70%), several assignment orders (72.55-72.70%), SetScale (58.16%), an else branch instead of the early return, a local mem pointer (best, 80.18%), Unknown1B4[0] from Unknown1AC[1] |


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

| tagfile/tagfile | `_TagFileAddTagToMap` | 91.3% | equivalent | Same stores and result. Retail copies the entry pointer with a daddu and reloads _TagFileData after storing the value at +0xC; ours keeps it in a register. Tried: a pointer-typed value field (no change). 2026-12-06: the reload position is an alias rule: GCC 2.95 lets a struct-member store through a pointer skip a fixed-address scalar like `_TagFileData`, so retail's store at +0xC is not a member store. With `memcpy(&entry->unk0C, value, 4)` or a cast (`*(int*)&entry->unk0C`) the reload moves after the store as in retail, but the registers shift (67.8%). The `daddu a3, v0` copy at the join stays unexplained: a second variable copied after the `if` is removed by copy propagation; also tried an index variable and reassigning `entry` inside the `if` (78.8%) |
| dirtysock/dirtyelf | `_DirtyElfRelocateSection` | 99.01% | equivalent | Only two things differ: the register holding imports->base in the import-slot remap, and the order of two argument moves before DirtyElfGetSymbolAddrByIndex. Tried a pointer or offset local, unsigned compares, indexed table access and reversed operands. |
| tagfile/tagfile | `TagFileProcess` | 97.7% | equivalent | Same state machine, calls and results. Retail loads `*state` again for the `!= 2` test after the `== 0` test; ours keeps the first load. Tried: an if chain for the open step's error (89.5%; the switch fixed the layout), store order of the reset. 2026-12-06: the real difference is the scheduler: ours moves the first `*state` load above `error = v0` (so the load lands in v1 and the second load is dropped), retail keeps source order (load in v0). An empty `do {} while (0);` between the call and the test (a compiled-out assert would look like this) pins the order and gives 99.48%, but its loop note aligns the next label and adds one nop retail does not have, so it is not the answer and was not kept. Also tried: nested ifs, comma expression, `state[0]`, a switch on `*state`, the loop around the call alone (same nop), around the size check and call (97.1%), around both checks (97.6%), around everything (96.1%), and the rest of the function in `do { ... break; } while (0)` (loop pass hoists constants, frame grows) 2026-12-12 (manager, DevvyDont structure): the state test nested (`if (*state == 0) { if (unk74 != 0) return 8; }`) and direct `return _TagFileConvertSFIOError(error)` for the two early exits: no change (97.71%). Retail: `lw v0,(state); bnezl v0, next; lw v1,(state)`, a second load of *state in the branch-likely slot. |
| dirtysock/lobbyapi | `LobbyApiUpdate` | 99.38% | equivalent | Same instructions as retail (6300 bytes plus the trailing alignment nop). The only rows check_func flags are relocations: the string literals (our `[.sdata]+N` at the same addresses as retail's D_004A48xx, based at 0x4A4870) and two `lui s5, 0x4a` that retail leaves raw (a %hi shared by two paths) against our `%hi([.sdata])`. match_rules only pairs a raw lui with a named symbol, as for fe/ovstatenewrecord onGainTransition (#5189). DevvyDont port, first try |
| snd/cmn/ssysinit | `SNDSYSI_init__FPvii` | 97.4% | equivalent | Same install check, heap set-up, getopts/setopts, chan and banklist allocation, platform init with its failure path and srcchancfg3d table. Only the li 0x7F for Unknown175 is scheduled before the Unknown330 store instead of after it. Tried: every order of the four stores after SNDSYS_leavecritical, unsigned or volatile field types, a void* Unknown330, a local SNDGLOBALSTATE pointer (91.1%) |
| lib/spch/spchevnt | `iSPCH_ClearEvent` | 99.24% | equivalent | Register names only: retail keeps the D_0044FFF8 base in a5 and slot*4 in a4, ours the other way round. Same instructions otherwise. Needs `int next = -1` (the -1 stores reuse it), `while (next != -1)` with a separate `(unsigned)next >= 16` break (a combined test folds the -1 check away), `active != 0` as the main branch, and `voices[next].active = 0` before `next = voices[next].next`. Tried: slot as unsigned int / unsigned char, declaration order, slot = 0 up front |
| lib/spch/spchbank | `iSPCH_SetCycleBits` | 99.76% | equivalent | Same loads, divides and bit loop. Retail computes r*width twice (written as `(r + 1) * width`, which got it from 84%), then forms the bitmap pointer as `(first >> 3) + 1` added to data after the `remaining > 0` test; ours does the +1 before the test and adds in the other operand order (one addiu/addu pair). Tried: the pointer inside the if (80.41%), a byte local (89.43%), `&data[(first >> 3) + 1]`, `data + 1 + (first >> 3)` and `(first >> 3) + 1 + data` (95.41%), `data + (first >> 3) + 1` (best) 2026-12-08: computing `first = (first >> 3) + 1` before the remaining test and `p = data + first` inside it gives 99.76%; only the final addu's operand order differs (data + first, first + data, &first[data] and an unsigned add are the same). |
| lib/spch/spchpick | `iSPCH_CheckTemplateSample` | 97.50% | equivalent | Register names only: retail builds the bitmap pointer in a3 (width's register), and ours uses a1 (the slot's). Tried: col += width*row (84% -> 97.5%), the width read at the top, an inline helper shared with iSPCH_SampleExists's shape, and the order of the n and p statements |
| lib/spch/spchevnt | `iSPCH_AddEvent` | 95.23% | equivalent | Same code and size. In the linked branch retail builds the voice-state base in a3 and reads a[slot] into a2 (ours uses a2/a1), and it lays out the level load as one lhu per branch with two jumps where ours joins first. Tried: the bounds check as && (branchy, 91.7%), & and a ternary (87-93%), good = a < 16 then cleared when b >= 16 (95.2%), one call per branch, the level as int/unsigned short/sound pointer, an unsigned slot, declaration orders, and the bank search in pointer vs indexed form (88.9% -> 93.7%) |
| sound/ssxSFX | `BigChallengeBegin__9cSSXAudioUi` | 98.40% | equivalent | Same code and size; registers only. Retail keeps the music system pointer in s1 and the music event in s2, ours the reverse. Tried: a `switch` on the radio state (94.88%; retail folds it to a range test), `state >= 1 && state <= 3` with an early return (the current form), a `cMusicSys*` local at the top (uses a fifth saved register), from the state test on or after the radio block (97.38%), `event` declared at the top, declared just before the switch, or set only in the cases with a default (97.93%), the radio block as an if/else, and a `switch` without a state local (95.90%). 2026-12-09 (agent-1): a `cMusicSys*` local at the state call used for the tail (97.38%, also with `event` declared first), a music local after the switch (98.40%), `event` declared just before or after the state local (97.03%), an unsigned `event` (93.70%), `(unsigned)(state - 1) < 3` (98.40%). |
| sound/ssxSFX | `WipeoutHit__9cSSXAudioP6cRider` | 99.89% | equivalent | Same code and size; registers only: retail keeps the bank in s7 and the patch in s6, ours the reverse. The two powder surfaces are an if/else-if pair with the same body (`== 2 || == 3` folds to a range test, 97.61%; a switch gives 98.50%). Tried: patch declared first, bank declared late, at the top or set in the else branch (99.23-99.31%), an unsigned patch, `0x30 +` first, a pick local, patch initialised, the declarations before the table or after vol, the inverted test (96.46%), a default-first switch (96.80%). 2026-12-10 (agent-1): DevvyDont's order (bank then patch in both powder branches, bank/patch declared before the volume clamps) 99.90%; DevvyDont itself only matches with a goto into the deep-powder branch. 2026-12-12 (manager): bank set before patch (99.90%), the two surface tests merged with || (97.6%), patch/bank declaration order and position (99.92%, no change). 2026-12-12 (opus-hard-1): DevvyDont's goto form (one shared label for the two powder tests, bank set before patch, bank/patch declared before the clamps) is a full MATCH, but the user ruled goto out for C++, so it is not used. Structured forms tried, all with that declaration order: a bool flag set by the second test only when the first fails (98.86%), an int flag set in an else-if pair (98.51%), the flag set by two independent tests (97.13%), the negated && test with the random branch first (96.49%), nested ifs (97.73%), | of the two compares (97.64%), || (97.64%), an inline IsPowderSurface helper with early returns (98.79%), the else-if pair with bank before patch (99.90%). |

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
- `LoadTriggerBank__9cSSXAudioPcRi` (sound/ssxSFX, 93.22%, equivalent, first written 2026-12-07): same instructions;
  retail sets up the `sprintf` call as ext (t1) low half first, then format and "data/", with the folder (a3) in
  the delay slot; ours loads format and "data/" first and puts the ext low half in the delay slot. Tried: string
  literals, locals for the folder, "data/" or the ext (92.85-93.22%), and non-const externs.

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

| lib/spch/spchpick | `iSPCH_ChooseSentence` | 74.30% | equivalent | Same logic and calls, 44 bytes short. Retail keeps the sentence count on the stack (frame 0x280; ours 0x270 with it in s7), keeps the flag t4 = 1 and tests it before the loop (ours folds it away), builds the context match flags with movz (ours sltu), and has the loop's hoisted rec+0xC and &q spilled. Tried: do/while, for and while(1) loops, flag forms for the two switch cases, an inline chance roll, an inline context-mask helper, the context pointer as a macro and as an inline. 2026-12-12 (opus-hard-2): read end to end against the retail asm for missing behaviour: none; the calls and their arguments, the repeat test, the filter mode, the context-mask switch, the roll and the choice-entry clears match; the t4 flag is a constant 1 either way. |
| lib/spch/spchpick | `iSPCH_ChooseSamples` | 94.89% | equivalent | Same logic and calls, 8 bytes long. Registers only for the most part: retail keeps q in s2 and the row pointer in s1 (ours swaps them), and puts the next-row pointer at 0x1C and s + 0xC at 0x20 (ours swaps them). Tried: declaration orders, a rows local against s->rows, pointer step in the for header, mask constants (~3 and 0xFFFFFFFC), one and two copies of the post helper. |
| snd/cmn/stagpat | `SNDBANKI_playtimbre__FiiPvP11SNDPLAYOPTSP15SNDIPATCHHEADERiii` | 89.8 | yes | Register allocation: retail hoists 0x7F into s7 for the pan/level clamps and the /127, ours hoists &index into s8 (so 0x7F is reloaded and sp+4/sp+8 become ori). Tried loop shapes, clamp forms/macros, a variable for 127, -fno-force-addr, statement order. |
| snd/cmn/slib | `iSNDcalcvol__Fi` | 99.81% | equivalent | Two instructions: retail converts the volume table index through ft2 (`cvt.w.s`/`mfc1`), ours through fv1. Tried: an index or scaled local, operand order, a table pointer local, explicit pointer arithmetic |
| visualfx/ps2lensfx | `sampleZBuffer__13cPS2LensFxManR10cLightHaloRf` | 99.75% | equivalent | 99.75% since 2026-12-12 (w7): TRXPOS is built 64-bit, `sampleX | (unsigned long)sampleY << 16` (retail uses dsll), and the clamp is `(visible - half) / half >? 0.0f` (fMax: 99.49%). What is left: samples and visible swap float registers (retail ft1/ft3, ours ft0/ft1). Declaration order, `visible = samples = 0` and initialising one from the other made no difference. Before: Same GS readback (FINISH packet, BITBLTBUF/TRXPOS/TRXREG/TRXDIR local-to-host packet, the D1/D2/VIF1/GS_CSR waits, the VIF1 receive into Unknown6510) and the same counting loop and result. The packet setup at the top differs in registers and store order (retail writes the TRXDIR address word 0x53 right after BITBLTBUF data). Tried: the TRXDIR line at every position in the packet block (93.65-96.87%), the display mode indexed in place instead of through a pointer (88.11%). The inner-loop sample pointer as `&Unknown6510[(y * W + x) * 3]` (a per-row pointer gives 87.90%), and a single `depth = result` at the end is needed. |
| snd/cmn/slib | `iSNDcalcvol__Fi` | 99.81% | equivalent | Two instructions: retail converts the volume table index through ft2 (`cvt.w.s`/`mfc1`), ours through fv1. Tried: an index or scaled local, operand order, a table pointer local, explicit pointer arithmetic 2026-12-12 (opus-hard-1): the table read through the PSP type (SCALINGTABLE::xlate), an explicit float cast, table and volume locals, 127.0f * vol: no change (the index conversion register only). |
| visualfx/ps2lensfx | `sampleZBuffer__13cPS2LensFxManR10cLightHaloRf` | 96.87% | equivalent | Same GS readback (FINISH packet, BITBLTBUF/TRXPOS/TRXREG/TRXDIR local-to-host packet, the D1/D2/VIF1/GS_CSR waits, the VIF1 receive into Unknown6510) and the same counting loop and result. The packet setup at the top differs in registers and store order (retail writes the TRXDIR address word 0x53 right after BITBLTBUF data). Tried: the TRXDIR line at every position in the packet block (93.65-96.87%), the display mode indexed in place instead of through a pointer (88.11%). The inner-loop sample pointer as `&Unknown6510[(y * W + x) * 3]` (a per-row pointer gives 87.90%), a single `depth = result` at the end and EA::Math::fMax for the clamp are needed. |
| render/ps2graphicsman | `DrawSprite__15cPS2GraphicsManRC8t4VectorRC8t2VectorN22RC5tARGB` | 99.34% | equivalent | Same packet and calls. Float register allocation differs; the rest is the reloc-only %lo(D_30000060) uncached-address artefact and register choices inside the AddDMAToWorld inline. Tried: reordering the statements in the inline (worse for every user of it). |
| render/ps2graphicsman | `UpdateViewMatrices__15cPS2GraphicsMan` | 99.24% | equivalent | Same instructions; two adjacent addiu are swapped. |
| render/bxps2ds | `closeList__9cGSPacketRPUli` | 95.22% | equivalent | Same stores in the same order. Retail uses one more register (it keeps `this` in t1, ours in t0) and 4 more bytes. Tried: the DMA call tag in a local before or between the writes, the static buffer's address in a local, the GIF tag constant in a local (worse). |
| render/ps2graphicsman | `Update__12cPS2GridMeshP8t3VectorP5tARGBP8t2Vector` | 92.54% | equivalent | The third Update overload (positions, colours, UVs), with the same size as retail. Left: one more 4-byte stack slot shifts the later spill offsets; retail loads m_iWidth before storing the bumped row offset at the end of each inner loop (bnez with the store in the delay slot, ours bnezl) and has a nop before each inner loop. Tried: the second fill through Unknown1A0, buffer ^ 1, !buffer, a new or top-level zero variable, an inline fill method taking the buffer (81.93-92.54%) |
| render/ps2graphicsman | `BeginMenuVertices__15cPS2GraphicsMani` | 82.73% | equivalent | Same size, calls and packet words (GIF/VIF tags written through `Unknown5A2C`, reloaded per store as retail does). Only the instruction scheduling of the 64-bit tag arithmetic and the order of the constant ORs differ. Tried: named temporaries for the GIF tag and the word count (no change). |
| render/ps2bezierman | `DrawSpecularPass__13cPS2BezierManPC17tBezierCacheEntryPC12tPatchRecordiPCiPC11tPatchEntryRPUl` | 99.64% | equivalent | Same instructions and order; only register numbers differ: the unpack tag, the 0x20000000 constant and the Unknown360 address, and the temporaries of the inlined defer-packet add (as in DrawProjTexPasses). Tried: the vif pointer computed before p[18] (98.64%; inline in p[19] 96.16%, after p[19] 97.60%), `entry->Flag * 8 + vif` (98.69%, other address forms 98.64%), constant-first tag operands, a matrix pointer local, and five forms of the defer add (no local for Unknown69CC0 96.13%, separate NumPackets++ 97.39%, the rest no change). 2026-12-10 (w6, was 98.69%): the defer add as a shared queueDeferPacket inline; only the 0x20000000 tag and Unknown360 address registers are left (DevvyDont pins a register there). Also: Same instructions and order; only register numbers differ: the unpack tag, the 0x20000000 constant and the Unknown360 address, and the temporaries of the inlined defer-packet add (as in func_0038D448). Tried: the vif pointer computed before p[18] (98.64%; inline in p[19] 96.16%, after p[19] 97.60%), `entry->Flag * 8 + vif` (98.69%, other address forms 98.64%), constant-first tag operands, a matrix pointer local, and five forms of the defer add (no local for Unknown69CC0 96.13%, separate NumPackets++ 97.39%, the rest no change). 2026-12-10 (w6, was 98.69%): the defer add as a shared queueDeferPacket inline; only the 0x20000000 tag and Unknown360 address registers are left (DevvyDont pins a register there). Also: Same instructions and order; only register numbers differ: the unpack tag, the 0x20000000 constant and the Unknown360 address, and the temporaries of the inlined defer-packet add (as in DrawProjTexPasses). Tried: the vif pointer computed before p[18] (98.64%; inline in p[19] 96.16%, after p[19] 97.60%), `entry->Flag * 8 + vif` (98.69%, other address forms 98.64%), constant-first tag operands, a matrix pointer local, and five forms of the defer add (no local for Unknown69CC0 96.13%, separate NumPackets++ 97.39%, the rest no change). 2026-12-12 (w2): DevvyDont's //100% body is a FAKEMATCH (an FM_REG("$8") pin on the 0x20000000 GIF tag constant); its plain form is 99.81%. Not ported. |
| render/ps2bezierman | `QueuePatches__13cPS2BezierManiiPC11tPatchEntryRPUl` | 98.61% | equivalent | Same instructions. Left: register numbers around the DMA call tag, the texture stores and the program table load (retail loads D_0044B9D0[level] between the p[3] and p[4] stores), and the known register numbering of the inlined defer-packet add (see the LockFrameToTexture section). Found: the toggle tests need the disabled case first (bnezl, 93.59% → 95.79%); 0x80000 is clamp mode 2 and 0x100000 mode 1, in that case order; the call tag must be a local computed before the texture stores (97.40%). Tried: the table local before p[4] (97.35%), or with the call tag (88.49%), or right after the texture stores (92.75%). Also: Same instructions. Left: register numbers around the DMA call tag, the texture stores and the program table load (retail loads D_0044B9D0[level] between the p[3] and p[4] stores), and the known register numbering of the inlined defer-packet add (see the LockFrameToTexture section). Found: the toggle tests need the disabled case first (bnezl, 93.59% → 95.79%); 0x80000 is clamp mode 2 and 0x100000 mode 1, in that case order; the call tag must be a local computed before the texture stores (97.40%). Tried: the table local before p[4] (97.35%), or with the call tag (88.49%), or right after the texture stores (92.75%). 2026-12-12 (w2, DevvyDont //100% body): 98.25 -> 98.61% with the VU program row read after p[3]'s store, as DevvyDont orders it. Left: v0/v1 swapped between the draw-state pointer and the 0x5000 of the DMA call tag. Tried on top: p[2] before p[1], texture locals, the call tag built after the first texture store, an explicit UL constant, the buffer address as an unsigned int local (98.61 each); the call tag written straight into p[0] (96.60); the program word by byte offset (98.25). Also (member-local lead): the texture ids stored straight into m_pCurrentDrawState instead of through SetTexture's texid pointer (97.19; through int locals 98.61). |
| render/ps2bezierman | `DrawSparkles__13cPS2BezierManPC12tPatchRecordPC11tPatchEntryRPUl` | 96.02% | equivalent | Same instructions. Two differences: retail loads the 1/3000000 literal before cDetailSystem::m_PS2SparkleCount (ours the other way round, so the float registers of the diagonal dot product differ), and the register numbers in the inlined defer-packet add, the known AddDMAToWorld issue (see the LockFrameToTexture section). The three quadword copy loops match. Tried: the density product as a local before or after the diagonal, the literal first, the dot product in a local, a reference-bound diagonal (all 96.02%), a copy-constructed diagonal with -= (89.66%) or one assigned after declaration (86.80%), and the defer add as a file-local inline (no change). |
| render/ps2bezierman | `QueueMixedPatch__13cPS2BezierManiPC11tPatchEntryPCUcRPUl` | 97.65% | equivalent | Same instructions. Left: the known register numbering of the inlined defer-packet add (see the LockFrameToTexture section), which also moves the 0x30000000 constant from a7 to a2, and one store (p[4] = 0) scheduled before the program table index load instead of after. Found: the lod word must be read as a signed int (lw), and the table indexed as `[(Flag + 2) * 2]`. Tried: p[4] after p[5] (no change). |
| render/ps2bezierman | `DrawPatches__13cPS2BezierMan` | 97.18% | equivalent | Same instructions, size 4636 vs 4640 (one loop alignment nop). Left: the float registers (retail gives the constants 1/(2 pi), 1.0 and 2 pi f20-f22 and the angles f23-f25; ours the other way round), the spill slots of `unknown` and the defer manager + 0x68000 base swapped (0x23C/0x238), the cDetailSystem sparkle loads for Unknown430 scheduled before the Unknown420 store instead of after, and register numbers in the second defer entry add. Found: the A and B matrices are the 16-float column-order t4Matrix constructor, declared A then B in an inner block, then `rotation = b * a` and `Unknown360 = rotation * D_005049C0` as two statements (stack slots match, 89.74% → 91.19%); the cache loops reload Unknown0C and read entry->Patch into a local before the test (91.14%); the texture key is read before the SetTexture calls (93.84%); the defer entry find-or-add returns early when Find hits and fills a new entry through its own local (96.01%); the queued loop reads the program table and Flag into locals before p[4] (96.42%). Tried: Unknown430 after the draw state setters (91.34%) or before Unknown420 (no change); Unknown420 through a pointer (no change); `unknown` read after mViewIndex (94.78%), after the camera position (94.22%) or in the queued block (91.51%); the wrap helper assigning its result to its parameter (no change). 2026-12-12 (opus-hard-2): the angles as DevvyDont writes them (each variable holds the raw product, then `frac(angle * 1/2pi) * 2pi` back into it) give retail's float registers for both angle blocks: 97.18%. Left: the deferMan/unknown spill slots swapped, the v0/v1 order of the rotation product's two matrix addresses, and the sparkle-size loads, which ours schedules above the colour store; storing the colour first, or the sizes through float pointers (DevvyDont), changes nothing. 2026-12-12 (w2, DevvyDont's form): the wrap as a separate frac inline `x - (float)(int)x` or one expression, and the angle products computed into locals before wrapping (both angle pairs, either declaration order): all 96.42. DevvyDont's body copies the shine/sparkle matrices through a volatile helper (Mat4CopySetReorderVolatile), so it is not portable as is. |

## Precedent: file-local matching helpers (ruling of 2026-12-07, worker bulletin 388)

cRider::RenderShadow (task 1327, 99.55%) matches only when each foot's skeleton matrix comes through an inline that
returns it by reference; indexing `getSkelMatrices()[i]` directly puts the multiply first. The PSP's cAnimModel has
no such accessor. Ruling: a `static inline` helper local to the `.cpp` (never in a header, never a new class member)
with a descriptive name and a one-line comment saying it has no PSP counterpart is allowed, like the `Unk*` helpers
in lib/spch, but only when it reaches MATCH. Functions that already match without it aren't rewritten to use it.
- `restartstream__FP15STREAMHEADERtagi` (realcore/file/cmn/stream, 97.80%, equivalent, first written
  2026-12-07): same size and calls; registers only in the first loop (retail loads `datastart` and copies it to the
  chunk pointer, ours loads the chunk pointer directly), in the order of two loads and in the end-chunk stores.
  Tried: `datatail` and chunk locals, switch / continue / `for (;;)` loop forms, direct field expressions.
  2026-12-12 (manager, DevvyDont structure): datastart/dataend in locals before the wrap test, the else-if room check, `(partial & 0x3F) == 0`, `actualbufferstart - (partial % 0x40 - 0x40)`, readblocksize passed to FILESYS_read, `datastart += size`, the chunk pointer declared outside the loop: all 97.80%. Left: retail copies the loaded datastart into a0 for the chunk and forms &mutex (s0) after the skip loop; ours before it.
- `SNDI_precalcaztospkrvol__Fv` (snd/cmn/satospkr, 72.86%, equivalent, first written 2026-12-07): 4 bytes longer. 2026-12-12 (opus-hard-2): read end to end against the retail asm for missing behaviour: none; the clears, the three equalpower cases, their arguments and table stores, and the no-break speaker loop match.
  Same calls and table writes; the rounding's result register, the order the loop's addresses and `az + 1` are
  formed and the registers after them differ. Tried: forms of the inlined `SNDI_ftoiround`, a channel-count local,
  `continue` for the one-channel case, the position of the `angle` assignment, a reassigned `turn` local (needed
  for retail's `subu`).
- `SNDI_midiparsenoteon__FiP11SNDMIDICHANii` (snd/cmn/smidi, 92.57%, equivalent, first written 2026-12-07): one
  `addiu` of the partial table address is scheduled later, and the option stores use other registers and load order.
  Tried: option store order, operand order, an `unsigned short` azimuth local and casts, loop forms.
| snd/cmn/sst | `SNDSTRMI_parseheader` | 96.37% | equivalent | Same calls, stores and tests, same size. 2026-12-09: walking `userdatasize` with an `int* size` pointer (retail advances one in s2) and testing `if (current)` first gives 83.29%. Left: retail indexes `puserdata` as base + a running byte offset with no index left, keeps the constant 3 in s8 (so &Unknown018 is reloaded from the stack for memcmp), and does not fold the `current->next` load into a branch-likely. Tried: an `SNDSAMPLEATTR* attr` pointer (82.76%), info and/or `info.type = 3` outside the loop (81.5%), a `void** data` base (78.9%), unsigned or outer `i`, `*size++ = 0`, re-reading `stream->Unknown134` in the branch (84.96% but 16 bytes too long), assigning a `current` local then storing it (82.2%). Before: ternary and if/else for the next request; volatile on the request pointers (volatile next gives 82% but breaks SNDSTRMI_getrequestptr). 2026-12-10 (agent-1): the DevvyDont body's form, `i` and `j` at function scope, a while loop that clears `userdatasize[i++]`, totalframes stored before the continuation flag, and the event struct declared at the top, with our `current` local head kept: 96.37% (8 bytes short). Left: ours folds the `current->next` load into a branch-likely where retail branches with one shared store, and stores the data rate before loading the memcmp arguments. Tried since: DevvyDont's `== 0` head with no local (95.49%), a ternary on `current` either way round (89.97%, 90.07%, right size), the ternary on the member (87.92%, 88.14%), `current` reassigned then stored once (89.24-89.30%). 2026-12-12 (manager, DevvyDont structure): the head test on the member itself (`== 0` arm first, 95.49%, 8 bytes long), with `__builtin_memcpy` for the attr copy (same), the local tested `== 0` first (96.31%), a ternary (89.97%), the next pointer in a local stored once (89.30%). 2026-12-12 (opus-hard-1): DevvyDont's //100% head choice (test and re-read stream->Unknown134, no local) is worse (95.49%); with the stream handle no longer volatile it stays 96.4%. |
| snd/cmn/sst | `SNDSTRMI_parsedata` | 95.33% | equivalent | Same logic. The second inlined byte swap gets its own stack slots (0x38/0x3C) where retail reuses the first one's result slot at 0x30, which shifts the registers around it. Tried: union, array, unsigned and const-reference forms of the swap, shared locals for the two swaps (91%), and a conditional expression. |
| snd/cmn/sst | `SNDSTRMI_create` | 94.7% | equivalent | Same logic and calls. Retail keeps the buffer and the stream in two registers; ours spills one more value, which changes the register assignment. Tried: reusing the loop index, placing the handle copy at several points, advancing the buffer pointer itself. Also: The buffer pointer is not copied to the stream register before memset as retail does it (ours folds the copy), and the options pointer spills to a different slot. Tried the DevvyDont statement order, node index or pointer loop, a buffer cursor, store order. 2026-12-12 (opus-hard-1): 94.7% with the stream handle at 0x00 no longer volatile (DevvyDont's field type). |
| snd/cmn/sst | `SNDSTRMI_service` | 96.87% | equivalent | Same instructions apart from register choice: the frames left to submit and the 'more' flag are in s2/s1 where retail has s1/s2. Tried: declaration order, for/do loop forms, where the counter is decremented. |
| fe/festatemainmenu | `onWidgetEvent__16cFEStateMainMenuP8cUIThingUi` | 98.53% | equivalent | Same code. Only the second half of the popup vtable address load is scheduled two instructions later. Tried: the multi-mode member set in or after the constructor, setters, a constructor argument, a stack local, and store orders. 2026-12-11 (w2): the state stack fetched before the mCtrlBits store, an int bits local, an int or char cast on the shift, mMultiMode stored again after, the store through a cUIState*, setAllCtrlBits (all 98.53), an engine local for the constructor (95.91). No gain. The current build is 98.53%. 2026-12-12 (w2): the bits from mCurrentCtrl (98.25), masked `& 0xFF` or `1U <<` (98.53 each). |
| wscript/wscriptman | `__11cWScriptMan` | not kept | blocked | `cWScriptMan() { TheWScriptMan = this; World = cWorld::m_pTheWorld; MEM_fill(GlobalTables, 0, sizeof(GlobalTables)); init(); }` matches only when the default `tResourceID()` stores 0xFFFFFFFF (as the PSP build's does: MissionHeightInstId and each pool's InstIds[64] are set to -1) and cCollectPool gets `cCollectPool() { init(); }`. Giving tResourceID that constructor cost 14 other matching functions, so both were reverted. A fix needs the 14 users rewritten so they don't default-construct a tResourceID they then overwrite. |
| dirtysock/tags | `TagFieldSetString` | 96.1% | equivalent | Testing and copying `*src` directly (no `c` local) took it from 93.0%. Left: retail loads 0x25 into two registers (one for the '%' compare, one for the '%' store) where ours shares one, which shifts the constant registers by one. Tried: int, char and unsigned int `c` locals, an explicit unsigned range test, a c = *src copy inside the loop. 2026-12-12 (manager, 6 tries): a switch over '=', '"', ':', '%' after the range test, with continue (86.43%) or an escape flag (83.77%); `(char)0x25`, a separate end++, `'%' == *src` (96.14%); indexed end[0..2] stores (90.22%). 2026-12-12 (opus-hard-1): end[0..2] stores with one end += 3 (90.22%), the % store as 0x25 (no change). |
| fe/festatenetcreate | `onWidgetPair__17cFEStateLobbyMenuP7cUIPairUi` | 22.7% | equivalent | 2026-12-08: returns 0x101 on every path; for event 0 it walks the four channel pairs and on a match reads the list box's mNumEntries (0x318) without using it. Retail keeps that dead load and walks both arrays with pointers; ours drops the load. Tried: unused local, empty if on the count, break-then-return; 2026-12-10 (w2): `if (count) return 0x101;` before the return, `> 0`, `== 0` and an int local (all drop to 0% from the layout), a ternary, a switch on the count, a result variable (1.18%), a switch on the event (22.18%). No PSP copy. 2026-12-12 (w2): DevvyDont's //100% body gets retail's dead mNumEntries read with a volatile load plus FM_BARRIER (fakematch.h), which the port rules exclude. Not ported. |
| inline/setupman_269008 | `_$_16tSetupReadyEvent`, `_$_18tSetupUnreadyEvent` | partial | equivalent | 2026-12-11: written as the implicit destructors (no declaration in setupman.h; #pragma implementation in the unit). Same behaviour; | Retail just calls the out-of-line ~Event with the same arguments; our inline (or implicit) destructor expands ~Event (stores its vtable and deletes). Tried: explicit inline and implicit destructors. |
| fe/messagecenter | `initMessageCategories__Fv` | 98.68% | equivalent | Same stores and the same first-item loop. 2026-12-09: one `int n` reassigned before each run of equal counts (`n = 6; D[1].Count = n; ...`) gives retail's reload of v1 per run (95.5%), and `D[0].FirstItem = 0` just before the loop puts that store last (97.9%). What still differs is the store order inside the runs: ours puts each run's last store first. Tried for that: a block-scoped variable per run (72.2%), chained assignments (72.1%), an unsigned variable, reversed and rotated store orders (97.8-98.1%), and Count[0] = 0 moved to the end (93.2%). Before: literal constants all went into separate registers at the top (72.06%). 2026-12-12 (w2): 97.90 -> 98.68% with the stores in DevvyDont's order (each run's first entry last; the zero and one tails interleaved; FirstItem[0] among the ones), without its FM_OPAQUE padding. Left: retail issues [52]'s store after [46]'s (DevvyDont delays the ones with five FM_OPAQUE); ours right after the `n = 1`. Tried on top: `n = 1` before [41] (98.68), [52] written after [46] (97.84) or right after `n = 1` (97.84). |
| fe/messagecenter | `pickRandomMessage__FP16tMessageCategoryi` | 90.20% | equivalent | Same allocation, loop, calls and pick. Only the category pointer and the write pointer swap saved registers (retail s3 and s2, ours s2 and s3), which also moves when the write pointer is set up. Tried: `Count + FirstItem` for the bound (took it from 90.03%), the allocation before count, count before the store, continue-style tests, i declared outside the loop. |
| inline/ovstatehud_21CBA0 | `renderBigRadio__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefb` | 99.67% | equivalent | The big radio box (no DevvyDont body; the PSP draws it inside onRender2D). Same size, calls, constants, frame and slots. Left: two addiu in the loop setup are swapped (retail sets the widths array base before &mpGenTexElem[20]), plus the trailing alignment nop. Tried: the widths array declared before or after the vertex array (88%), a texture pointer loop (99.40%), the texture fetched after the x1 sum (99.59%), forms of the (1 - frame)^2 factor. Its second .lit4 float (14.00235653, 0x49DDE8) sits in the luno/lunovar lit4 split, so that split starts 4 bytes too early. 2026-12-12 (opus-hard-2, 8 tries): a `&mpGenTexElem[20]` pointer local declared before the vertex array, after it or before the corner (99.02-99.05%), pointer walks for widths and textures in both orders (98.92%), the width read into a local first (99.63%), `mpGenTexElem[i + 20]` (99.67%), widths assigned one by one (96.35%). |
| fe/ovstatehud | `onUpdate__13cOVStateHUD1P` | 98.23% | equivalent | The 1P HUD per-frame update (no DevvyDont body; written from retail with the PSP members). Same size, calls, constants and frame. Left: register allocation in the big radio box setup (retail keeps the 0.0 start value in fs0, then height in fs1 and width in fs2; we get width fs1, height fs0, lineHeight fs2), which shifts the scheduling of that block. Tried: width/height/lineHeight declared in each order, at function scope, a named 0.0 local, zero.x/y before or after them, the music system kept or re-fetched. The heat check is written `(unsigned)iHeatNum >= (unsigned)(mode - 1)` (iHeatNum is 2 there): retail compares against the register holding 2, which a literal 2 does not give (sltiu 3). 2026-12-12 (w2): with the operands that way round (or the stage in an unsigned local, or `!(iHeatNum < mode - 1)`) GCC no longer parks mode - 1 in heatScores' stack slot (98.01 -> 98.23); heatScores set in an else 96.73. |
| fe/ovstatehud | `onRender2D__13cOVStateHUD1P` | 84.17% | partial | First written 2026-12-10 (rough port, to refine): from the retail logic with the PSP build's onRender2D for structure and names (no DevvyDont body). Every retail call is in place in retail order (19568 bytes against 19712). Left: register allocation and stack slot order through the HUD-fx switch, the uber gauge and the event-state blocks, and retail shares one renderBar call between the PotentialPower and CurrentPower cases where ours has two. The place suffixes go through three externs (D_004A2280/88/90); retail may index a table at D_0046EB40. 2026-12-12 (w2, goto clean-up): the event icon's switch calls renderBitmap in each case instead of `goto noIcon` from the default (84.17; a hasIcon flag 83.45, an `< 4` range test first 83.67). |
| dirtysock/rpc-e | `RpcElapsed` | 97.24% | equivalent | Same instructions. Left: the discarded read-back of the count after the mfc0 goes to v1 in retail and v0 in ours. Found: the state pointer is volatile and the three snapshots are volatile locals. Tried: a bare read statement, assigning it to uNow or uTotal, a comma expression in the loop condition, a non-volatile or memory-clobbering mfc0, and swapping the compare operands. |
| snd/ps2/dtsencoder | `DTSENC_filterblock` | 98.07% | equivalent | Same tests, calls and arguments. The DMA flag, the line pointer, the width address and the 0x160 constant take the saved registers in a different order (retail leaves the flag in s8), and the DMA wait has one extra nop. Tried: the flag as one && expression (spills), if/else, a default of 0, nested ternaries, an inline for it (98.23%), four forms of the wait loop, an inline for the width switch (84%). |
| snd/mix/smixer | `MIX_create` | 98.77% | equivalent | Same calls, loops and stores. In the last loop retail keeps the pointer for the two bus stores as base + 0x1C*i (storing at 0x14C/0x14E); ours starts it at base + 0x14C. Tried: member stores (96.89%, merged with the bus pointer), an inline for them, byte and row casts, separate loop counters, both assignment forms of the buffer pairs. 2026-12-10 (agent-1): D_00515D24 set before the pool pointer and the allocated pairs as two statements (DevvyDont): 98.77%. |
| visualfx/boardsparkfx | `update__13cBoardSparkFX` | 99.63% | equivalent | Same flow, calls and size (2224 bytes). 2026-12-10, from the DevvyDont body: the board axes are `const t4Vector&` bound to getZAxis()/getXAxis() of a matrix reference taken once per axis (retail keeps their addresses in s3/s4), the zero colours are separate temporaries, the ground colour is scaled in place (`colour *= 2.0f`), the position is computed into the local then stored, the chunk test is one condition and the limit is a `chance < intensity ? chance : intensity` min. Remaining: the frame is 0x10 smaller (0x120 against 0x130), so the velocity temporaries sit one slot lower, and retail keeps the speed in fs2 and the intensity in fs1 (ours swaps them). Tried: velocity declared before base or as one expression (98.95%, 99.31%), a separate wood colour local, the intensity declared before the colour, the min as a bool argument (97.49%). 2026-12-12 (manager, 8 tries): retail's locals reach 0x70 where ours stop at 0x6F and use 0x14/0x18 instead. The position via a step local (98.81%), the member assigned first (99.61%), `+=` (98.88%), assigned after declaration (99.26%); `speed * 0.25f` grouped (95.13%), the velocity in one expression (99.31%), the random factor in a local (99.63%), a copy of the X axis (99.30%). |
| fe/festateoptions | `CheatToggle__FPCc` | 99.94% | equivalent | Two saved registers swapped in the first bolt-on loop: retail keeps the profile counter in s7 and the constant 1 in s6, ours the reverse. Everything else is identical. Tried a switch, `||` chains, declaration orders and scopes of the loop counters and locals, and other loop forms. 2026-12-10 (agent-1): DevvyDont's form (one `||` chain on the type, then the ancestor test with the global passed in) 95.95%, 95.96% with a type local. 2026-12-11 (w2): profile declared before the loop (99.94), a signed char kind local (99.94), unsigned profile (99.85), counting the bolts down (99.73), profile <= 2 (99.94), a block-scope parent (99.94), a switch (99.09). No gain. |
| scripter/scriptobjrider | `OnStartObjectUse__15cScriptObjRideri` | 99.37% | equivalent | Same size and instructions; two saved registers swapped (retail keeps mBaseTransform's address in s4 and the local matrix's in s3 and reads every product through s3, ours puts mBaseTransform in s8 and reads the local matrix by sp offsets). Tried the local matrix declared early, late or built with setIdentity, mBaseTransform through a reference, and setOffset against translate (translate matches). 2026-12-10 (agent-1): a `t4Matrix*` base pointer (DevvyDont), the local assigned Identity after default construction, and a reference or pointer to a named local matrix: all 99.37%. DevvyDont multiplies the local with a 3-operand product (`*mat = *mat * rot`) and the base in place; our one inline rotate serves both. |
| scripter/scriptobjcam | `CalculateBaseTransform__16cScriptObjCameraP19cScriptEntityCamera` | 99.30% | equivalent | Same calls and order; 16 bytes shorter. The same saved-register problem as cScriptObjRider::OnStartObjectUse: retail keeps mBaseTransform's address in s6 and the entity in s7 (ours swaps them), reads the local matrix's translate through its address register (ours uses sp offsets) and copies the base pointer into s0 for the rotations. Tried: entity loaded before or after the reset, GetPlayer(), the local matrix through a reference (94.65%), the three anchored cases in one templated inline helper (99.14%). |
| scripter/scriptobjrider | `OnStartObjectUse__15cScriptObjRideri` | 99.37% | equivalent | Same size and instructions; two saved registers swapped (retail keeps mBaseTransform's address in s4 and the local matrix's in s3 and reads every product through s3, ours puts mBaseTransform in s8 and reads the local matrix by sp offsets). Tried the local matrix declared early, late or built with setIdentity, mBaseTransform through a reference, and setOffset against translate (translate matches). 2026-12-10 (agent-1): a `t4Matrix*` base pointer (DevvyDont), the local assigned Identity after default construction, and a reference or pointer to a named local matrix: all 99.37%. DevvyDont multiplies the local with a 3-operand product (`*mat = *mat * rot`) and the base in place; our one inline rotate serves both. 2026-12-12 (DevvyDont's //100% form): the local matrix set with setIdentity() instead of a copy of t4Matrix::Identity, before and after the offset vector: no change. |
| scripter/scriptobjcam | `CalculateBaseTransform__16cScriptObjCameraP19cScriptEntityCamera` | 99.30% | equivalent | Same calls and order; 16 bytes shorter. The same saved-register problem as cScriptObjRider::OnStartObjectUse: retail keeps mBaseTransform's address in s6 and the entity in s7 (ours swaps them), reads the local matrix's translate through its address register (ours uses sp offsets) and copies the base pointer into s0 for the rotations. Tried: entity loaded before or after the reset, GetPlayer(), the local matrix through a reference (94.65%), the three anchored cases in one templated inline helper (99.14%). 2026-12-12: same s6/s7 swap as cScriptObjRider::OnStartObjectUse (&mBaseTransform vs the entity); identity set by setIdentity() instead of a copy made no change there. Not ported further (8 KB). |
| fe/ovstateeventresults | `onGainTransition__24cOVState_FINAL_STANDINGSb` | 99.29% | equivalent | Same size; one spot differs. Retail sets up the "%d" format (the shared .sdata D_004A2138) before the score buffer address for the points sprintf; ours does it the other way round and keeps the uiFinalScores base in a1, not a2. Tried the points as an unsigned or int local, inline, and through a char pointer. The points, winner and option texts share one union buffer, which makes the stack frame match. |
| fe/ovstateeventresults | `onGainTransition__24cOVState_FINAL_STANDINGSb` | 99.29% | equivalent | Same size; one spot differs. Retail sets up the "%d" format (the shared .sdata D_004A2138) before the score buffer address for the points sprintf; ours does it the other way round and keeps the uiFinalScores base in a1, not a2. Tried the points as an unsigned or int local, inline, and through a char pointer. The points, winner and option texts share one union buffer, which makes the stack frame match. 2026-12-12 (w2): it measures 98.89% on today's main (this row said 99.29%); the same spot, the points sprintf's format/buffer order. Tried: the shared .sdata "%d" through `extern char D_004A2138[]` as ovstatehud does (98.89, no change); DevvyDont's body has the same time local and order as ours. |
| object/meshanimnode | `cMeshAnimNode::cMeshAnimNode(int, tInstanceRecord*, tMakeMeshAnimData*, const tCollideInfo*, cInstanceNode*)` | 66.79% | partial | Same logic; the retail code is 0x628 bytes against 0x4E0 here. Retail has two inlined copies of the matrix product (one per branch of the parent test: a parent mesh, or the root matrix) with the 0x40-byte pose copies between them, the scale constant is read through gp (-0x2A8C), and the stack frame is 0x30 bytes larger. Tried: row scaling through floats and through a scale vector. Also: Same logic. 2026-12-09, from the PSP copy: the local mesh matrices are built as in cInstanceNode::makeAnimMats (walking the hierarchy with a mesh pointer, `animscalemult(local[parent], ...)` or `animscalemult(*rootMat, ...)` in an if/else, which gives retail's two inlined products), the spin rate as `deg2rad(data->AngVel)`, the root ID test as `!= tResourceID::Invalid()` (retail's nor/beqz), and the flag masks unsigned (`~2U`, `~0x60U`). 66.79% -> 97.84%. Left: ours uses s8 and a frame 0x10 larger (retail keeps the matrix table pointer and the root matrix in s1/s2 and reuses s1). Tried: the pose stores with Qrot first (no change), the scale vector built from member stores or before the mesh pointer (97.1-97.8%), direct indexing instead of the mesh pointer (94.4%), `(int)m_ID != -1` (95.4%). Before: row scaling through floats and through a scale vector. |
| camera/camera | `avoidGround__7cCamera` | 95.58% | equivalent | Same logic, same size (1896 bytes) and frame. Three logic bugs fixed in the 2026-12-10 rework, all in the DevvyDont body too: the slope ratio divides by the sqrt of the summed squares (retail sqrt.s at 0x144), the side offset flips to -1 when the normal faces the side vector (it was inverted), and the 0.5 split and depth use the terrainIntersect hit fraction, not LastGroundMove. Remaining differences are register allocation in the setup block: retail keeps 1.0 in fs3 and 0.5 in fs4 (ours swaps them), loads LastGroundMove after the ratio division, and adds the raised position before the max.s/div.s. Tried: every order of the distance, ratio, raised-position and scalar statements, literal 0.0f/1.0f in place of the lowest/one locals, a normZ local, += for the move, and both orders of the sum of squares. 2026-12-12 (opus-hard-1): a half = 0.5f local for the line fraction and the overlap test, declared after or before one, or with 1.0f as a literal (all 93.67%). |
| intersect/worldinttypes | `IsPatchInt__19cWorldIntersectTypePC12tPatchRecordP10tAIFwdDiffR8t4VectorT3RfR8t2VectorP8tIntHint` | 97.51% | equivalent | Same logic; 2580 bytes against 2584. 2026-12-10, from the DevvyDont body: one `cell` local set per precision (no separate base pointer), the hinted cell taken from the mLowInfo/mInfo 2D arrays with its own row step, the four corner pointers set once per row and stepped together with the cell, the overlap test as an if around the triangles, the hint stored mPatch first, and each triangle normal through CellTriNormal (built on first use, returned by reference). Remaining: register naming (retail keeps this in s3, diff in s1, the cell in s0 and hint in s6; ours uses s0, s2, s1, s4), and for the second triangle retail forms &mNorm1 after the not-built test where ours forms it before (bc1fl/bc1tl swap). Tried: the normal reference declared after an inline build (95.67%), a member-pointer helper (95.67%), a reference without the helper (96.80%). The u/v constants are as before; the reject threshold 0.8 is confirmed. 2026-12-12 (w7): declaration order doesn't move the registers: cell first, i/j or v00 at function scope, uvScale/uvOffset first, a hint copy (all 97.51%). |
| render/ps2graphicsman | `cPS2GraphicsMan::RenderSplineFast` | 98.19% | equivalent | Same instruction count; the packet, the colour pack, the matrix copy, the MSCAL and the AddDMAToWorld inline are all as in retail. Only register numbers differ inside the inline (retail keeps the packet base in a different temp) and the %lo() symbol operands print as plain offsets. Tried one form; the inline is shared with matching callers so I left it. |
| render/ps2graphicsman | `cPS2GraphicsMan::UploadImageRows` | 84.66% | equivalent | Same size (520 bytes) and the same packet: the pixel size switch, the busy wait on D2_CHCR, the 0x90-byte chunk packets, the chunk size from 0x7FFF0 / row bytes, the final sendGifChain call. Differences: retail loads the stack argument after the switch and keeps lui 0x7000 in t5 from the start, and holds the constants in a different saved-register order. Tried: locals for the arguments, and the arguments modified in place (worse, 83.42%). |
| ai/player | `_$_7cPlayer` | 98.95% | partial | cPlayer::~cPlayer: removeCache, then the g++ destruction of the cRiderHandler bases (inlined through `~cRiderHandler() {}` in riderhandler.h, as retail does; it keeps an out-of-line copy in inline/riderhandler_142A50) and the cRider virtual base. Every call, store and vtable fixup matches; 6216 vs 6200 bytes. The only difference: the assembler adds four short-loop nops to one of the stack vtable copy loops (the cAirMotion 160-byte copy before cGroundMotion) that retail does not have. It has the same registers and length as the unpadded loops next to it. Same issue as `__13cRiderHandleri`. |
| decoder/ps2/rcmp_ps2_sony_codec | `CreateFrame__23PS2_SONY_CODEC_INTERNALUiUi` | 93.75% | equivalent | Same allocation, constructor call and head insert into the free list. Finding: retail's caller passes only width and height to `__Q24RCMP12Ps2SonyFrameUiUiPQ24RCMP12PspSonyCodec` (the codec argument is never set; a3 is whatever the allocation call left), which an `__asm__` label on a two-parameter declaration reproduced exactly (MATCH, reverted: no asm labels in game source). Honest three-argument form costs one extra move (a3 = this), 148 vs 144 bytes. Tried: this, 0, an uninitialised local (worse, 68.75%) as the codec argument. |
| fe/ovstatehud | `Render__16cBXLoadIndicator` | 83.97% | partial | Same flow (viewport, view and draw state pushed; default draw state with depth test 2, alpha test 0, ref 0x14, blend 5; identity view; window and 640x480 orthographic; font colour 1,1,1,0, scale 0.7, shadow colour and the (3,3)/(2,2) shadow offsets; text right-aligned at x=620-width, y=445-charHeight*0.35; spinner sprite sized by the pulse |anim-1|*18 with effect texture 70; pops). 1240 bytes against 1248. Remaining: retail keeps 1.0, 0 and 445 in saved float registers (fs0-fs3, mine allocates fs0-fs4 and loads 445 late) with a 0xB0 frame (mine 0xC0), and reads mpFont/this one register earlier. The shadow offset statics are a plain float pair (a class with a constructor adds a guard). The EffectTexMap index (70, from gfx+0x1068) and the pulse-size constants 18 and 17 are from the asm. Tried: cached gfx/font pointers, x/y statement order, the viewport window call as one expression (best).
| snd/mix/smixlowp | `MIX_setlowpass` | 90.41% | equivalent | Same logic (create/free the 0x28-byte filter on a voice, cutoff times the output rate rounded half away from zero, shifted by 7, with the 0x100 and rate<<8 values). Retail loads 0.5f once before the sign test and replaces it with -0.5f on the negative path; ours loads the constant on both paths and branches around the second (288 vs 296 bytes). Tried: if/else rounding, a ternary, a round variable declared early or late, ternary on the sum, statement orders (12 forms). 2026-12-11 (h2): `half = 0.5f` set before the rate is read, then `if (scaled < 0) half = -0.5f; half += scaled;` gives retail's branch (0.5 loaded early, bc1f over the -0.5) but scores 90.32%: the conversion lands in fv0 (retail ft2) and the values[2] store is scheduled before it. Also tried: an inline SNDI_ftoiround (89.99-90.32%), an int rounded local, values[2] set first (86.20%). 2026-12-12 (opus-hard-1): half = 0.5f, -0.5f when negative, then (int)(half + scaled) loads 0.5f where retail does (89.99%, values[2] first too); ratio *= rate with half += ratio gets the product into the parameter register and the sum into half (90.12%), the conversion through an inline (90.12%). Left: retail converts into ft2 (as iSNDcalcvol) and stores the 0x100 after the conversion. |
| render/graphicsman | `GetTextureID__12cGraphicsManPc` | 90.84% | equivalent | Same work (copy at most 4 characters of the name, find it in the 0xC byte texture refs, else add a ref and load its texture from the first texture file with a shape of that name, -1 if none). Retail's frame is 0x80 with six saved registers (s0-s5): it keeps the refs base twice (s4 and a copy in s2 for the id writes), 0xC in a register for the mults, and the "charshp" string address in s5; ours uses five and a 0x70 frame. Tried: refs declared before/after the name copy, names through mTexRefs offsets vs the refs pointer, name copy as a do-while vs for. |
| render/ps2graphicsman | `TakeScreenGrab__15cPS2GraphicsManRC17tScreenGrabHandle` | 83.59% | equivalent | Same reads, packet words and calls (push draw state, clear its texture/context bits, a 19-quadword DMA/GIF packet: FRAME_1 at the grab texture, masked ZBUF, 256x256 scissor, TEX0 at the display buffer, a UV sprite, TEXFLUSH, scissor back; AddDMAToWorld, SkipNextPageFlip, PopDrawState). Only scheduling and registers differ: retail keeps the second SCISSOR_1 register number (0x40) and the XYZ2 corner (0xFFFF00000000) apart from the first uses (ours CSEs them into one register), stores the GIF tag after FRAME_1, and swaps two registers in the AddDMAToWorld tail. Tried: header stores in the order retail writes them (no change), the four GS member reads as locals before the ring call (from 25.88%), the display base as int (the TEX0 word is not zero-extended in retail). |
| render/ps2graphicsman | `ApplyDisplayMode__15cPS2GraphicsManUiUiUiUiUiUiUisssb` | 99.45% | equivalent | Ported from DevvyDont applyDisplayMode (the display mode set-up). Same code; only v0/v1 are swapped in `TIMER_setvideomode(dtv ? 3 : 1)` (retail loads dtv into v1 and 1 into v0). Tried: `!dtv ? 1 : 3`, `dtv == false`, `dtv != 0`, an int cast, a rate local set by if (either default), the rate hoisted above sceGsResetGraph, and the output mode as an if/else local or a negated test. Also: Ported from DevvyDont applyDisplayMode (the display mode set-up). Same code; only v0/v1 are swapped in `func_003E6690(dtv ? 3 : 1)` (retail loads dtv into v1 and 1 into v0). Tried: `!dtv ? 1 : 3`, `dtv == false`, `dtv != 0`, an int cast, a rate local set by if (either default), the rate hoisted above sceGsResetGraph, and the output mode as an if/else local or a negated test. 2026-12-12 (manager): `1 + 0 * dtv`, a mode set to 3 then 1 if !dtv, `dtv == 0 ? 1 : 3`, a `one` local, a bool copy, a videoMode local at the top (initialised there 87.57, assigned later 99.45), an `ntsc` local, the reset as an if/else (96.52), `dtv & 1` (97.03). No gain. 2026-12-12 (w2, user's idea): an int last parameter (renamed ...sssi in the source, symbol_addrs, INCLUDE_ASM and here) does not match. Plain int: 95.52 (mDTV = dtv gains an sltu, since mDTV is a bool). With mDTV made an int too (retail stores it with sw, so the field is a word): 99.45, the same v0/v1 swap; on top, `dtv == 0 ? 1 : 3` 99.25, `mDTV ? 3 : 1` 99.51, a rate local 99.45, `dtv != 0` in both selects 99.45. SetDisplayMode kept its match each time. All reverted: bool, ...sssb and the bool mDTV stay. |
| render/ps2graphicsman | `Init__15cPS2GraphicsMan` | 98.84% | scheduling | Fresh decomp (no DevvyDont body). Everything matches except: the stores of the aligned packet buffer to VifPtr/Unknown5A0C/VifBuff come out in another order (all six source orders and chained forms give the same code), and the low half of the scratchpad clear goes through a register in retail. Tried: u_long128, two unsigned long stores, a pointer local and volatile for the clear. 2026-12-12 (w2): the aligned address as an unsigned int or an unsigned long* local, VifBuff copied from VifPtr, the clear through a scratch pointer local or as two absolute addresses: all 98.84. |
| render/ps2graphicsman | `BuildPacket__12cPS2GridMeshiiP10tGridStripPc` | 85.38% | constant folding, regalloc | Fresh decomp (no DevvyDont body). Retail builds the GIF tag as (NumVertices | 0x8000) | (0xB900 << 38) | (3 << 60) with the two 64-bit constants materialised separately; every source form tried (one literal, SDK-style shifted fields, a 0 FLG field, a tag local, a variable NREG) folds them into one. The chunk index and the header base (0x1B / 0) swap registers, and the unpack addresses are added in another order. |
| render/ps2graphicsman | `DrawCharModel__15cPS2GraphicsManPC15tMdfModelHeaderPCcfbi` | 99.89% | stack | Ported from DevvyDont DrawCharModel (3896 bytes). From the first material on it matches apart from a few register swaps. The set-up differs: retail loads the specular toggle after the blend store, and keeps the alpha-sort mask 0x1FFFFC00 spilled to the stack across the material loop. Tried: the specular test on the state or on the manager, SetTexture and GetCharSpecID for the texture ids (they fixed the word loads), and the alpha as a byte. 2026-12-12 (w2): 95.56 -> 99.89% with every draw-state field write through one width/shift field inline (DevvyDont's SetField form) instead of the cDrawState setters. Left: two spill slots swapped (retail: the morph loop's track iterator at sp+0x78, the material counter at sp+0x7C; ours the other way round) and the alignment nop. Tried on top: the clamp write through the inline too (99.89), the counter declared at the top (99.88), the track iterator declared before the loop (98.22). 2026-12-12 (w2, opus-hard-2's member-local lead): Unknown13E8 used directly instead of the matrices local (94.03), mpDeferMan directly instead of the deferMan local (95.15), m_pCurrentDrawState directly instead of drawState (97.41), the first two together (90.95). |
| render/ps2graphicsman | `RenderIndexedTriList__15cPS2GraphicsManiiPCUcPC8t3VectorPC8t2VectorPC5tARGBRC8t3Vector` | 94.65% | regalloc | Fresh decomp (no DevvyDont body) using the vector.h VU0 inlines (setIdentity, translate, matrix product, m * v, /=). The loops match. The two packet headers (DMA cnt, DIRECT, A+D PRIM, the list GIF tag) differ in register choice and in when the 0x10000000_00000001 A+D tag constant is built. Tried: header statement orders, a tag variable, the 1.0f as a literal, a float local or a union, and the odd count as a local. |
| render/ps2graphicsman | `GetTexel__15cPS2GraphicsManUiff13eGMFilterMode` | 94.04% | equivalent | Same instructions and control flow (texel clamp, the 32-bit / 8-bit / 4-bit swizzled reads, the VU0 bilinear blend, the 1/255 scale). Retail runs out of temporaries and keeps the return-slot pointer in s0 (a 0xE0 frame that saves s0); the C++ fits it in t9 (0xD0), so the loop registers are named differently. Computing the y bits before overwriting x/y in place got it from 87% to 94%. |
| render/ps2glow | `BuildDepthFogTable__15cPS2GraphicsManPci` | 97.23% | regalloc | Fresh decomp (no DevvyDont body): view index's 256-entry depth fog CLUT. Same instructions and order; what differs is register allocation. The exp-series helper's Horner adds go to the other FP temp, and in the loops the CLUT slot and the clamped ramp swap registers. Tried: the series as one expression, one statement per step, a nested sum, and all 64 statement splits (best 97.23%); the slot as a local, inline or a helper, with 6 spellings of the swizzle; the alpha clamp as bracket, an if and two conditional forms. |
| bx/blockman | `free__9cBlockManPv` | 98.27% | equivalent | Same logic (find the pool block whose range holds the item, push the item on that block free list). Only register allocation differs: retail holds the block pointer in a2 and the offset in v1, ours the reverse, and it adds the shifted index to the table base (addu a2, a4, v1) where ours adds base then index. Index form variants (i[blocks], int arithmetic) moved it between 98.27 and 98.65 only. |

## `fe/hudradar` — `resetRadarRiders__Fv`

- Best 82.72% (index loop `for (i = 0; i < 6; i++) D_004C8BC8[i]...`); the source keeps the readable pointer loop
  (74%). Retail has no entry test (a do-while shape), copies the base into v1, and stores the final 0 into
  `D_004A2760` from `v0` (the loop's exit test, known 0). Same behaviour.
- Tried: pointer loop with an end local (74%), index loop (82.72%), do-while storing the exit test (76.61%).
| fe/hudradar | `renderProgress__13cHUDRiderPartP6cRider` | 97.06% | equivalent | cHUDRadar::renderTracker (DevvyDont). Same reads, vertices, calls and stores. Only the loop optimizer differs in the two marker loops: retail keeps the layer mask (-0x3E1) in a saved register and rebuilds the rider-table address each pass; ours hoists the table address instead. 2026-12-12 (manager, 13 tries): retail rebuilds `&gRadarRiderInfo[0].RelLateral` (lui/addiu of gRadarRiderInfo+0x10) inside the arrow loop and keeps the draw-state mask -0x3e1 in s8; ours hoists that address into s8. `corner` declared in the loop, the lateral read first, a `rel` local, `>=` test (97.04%); a `tRadarRiderInfo*` local, the `!(d < start \|\| d > end)` test, either with a `rel` local (97.30%, but 3476 bytes against 3488); pointer only for Distance (97.02%); pointer plus the || test (97.10%). 2026-12-12 (w2, DevvyDont //100% body, its cHUDRadar_renderTracker): retail hoists the draw-layer mask (-0x3E1) into a saved register before the rider and marker loops; ours rebuilds it per use and schedules the icon quads differently. Tried: the layer through DevvyDont's SetBits form (no value mask, with or without a word temporary), an otherRider local, the brace-less range tests (97.04 each). |
| inline/ovstatehud_21CBA0 | `renderMissionIndicator__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDef` | 98.38% | equivalent | PSP name (inlined there). Same calls, frame, slots, constants and statics (one, border and iconSize, each with its guard). Left: at the end, retail reloads cGraphicsMan::TheGraphicsMan after the font scale stores (ours loads it before them), and the text x loads at.x and centre.x into the opposite registers. Tried: the layer bump before the scale, in the call or as layer + 2 (95.95%), the scale before the colour (87.51%), x/y locals, a font local (95.63%), the text height after getMissionIdx (86.85%), at + centre as a vector (95.90%), the operands swapped. |

## `ai/motion/railslidemotion` — `cRailslideMotion::step` (99.65%)

- Ported from DevvyDont. The only difference is scheduling around `SurfacePos = info.Ipos; GroundVelocity = info.Ivel;`.
  Retail loads the `lq` of Ipos before it reloads the rider pointer and stores via `a0`, then `v1`. Ours reloads
  the rider first. The code does the same thing.
- Tried: a plain assignment (99.39%); a scoped `t4Vector contact` copy (99.65%, but it spills to the stack);
  `t4Vector(info.Ipos)` (99.65%, kept); moving the 0.5 / speed locals before or after (99.39%, 97.43%); a const ref;
  a `cRiderState*` local; `t4Vector(info.Ivel)`; `+ t4Vector::Zero` (all worse).
- `tSplineRecord::m_RID` (PSP name) is now declared at 0x00 for `SplineID`.
| sound/soundsys | `resetPathPlayer__FP11tPathPlayer` | 85.00% | equivalent | Same stores (memset 0x70, then +0x65 = 1, +0x8, +0x0, +0x4, +0x66 and +0x5C = -1). Retail stores +0x5C last, ours schedules it right after the +0x65 store (the statement order only moves the others). Tried: every statement order tried (11 orders), the +0x5C member as unsigned, a pointer, long and float. |
| lib/path/pathserv | `PATH_numtracks` | 95.74% | equivalent | Counts the non-zero entries of the 24-entry table of each in-use slot of D_00517644[4] selected by a mask bit. Identical instruction sequence; only the registers of the four hoisted loop constants differ (retail: base+0x24 in t1, 0x1000000 in t4, 0x928 in t3 and t2; ours allocates them one register lower in a different order). Tried: slot pointer local, entry pointer local, (1 << (i + 24)), count += 1, declaration order, merged condition. |
| realcore/std/cmn/locale | `LOCALE_getstr` | 90.71% | equivalent | The string for a string table id (devvy LOCALE_getstr): index lookup through func_003DBAE8 when the flags bit 0 is set, then the language chunk and its string offset. Same loads and branches; the little-endian word reads differ in scheduling only: retail computes the field address once (addiu v1,s0,4), reads byte 0 straight off s0 and bytes 3..1 through v1, ours keeps all four through s0. Tried: int and unsigned return types, byte 0 read first into a local, high byte into a local, fields as byte arrays or typed words passed by address, with or without parentheses. The key goes to func_003DBAE8 as an int (the caller zero-extends 16 bits, no sll/sra), so include/localelib.h declares int where the C definition takes a short. |
| animation/animmodel | `cAnimModel::compile(bool)` | 99.60% | partial | Ported from the PSP compile(bool) (no DevvyDont body): trims and qsorts ModelRefs, lays out bone/morph offsets and part masks, allocates the skeleton arrays (tag strings from the asm; PartBoneOffset is the only one with flags 0x100), resolves each level of detail's blended matrices per variant or per LOD, builds InvDefaultMatrices from each bone's rest tPose (local * parent, then transposeInverse) and copies the texture refs. Same instructions and size (3600 bytes); what is left is the stack-slot order of six spilled values (&BoneOffset, &BoneQuaternion, numBones-1, lod+1, &InvDefaultMatrices, numBones*64): retail spills them in that order, mine puts numBones-1 and numBones*64 first. The PSP-only setAxisAngle/rotate block has no PS2 code. Needed: the morph weights as a ?: expression (an if gave 96.6%), header/data locals before the variant address, the mask as 64 - count - numBones, the pose built with the PSP tPose(as4Vector, asQuaternion) constructor (added to vector.h). Tried for the slots: graphics declared first, the mask through a part pointer, a reference variant. |
| be/all_in_one_be | `func_0015B028` | 76.40% | equivalent | The back end's static initialiser/destroyer. Same objects, calls and order; only the destruction of cBELibrary::profileLib differs: retail destroys it as 3 rows of 10 (nested loops with null checks, the shape of an array of a class holding cBEProfileLib[10]), ours as one flat loop of 30 elements. The rest of the difference is register allocation following from that. |
| realcore/file/ps2/cdvd | `CDVD_findfile` | 99.62% | equivalent | Looks a path up in the CD file table (devvy CDVD_findFileNumber): normalises the path into a 256-byte buffer, hashes it, bsearches the table. Byte-identical except that retail keeps the `/` constant for buffer[0] in v0 and the first path character in v1; ours has them swapped (5 instructions: the addiu of 0x2f, lb, sb, xori, movn). DevvyDont gets it with a register pin (`register int slash FM_REG("$2") = 0x2f`, fakematch.h), which is not used here. Tried: buffer[0] before or after the first-character read, `if (*path == 0x2f) pathCursor++`, ternary-free pointer forms, a `slash` int local, first character in a local. Also: Looks a path up in the CD file table (devvy CDVD_findFileNumber): normalises the path into a 256-byte buffer, hashes it, bsearches the table. Byte-identical except that retail keeps the `/` constant for buffer[0] in v0 and the first path character in v1; ours has them swapped (5 instructions: the addiu of 0x2f, lb, sb, xori, movn). DevvyDont gets it with a register pin (`register int slash FM_REG("$2") = 0x2f`, fakematch.h), which is not used here. Tried: buffer[0] before or after the first-character read, `if (*path == 0x2f) pathCursor++`, ternary-free pointer forms, a `slash` int local, first character in a local. |

## `be/all_in_one_be` — `func_0015B028`

- The back end's statics in retail order: cfm_sav.h, kAnimIDInvalid, cBENewRaceInterface::commandLineTrack(""),
  gBoltDB, cBELibrary::profileLib, rewardDB, userAwards, gBERules (PSP name; cBERules() calls reset()),
  worldpainterquery.h, cBEProfileLib::BackupCharProfile (now a cBEProfileLib, not char[]).
- Constructors this needed: tBEProfileSlot() (-1, 0), cBEProfileLib() (Unknown288 = 0), cBERules() { reset(); },
  tAnimID(int, int) (the same hunk as func_00283E60). The be units that use them are unchanged.
- Left: the profileLib destroy loop. Declaring profileLib as `tBEProfileRow profileLib[3]` (a struct holding
  cBEProfileLib[10]) makes this function MATCH, but every user then compiles differently (with `operator[]` or with
  a conversion to cBEProfileLib*: beintreward, beintstat, beintscore, beintplayer, beintsavefile and belibrary drop),
  and the users index it as a plain [3][10] array in retail. How retail gets both isn't known.
- 2026-12-12 (opus-hard-2): a `typedef cBEProfileLib tBEProfileRow[10]; tBEProfileRow cBELibrary::profileLib[3];`
  definition is still a [3][10] array to GCC: no change (50.02% in be/all_in_one_be).
## `fe/hudradar` — `renderProgress__13cHUDRiderPartP6cRider`

- DevvyDont's cHUDRadar::renderTracker (src/fe/ovstatetrophy.cpp), ported into tUnknownHUDRiderPart. The PSP build has
  no radar code to compare.
- Left: in the rider-arrow loop and the marker loop, retail hoists `-0x3E1` (the draw-layer mask) into s8/s4 and forms
  `D_004C8BC8 + 0x10` (or `D_004C8C58 + 0x50`) inside the loop; ours hoists the address and loads the mask per pass.
  A few registers in between are renamed as a result.
- Fixed on the way: the corner `t4Vector` declared after the text buffer (stack slot 0xD0), copy-initialised
  function statics (the shadow colour's zero stores), and the 0.6667 scale written through `float&` locals so the
  font pointer is reloaded as in retail (the PSP setScale goes through t2vect::x()/y()).
- Tried: a `tUnknownRadarRider&` slot local (97.01%, shorter), reordering the arrow's x/uv reads, reversed compare,
  corner declared per scope, SetTexture as direct texid stores, a reference-returning setScale in font.h (worse
  here and in cBXLoadIndicator), all no better.
## `snd/mix/sfxrevc` — `SNDMIXI_restorefx2__Fv` (95.38%)
- 2026-12-12 (opus-hard-1): the memset moved first (91.98%), after the bufa store (93.35%), after three of the four stores (93.87%): the stores retail leaves before the memset call are the unhoisted ones, but no placement gives its split.

- Sound effects shutdown (FIFA 2005 sfxrevc.o SNDMIXI_restorefx2(void)). Code, sizes and every instruction match; only the `lui` registers differ:
  retail hoists `%hi` of D_00515D44, D_00515D48, D_005175FC, D_00515D50, D_00515D4C and D_00515D80 into s3, s4, fp,
  s7, s6, s5 before the first call but loads `%hi(D_005175F8)` late into v0; ours hoists D_005175F8 too.
- Tried: all 24 orders of the four clearing stores (best 95.38%, kept), array vs scalar declarations of
  D_005175F8/D_005175FC, `count != 0 && count > 0` (worse: the loop guard folds into blez).

## `snd/ps2/snddrv` `SNDPLATFORM_memalloc` (93.88%)

- Sound memory allocator (devvy SNDPLATFORM_memalloc). Plain form; the only differing instruction is the copy of the
  hoisted `%hi(D_0050AD00)` into the loop's register (retail `daddu s5, v0, zero` and s6 in the loop, ours s6 and s5).
  The devvy body reaches 100% only with fakematch pins (an empty `do {} while (0)` barrier, a `do {...} while (0)` around
  the insert block and two register pins); not used here.
- Tried: `Count = Count + 1`, direct `Segments[i].Start` stores, a driver pointer local in the insert block.
## visualfx/lensfx: `cLensFxMan::DrawLens`, `ProcessLens`, `SampleLens` (MATCH)

All three match. They index the one-entry halo arrays through a local `int buffer = 0;`, a double-buffer index
(SampleLens reads `[!buffer]`, past the one declared entry: an out-of-range read in the original). Probably how it was
written (user-reviewed 2026-12-10); the real current-buffer variable is unconfirmed.
| intersect/riderspheretree | `sphTreeRLE__FPUcT0ii` | 97.65% | equivalent | Run-length encoder (DevvyDont: sphTreeRLE). Registers only: retail keeps the run length in s0 and the output pointer in s1, and the run byte in a0 with the cursor in a1; ours swaps both pairs. DevvyDont matches only with a FAKEMATCH `do { ... } while (0)` around the inner run loop. Tried: the four declaration orders of cursor/run/lit/runEnd (97.51-97.65%), the output pointer declared after end, the run byte declared outside the loop, the inner loop as while(1) with a break. `int one = 1` for the minRun test (li + slt) is kept. 2026-12-12 (w7): run/lit at function scope, out declared after min, the run byte read after run = 1, MEM_fill then out++ (97.65%); runEnd before run (97.55%); walking start with a begin copy (93.91%). 2026-12-12 (w7), no gain: DevvyDont's 100% needs a FAKEMATCH (a do{}while(0) wrapper on the run loop); its plain form is ours. The out/run s0/s1 swap stayed through run declared at the top, out declared after min, lit before run, cursor last, the run loop as for(;;) with a break, and the run/runEnd increments swapped (97.51-97.65%). Moving the out++ out of the final MEM_fill: 93.96%. |

## `main/crowdman2d` — `renderFlashes__11cCrowdMan2d` (73.13%)

- Draws each live flash (Life > 0, of mFlashes[40]) with D_004A5B80->DrawSprite at its Position, size 100 x 100,
  uv (0,0)-(1,1), white. Before the first one: PushDrawState, the default draw state, effect texture 65,
  SetTextureClamp(3), SetDepthMask(1), SetPixelTest(0, 0, 0x14), SetAlphaSort(1, 0), SetDrawLayer(4),
  SetBlendMode(7); PopDrawState after the loop if anything was drawn. The four sprite arguments are locals built
  before the loop, which gives retail's stack layout (uv0 at sp, uv1 0x10, colour 0x20, size 0x30).
- Left: loop invariant motion. Retail hoists the five two-instruction AND masks (0xE00003FF, 0xFFF00FFF,
  0xFFCFFFFF, 0xFE7FFFFF, 0xFFBFFFFF) into s3-s7, keeps the counter in fp and the started flag in t2 (saved with
  sq around the DrawSprite call). Ours hoists only %hi(s_defaultDrawState) and keeps the flag in s3.
- Tried (all 73.13%): bool flag, flag declared after the locals, SetDefaultDrawState, a const graphics pointer, a
  flash pointer walk, a count-down loop. Earlier attempt (2026-12-04, 69.5-71.8%): reference/index/pointer loops,
  continue form, the setup as an inline helper.
| fe/all_in_one_fe2 | `func_002127E8__Fii` (static initialiser) | 91.33% | equivalent | The front end/HUD unit's static initialiser, 40536 bytes, generated from retail data by ~/worker-tools/static_init_gen. Same objects, values, calls and stack frame (0x310); all 256 gCareerMessageRecords match exactly. What differs is instruction scheduling and register allocation: about 50 rows in the first cfm_sav colour block, and from the end of the records on (the kAnimIDInvalid/worldpainterquery bitfield stores interleaved with the 77 colours, then the D_004C88D8/D_004C8940 hash tables, gTextPictDB, the text and map colours and the radar tables). Changing the definition order moves it by ±0.1% at most. |
| render/ps2screentint | `DrawScreenTintPass__15cPS2GraphicsManiPPc` | 74.68% | equivalent | The screen tint pass packet (FRAME/ZBUF/TEST/XYOFFSET/SCISSOR/CLAMP/TEX1/TEX0, the 0x116 multiply strips, the optional 0x46 fill strips, then the FRAME/XYOFFSET/scissor restore), with the same values and stores as WriteFogBlend. Retail spills more (a 0x110 frame: x twice, y, both buffer pages), so its saved registers and spill slots are assigned differently; keeping H and the bottom edge in one variable got it from 52% to 75%. |
| bx/dynamicmem_tail | `func_00320550__Fii` (static initialiser) | 65.39% | equivalent | The bx statics' initialiser (DevvyDont `__sti__all_in_one_bx_cpp`), written as global definitions in retail order: the block manager record (initBlockManRecord), BXrandom/AIrandom, nine tRGB colours, D_004A3E94, the 2D/3D/4D vector constants, t3Matrix/t4Matrix Identity, the zero matrix, tquat/tPose Identity and TheDynamicMemMan. Missing from ours: t3Matrix::Identity (t3Matrix has no constructor, so it is static data here; retail stores its nine floats) and `D_004A3E94 = &D_004A5958` (a constant address, so static data; retail stores it from gp+0x2868). The rest is retail's interleaved store scheduling. Tried first: an explicit (int, int) function with placement new (bxvector's throw() placement new adds null checks). |
## `render/vifpacket` — `func_00393048__Fii` (59.95%)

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
| realcore/file/ps2/cdvd | `CDVD_scandir` | 86.29% | equivalent | Retail enters its record loop at the advance step (after one explicit advance: GCC cross-jumped the second advance into the loop's) and jumps back from a new sector straight to the length test, so its inner loop has no copied exit test at the top; ours copies the test. 2026-12-11 (h2, 85.19% to 86.36%): the record loop as a `for` with the advance as its step and the two kinds of record as if/else. Tried: goto into the advance (69%: right flow, but the loop invariants are no longer hoisted), one loop with the sector read as the else arm (83.68%: same prologue and entry as retail, but the read block is placed at the loop top), the read as the first arm with continue (63%), if + do/while (86.36%), while(1) with a break (86.36%). 86.29% after the split into cdvd.c (the state through gDiscState.Read instead of the cdstate alias). Also: Retail enters its record loop at the advance step (after one explicit advance: GCC cross-jumped the second advance into the loop's) and jumps back from a new sector straight to the length test, so its inner loop has no copied exit test at the top; ours copies the test. 2026-12-11 (h2, 85.19% to 86.36%): the record loop as a `for` with the advance as its step and the two kinds of record as if/else. Tried: goto into the advance (69%: right flow, but the loop invariants are no longer hoisted), one loop with the sector read as the else arm (83.68%: same prologue and entry as retail, but the read block is placed at the loop top), the read as the first arm with continue (63%), if + do/while (86.36%), while(1) with a break (86.36%). |
| realcore/file/ps2/cdvd | `CDVD_readstep` | 88.80% | equivalent | Retail keeps a -1 in a fourth saved register across both signed divisions by 0x800 and orders the head and destination stores differently. |
| lib/path/pathinit | `PATH_addmapfile` | 98.66% | equivalent | EA path library. Register choice only (the slot search counters, the table pointer chain and the clear loop) and one add folded into the 0x48 pointer. 2026-12-12 (opus-hard-1): 98.66% with the 0x48 pointer as node += 0x10 + (count << 4) then aligned (98.15%; retail adds 0x10 apart from the alignment 3) and the clear loop on its own counter. Tried: (count + 1) << 4, count * 0x10 + 0x10, the same form for the event offsets (98.01%, 97.38%). Left: the slot search counter and pointer registers. |
| lib/path/pathnode | `PATHI_calcwaitbeat__FP12PATHFINDNODEP9PATHTRACKP12PATHBEATINFO` | 96.65% | equivalent | EA path library. Only register choice differs around the length-entry copy and the 0x200 compare. Tried a mode local, a bit-field mode (adds shifts), load order and index forms. 2026-12-12 (opus-hard-1): the record declared at its copy, timing read first (no change), timing read in the 0x200 arm (83.35%), a switch on the sync mode (91.27%). |
| lib/path/pathinit | `PATH_addmapfile__FPc` | 98.66% | equivalent | EA path library. Register choice only (the slot search counters, the table pointer chain and the clear loop) and one add folded into the 0x48 pointer. 2026-12-12 (opus-hard-1): 98.66% with the 0x48 pointer as node += 0x10 + (count << 4) then aligned (98.15%; retail adds 0x10 apart from the alignment 3) and the clear loop on its own counter. Tried: (count + 1) << 4, count * 0x10 + 0x10, the same form for the event offsets (98.01%, 97.38%). Left: the slot search counter and pointer registers. |
| realcore/file/ps2/cdvd | `CDVD_scandir` | 86.29% | equivalent | Retail enters its record loop at the advance step (after one explicit advance: GCC cross-jumped the second advance into the loop's) and jumps back from a new sector straight to the length test, so its inner loop has no copied exit test at the top; ours copies the test. 2026-12-11 (h2, 85.19% to 86.36%): the record loop as a `for` with the advance as its step and the two kinds of record as if/else. Tried: goto into the advance (69%: right flow, but the loop invariants are no longer hoisted), one loop with the sector read as the else arm (83.68%: same prologue and entry as retail, but the read block is placed at the loop top), the read as the first arm with continue (63%), if + do/while (86.36%), while(1) with a break (86.36%). 86.29% after the split into cdvd.c (the state through gDiscState.Read instead of the cdstate alias). Also: Retail enters its record loop at the advance step (after one explicit advance: GCC cross-jumped the second advance into the loop's) and jumps back from a new sector straight to the length test, so its inner loop has no copied exit test at the top; ours copies the test. 2026-12-11 (h2, 85.19% to 86.36%): the record loop as a `for` with the advance as its step and the two kinds of record as if/else. Tried: goto into the advance (69%: right flow, but the loop invariants are no longer hoisted), one loop with the sector read as the else arm (83.68%: same prologue and entry as retail, but the read block is placed at the loop top), the read as the first arm with continue (63%), if + do/while (86.36%), while(1) with a break (86.36%). 2026-12-12 (opus-hard-2): read end to end against the retail asm for missing behaviour: none; the directory recursion, the path/sector-buffer save and restore, the file entries (cdfilelist pointer, 0x108 stride) and the sector walk match. |
| realcore/file/ps2/cdvd | `CDVD_readstep` | 88.80% | equivalent | Retail keeps a -1 in a fourth saved register across both signed divisions by 0x800 and orders the head and destination stores differently. 2026-12-12 (opus-hard-2): read end to end against the retail asm for missing behaviour: none; every field store, the signed % and / by 0x800, the cached-sector copy, the flags, the retry count and the semaphore signal match. |
| lib/path/pathinit | `PATH_addmapfile` | 96.51% | equivalent | EA path library. Register choice only (the slot search counters, the table pointer chain and the clear loop) and one add folded into the 0x48 pointer. |
| lib/path/pathnode | `PATHI_calcwaitbeat__FP12PATHFINDNODEP9PATHTRACKP12PATHBEATINFO` | 96.65% | equivalent | EA path library. Only register choice differs around the length-entry copy and the 0x200 compare. Tried a mode local, a bit-field mode (adds shifts), load order and index forms. |
| lib/path/pathinit | `PATH_addmapfile__FPc` | 96.51% | equivalent | EA path library. Register choice only (the slot search counters, the table pointer chain and the clear loop) and one add folded into the 0x48 pointer. |
| snd/ps2/snddrv | `SNDDRV_initpacketbuffer` | 98.76% | equivalent | Only the registers of the SPDIF block differ. A pointer assigned there and never read would match (DevvyDont marks that FAKEMATCH); it was left out. |
| dirtysock/lobbysort | `LobbyMSort` | 80.08% | equivalent | DirtySock merge sort. Retail keeps the run-length array pointer on the stack where ours gives it a saved register, which shifts the frame and registers throughout. First pass. Also: DirtySock merge sort. Retail keeps the run-length array pointer on the stack where ours gives it a saved register, which shifts the frame and registers throughout. First pass. Burnout 3 names it LobbyMSort (lobbysort.o, 0x3EC bytes). 2026-12-11 (h2): freeing on `count >= 0x200` / `size > 0x400` instead of the pointer compares (77-78%), runs and element declared first or last (80.08%, no change). 2026-12-12 (opus-hard-2): read end to end against the retail asm for missing behaviour: none; the run split, the merge passes, the permutation-cycle moves and the frees match; retail's first merge test on the left start pointer is GCC's rotated entry test. |
## animation/animmodel: getFrameRoot__10cAnimModelRC15tAnimBlendFramei (96.84%)

- **What it is:** ported from the PS2 asm with the PSP's structure: find the part's chunk, read the position and
  rotation channels with getFramePartData, mirror them for a flipped frame, and put a root part into the frame's
  OrientationOffset (the PSP tPose::xform, added to vector.h). The rotation is unpacked by DecodeQuat, inline on
  the PS2: one EA hand-written VU0/MMI asm block (file-local in animmodel.cpp; blend uses the same block).
- **Differs:** retail hoists &pose.Q into s5 (and so saves s7) and reads the first mirrored component through it;
  ours computes the address in the block. A few int registers differ at the top, the three rotation floats are
  copied in y, z, x order, and the four quaternion products are stored in another order.
- **Needed:** the tAnimID copied to a local (one lw, then andi/srl), the frame read through a tAnimSourceFrame
  reference (otherwise ld), the flip index as a const reference with `int i = index - 4` (the unfolded -4).
- **Tried:** the flip index by value (unsigned char, int, unsigned int), a ternary, `4u`; the quaternion
  products in five orders and with an x*y local; the rotation vector built from a t3Vector or member by member;
  decoding into a local and copying.
| lib/path/pathinit | `PATH_createstream__FiPciPviiT1i` | 92.91% | equivalent | EA path library. Same code and length (1144 bytes); what is left is register allocation: retail spills the level record (built in a register from its uninitialised stack slot, 0x8(sp)) and keeps size in s8, ours keeps the level in a register and spills size, so the self/base/priority registers shift and the track setup stores are scheduled differently. 2026-12-11 (h2, 55.40% to 87.85%): the two bit searches written inline (the track one tests `((int)(id >> n) ^ 1) & 1` with an unsigned counter set at the top, the player one `(long)player >> (n + 28)` with a signed counter), the level as an int bit-field record (word stores), the chunk count stored as an unsigned char after the -1 fields, `mem` walked forward with a pointer to its start that is reused as the path and name walker, unsigned char reads of the path and name. Tried: the level declared at the top, the size update after the memset, the levels as a chained assignment. 2026-12-11 (opus-hard-2 split into lib/path/pathinit, C++ with -fno-force-addr): 92.91%. |
| snd/ps2/snddrv | `SNDPLATFORM_set3dpos__Fi` | 21.48% | equivalent | EA sound library. The blocks line up with retail by eye, but retail rebuilds the sndgs address in the loops where ours keeps it in a saved register, which shifts the registers and offsets of most later lines. First pass. 2026-12-11 (h2, 20.82% to 21.48%): the mono loop reads the voice once into a local, as retail does. Ours still keeps %hi(sndgs) in s1 from the prologue (retail rebuilds it after each call), which shifts everything after the first branch; the code itself lines up. 2026-12-12 (opus-hard-2): read end to end against the retail asm for missing behaviour: none; every store, call, layout choice, level scale and the rear flip test match. The gap is ours keeping %hi(sndgs) in s1 across the calls (retail rebuilds it after each). |
| snd/mix/sfrsf | `SFILTER_rsf` | 77.16% | equivalent | EA sound library resampler with a hand-written MMI/VU0 loop. Retail keeps every argument on the stack (frame 0xE0, two copies of the object pointer) where ours keeps the object in fp, so the code around the loop differs. 2026-12-11 (h2): retail passes the asm operands in t9, fp, v0 and v1 and spills every value that lives across the asm, so its clobbers likely leave no saved register free. Adding $2, $3 or $25 to the clobbers fails to compile (no register for the operands); "$30"/"$fp" and "$31" are accepted but change nothing. |
| lib/path/pathnode | `PATHI_queuenode__FP9PATHTRACK` | 93.69% | equivalent | EA path library. Remaining: a few saved-register swaps (the branch value and the node offset), two stack slots swapped, and the two lead-timing arms laid out slightly differently. 2026-12-12 (opus-hard-1): 93.69% with the record index in its own local in the inlined PATHI_sampleoffset (retail subtracts the 1 before scaling instead of folding it into a -8 offset). The same local at the two mDuration reads, alone or together, is worse (92.79%, 93.47%, 93.24%); a sample local used for the > 0 test too, no gain. |
| av/cmn/avsubtitle | `Init__Q24RCMP17AV_SUBTITLE_ARRAYPvUi` | 86.10% | equivalent | RCMP subtitle text parser. Ours has a 0x10 larger frame and a different stack layout: retail places the column map (13 ints) at 0x118, after every block's at/left/value slots (0x80 on), ours places it right after the lengths at 0x80 with the block locals after it, so every stack offset and the induction registers differ. 2026-12-11 (h2, 82.33% to 84.76%): the column map set with 13 plain stores as retail does (a loop stays a loop; an initialiser list copies from .rodata, 79%). |
| snd/mix/sfrsf | `SFILTER_rsf__FPviT0T0i` | 96.04% | equivalent | EA sound library resampler with a hand-written MMI/VU0 loop. Retail keeps every argument on the stack (frame 0xE0, two copies of the object pointer) where ours keeps the object in fp, so the code around the loop differs. 2026-12-11 (h2): retail passes the asm operands in t9, fp, v0 and v1 and spills every value that lives across the asm, so its clobbers likely leave no saved register free. Adding $2, $3 or $25 to the clobbers fails to compile (no register for the operands); "$30"/"$fp" and "$31" are accepted but change nothing. 2026-12-12 (opus-hard-1, goto clean-up): 96.04% with the silent exit as an inline helper returned from both places (was a goto; a duplicated block gives the same). Left: argument spills and the history clear order. |
| lib/path/pathnode | `PATHI_queuenode` | 93.69% | equivalent | EA path library. Remaining: a few saved-register swaps (the branch value and the node offset), two stack slots swapped, and the two lead-timing arms laid out slightly differently. 2026-12-12 (opus-hard-1): 93.69% with the record index in its own local in the inlined PATHI_sampleoffset (retail subtracts the 1 before scaling instead of folding it into a -8 offset). The same local at the two mDuration reads, alone or together, is worse (92.79%, 93.47%, 93.24%); a sample local used for the > 0 test too, no gain. |
## util/all_in_one_util: func_002D2988__Fii (76.61%)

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

| lib/path/pathaction | `PATHI_serviceaction__FP9PATHEVENTP10PATHACTION` | 95.78% | equivalent | EA path library event item runner. Found in round 3: an unknown command sets the done flag (`default:`, also the shared tail the other commands jump to); the comparison switches list `case 0` last; the next-part compares are unsigned; the per-op null-check orders differ (op 1/5/6 node first, op 2/3/4 next first); `part` is `(int)(data << 8) >> 24`; `current` is read after the node search; the mode is unsigned. Left: the data==6 test's flag word (retail ors 0x20000, 0x400000 and 0x4000000 separately, ours folds them into 0x442 and reads the node with lhu instead of lh), and register choice in the loop head, the track copy and the setter cases 6/11/16 (retail's 7/8 share case 12's tail). |
| render/ps2screentint | `Swizzle4Block__10cPS2TexManPUcT1` | 95.03% | equivalent | The 4-bit block swizzle (first C++ for it). Same code; only registers differ: retail keeps dst in s0 and the outer counter in t9, ours the other way round, and one srl lands in v1 instead of v0. The `& 0xF0` on the high nibble is what gives retail's `and -16`. Tried: int/unsigned loop counters, n declared before or after the loop variables, k declared at the top, `*dst++`, a dst copy, `dst[n] =` then `n++`, separate locals for the second index/shift (68%), the high nibble inline in the store, the or operands swapped, a mask local, `index / 2`. 2026-12-12 (opus-hard-2): DevvyDont's variable reuse (one entry and one byte-index variable for both nibbles, walking the order table by pointer) gives 95.03%; its match also pins dst to $16 with a register asm (FAKEMATCH), so the dst/outer-counter tie stays. A `register` local or parameter, a copy of dst and a do-while outer loop do not change it. 2026-12-12 (w2): DevvyDont's match is a FAKEMATCH (FM_REG pin of dst to $16 plus reused locals; its notes give 96.45% without the pin), so not ported. |

## render/ps2graphicsman: cPS2GraphicsMan::RenderModel (90.48%)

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

## animation/animmodel: blend__10cAnimModeliPC15tAnimBlendFrameb (88.70%)

- **What it is:** ported from the PS2 asm with the PSP's calls as a guide (getNumFrameParts/getFramePartID,
  getFramePartData, as4Vector/scale, tPose::xform, OffsetBlend, DecodeQuat, tquat::operator[], QuaternionBlend,
  asQuaternion). Three passes: split the bones into levels (local struct tUnknownBlendLevel, 0x110 bytes, 64 of
  them) and give each frame its share per level, with lower priorities getting what the higher ones left (0.03
  and 0.97 thresholds); blend each frame's morph, offset and rotation channels into the model; put unset bones
  back to their rest pose. OffsetBlend and QuaternionBlend (PSP names) are EA hand-written VU0/MMI blocks, inline
  on the PS2 (file-local, next to DecodeQuat from getFrameRoot).
- **Differs:** register allocation only, as far as I can see. Retail spills the current priority to the stack
  and keeps the part and level loop counters in t registers saved around each call (caller-saves); ours keeps
  them in s registers. Ours also hoists 1.0f into f21 over the part loop (retail rebuilds it per test), so the
  frame is 0x40 smaller and the s/f registers shift from there.
- **Needed:** the offset channels assigned member by member (lets w = 1 fold into the flip scale), a
  morphOffset local used for both morph pointers, the bone mask bit tested with `== 0` (no sign extension).
- **Tried:** a ternary for the morph pointer, a pointer walk for the morph blend, the priority declared apart,
  the level count as a loop variable.

## main/crowdman2d: `renderFlashes__11cCrowdMan2d` (75.22%)

Same calls and draw-state writes. `SetTextureClamp(3, 0)` (the per-stage form) gives retail's unfolded
`and -0xd; ori 0xc`; the one-argument form folds it to a plain `ori` (73.13%). Left: retail hoists the five lui/ori
draw-state masks (depth mask, depth test, alpha test, alpha ref, alpha sort ref) into s3-s7 before the loop and keeps
`started` in a6, saved round the DrawSprite call (frame 0xF0); ours hoists the default draw state address and -0xd
instead and keeps `started` in s3 (frame 0xC0). The same pattern as cGame::renderVideo. Tried: `bool started` (no
change).
2026-12-12 (DevvyDont's //100% form): its body writes the same draw-state fields as our setters, in the same order. Ported its forms (a `self` copy, a list pointer for the life test, the depth-mask bit as `(*p & ~m) | m`): 75.22% each. Same code inside the loop; retail hoists the five lui/ori masks (~0x1FFFFC00, ~0xFF000, ~0x300000, ~0x1800000, ~0x400000) out of the loop into s3-s7, so the started flag goes to a caller-saved register saved around DrawSprite. Ours hoists -0xD and the default state's %hi instead. Not a source-form difference so far.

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
