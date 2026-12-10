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
| intersect/nash | `findkey__Q24nash4NashRQ24nash7CellKeyRC9tBoundBox` | 97.11% | equivalent | Same loads, compares and stores. Ours moves the same int into fv1 again (`mtc1 v0, fv1`) at three of the per-axis steps where retail reuses the earlier copy, so it is 3 instructions longer and the alignment nop moves; the .lit4 loads differ only by not-yet-linked relocations. Recorded on review, attempts not logged. |
| sound/ssxSFX | `Lift__9cSSXAudioP6cRider` | 98.57% | equivalent | Same calls and stores. The volume clamp `max(min((int)(speed * 127), 127), 64)`: retail ends it `bnez a0, end; s7 = v (delay); s7 = 127` with the first `v < 127` test jumping to that final `s7 = 127`; ours makes the second min a conditional move (`s7 = 127; movn s7, v, a0`), 8 bytes shorter. Tried: the clamp on an `int` local (both tests become conditional moves), the whole expression as the macro argument, an if/else on the min, the PSP inline `getAudioSpeed_0_to_1()` as the argument (the current form; it gives retail's first two tests), a min statement before the clamp, `int twoPlayer`, the max as an if/else, a ternary and an if over a default of 64 with the min expanded in each arm (95.65–98.57%), and the clamp as `long`, with `127L`, on a named `int` and as `const int`. Retail's redundant second `v < 127` branch says the min is expanded twice; nothing tried keeps it a branch. |
| be/beintsavefile | `loadSaveGame__16cBESaveInterfacePc` | 96.94% | equivalent | Same reads, copies and calls. Retail keeps the pointer past the options (`in + 0x288`) in s1, the parameter's old register, and copies it back to s0 after the copy loop, with the `%hi(highScores)` in s2; ours puts it in a0 and uses two saved registers. Tried (4): `in += size` on a local, the first copy from `data` with `data += size; in = data` (91.65%), `data += size; in = data` after copying from `in` (96.94%), and the plain `getThis()->discard()` calls (93.96%; the reused `cBEInterface*` local is what gives retail's `daddu a1, v0`). The matched neighbours: generateSaveGame needs the high-score size in an `int` local (retail calls memcpy there), generateSaveProfile and loadSaveProfile copy the character ID with a 1-byte memcpy |
| sound/musicsys | `__9cMusicSysiii14eSOUNDDEF_MODE` | 97.94% | equivalent | The cMusicSys constructor (was func_002B28C0). Same operations; only register allocation differs: retail keeps %hi("GLOBAL") (D_004A3570) in s8 from the top of the body, CSE'd for both FindSection and the strcasecmp in the song loop, and rematerializes the constant 1; ours keeps 1 in s7 (shift, ADDTOFE compare, CATEGORY store), so 0x420 moves to s8 and the GLOBAL high part is recomputed. The compiler-generated virtual-base setup and stack vtables match. Tried: a local for the GLOBAL pointer (at the top and before the parser), `section` starting as GLOBAL, a sized extern (goes gp-relative), non-const externs, 1UL / cast / local mask, for/while/break forms of both parser loops, statement order around rewind. `*DisplaySongName[i] = *D_004A35A8` (non-const extern) gives retail's single-pointer init loop; `Songs[i] = song` after the new gives its store order. |
| world/worldview | `isBoxValid__10cWorldViewRC9tBoundBox` | 93.21% | equivalent | The first test: retail keeps mp_Section in a register, indexes the hulls from a scratch register and reloads m_iGlobalHull for the call; ours loads it once into the argument register. Tried: a section pointer or reference, pointer arithmetic, getHull, a hull pointer or reference, flags and a cache local (best) |
| be/bedbprofile | `func_00152528__16cBECharProfileDB13eBELocationID12eBEGameEventi` | 97.79% | equivalent | Callee-saved register names only: retail has this in s1 and the medal in s2 (ours the other way round). Same instructions otherwise. Tried: nested and early-return forms, count pointer forms, counts as a struct array (best) |
| visualfx/boardwakefx | `update__12cBoardWakeFX` | 97.80% | equivalent | DevvyDont port with a local cWakeParams (w7) and the double-evaluating MIN/MAX speed clamp. The clamp needs the limit as `kph2cps(60.0f)` (path/pathsys.h): with a plain 1666.67f g++ folds the MAX test and CSEs the second length (94.01%). Same size now; only registers differ: the three board rows for the spray position build their addresses as index + base (retail base + index), and the fMin/bracket temporaries of the turn use other float registers. Tried: one const t4Matrix& per row, before the expression (94.99%) or in its own block (96.68%); a t4Matrix* local (96.53%); the forward row through a reference (kept, +0.1%); grow before fade (kept, 97.60% from 96.65%); `>` exit test, a line reference; 64 MIN/MAX spellings and argument orders (all 93.4-94.2% without kph2cps) |
| visualfx/lensfx | `DrawLens__10cLensFxMani` | 93.47% | equivalent | Only address arithmetic: retail forms this + 0x6070 before adding the sun halo offset, and swaps the operands and registers of the two halo loop pointers. Tried: pointer and row forms, inline accessors, and other array shapes |
| visualfx/sunfx | `Process__8cSunHaloR9tViewInfoi` | 99.48% | equivalent | Only stack slots: retail puts the sun position (and the transform result) at sp+0x10 and the getOffset/negation temporaries at 0x20/0x30, ours the other way round. Tried: sunPos declared after camPos, sunPos as the transform result, both declared first, a block for the transform, a by-value or by-reference helper, one expression; 2026-12-09 (opus-2): retail has camPos at 0x0, the transform result and the sun position sharing 0x10, and the negation temporaries at 0x20/0x30. One vector for result and sun position 98.10% (97.66% uninitialised, 97.11% as one expression); both vectors declared before `camPos = -getOffset()` 89.44% (98.09% without the copy); a `const t4Vector&` to the negation 90.46%; result declared early 90.71%; the negation and transform in a block with a separate offset 99.50% (not kept) 2026-12-10 (agent-1): DevvyDont's layout (camPos and sunPos declared first, the transform written into sunPos, camPos = sunPos with w 1, sunPos reassigned): 98.09% with the 4-float constructor, 99.38% with component stores, 99.39% with the negation in an inner block. |
| visualfx/lensfx | `DrawLens__10cLensFxMani` | 97.61% | equivalent | A `cSunHalo* sun = mSunHalo[0]` local gives retail's this + 0x6070 before the view offset (93.47% with `(mSunHalo[0] + view)`). Left: the halo loop forms the object pointer as (this + 0x68) + view*0x3000 and the mbOnScreen pointer as (view*0x3000 + 0x94) + this; ours the other way round. Tried with the sun local: a row pointer (78.33%), a `cLightHalo (*)[256]` local for both or either use (85.62-93.94%), pointer forms for the flag or the Render call (no change); earlier: inline accessors and other array shapes 2026-12-09 (agent-1): a `cLightHalo* halo = &mLightHalo[0][view][i]` local declared before the flag test and used for Render gives retail's loop registers (97.92%, below the partial bar; the same with `mLightHalo[0][view] + i`, a separate flag local, `!= 0`, `(*mLightHalo)` or a lights row pointer for the flag), but the two bases stay swapped. The flag through that pointer or a reference 83.38% (228 bytes); a lights row pointer for the halo 94.17%; an `int* num` count pointer 90.33-93.59%; while, continue, `!= 0`, `(mLightHalo[0][view] + i)` and `(*mLightHalo)` without the halo local 97.61%. |
| visualfx/lensfx | `ProcessLens__10cLensFxMani` | 89.10% | equivalent | The sun local (as in DrawLens) plus a `cLightHalo (*lights)[256] = mLightHalo[0]` local give retail's address arithmetic (82.11% before). Left: one more saved register: retail schedules the view*0x3000 mult before copying &mNumHalo[view] into s3, so view and that pointer share s3; ours keeps view in s4. Tried: a row pointer (83.36%), `mLightHalo[0][0] + view * 256` (83.36%), the locals declared together (83.24%), a row from the array local (84.08%) |
| visualfx/lensfx | `SampleLens__10cLensFxMan` | 93.55% | equivalent | A failed sample reads index 1 of mSunHalo / mLightHalo. With `int last = 1` the code matches except that ours computes 1 * 0x6000 at run time where retail has the constant 0x6088 in a stack slot. Tried: literal [1] (85.52%, folds into this + 0x6088), last declared at other places or as buffer ^ 1 / 1 - buffer (85-93.55%), references to the other entry, inline accessors taking the buffer |
| visualfx/lensfx | `ProcessLens__10cLensFxMani` | 90.91% | equivalent | The sun local (as in DrawLens) plus a `cLightHalo (*lights)[256] = mLightHalo[0]` local give retail's address arithmetic, and an `int* num = &mNumHalo[0][view]` pointer for the loop bound (2026-12-09, was 89.10%) moves the count load as retail has it. Left: retail forms that pointer as (this + 0x60) + view*4 and copies it into s3 after the view*0x3000 mult, so view and the pointer share s3; ours forms (view*4 + 0x60) + this and keeps view in s4 (frame 0x70 against 0x60). Tried: `mNumHalo[0] + view` and the pointer declared before the lights local (90.91%), `num += view` on `&mNumHalo[0][0]` (86.29%), a `mNumHalo[0]` row (86.54%), a while loop, `count > i`, `(lights[view] + i)->` (89.10%); earlier a row pointer (83.36%), `mLightHalo[0][0] + view * 256` (83.36%), the locals declared together (83.24%), a row from the array local (84.08%) |
| visualfx/lensfx | `SampleLens__10cLensFxMan` | 93.55% | equivalent | A failed sample reads index 1 of mSunHalo / mLightHalo. With `int last = 1` the code matches except that ours computes 1 * 0x6000 at run time where retail has the constant 0x6088 in a stack slot. Tried: literal [1] (85.52%, folds into this + 0x6088), last declared at other places or as buffer ^ 1 / 1 - buffer (85-93.55%), references to the other entry, inline accessors taking the buffer. 2026-12-09: last = buffer + 1 (93.55%), [buffer + 1] (90.62%, 504 bytes), [buffer + last] (93.99% but 504 bytes: retail keeps 0x6088 as a stack-slot offset added to the view offset before this), [0][view + 2] (84.56%) |
| sound/ssxAudio | `UpdateMix__9cSSXAudio` | 80.05% | equivalent | Same logic; retail reaches mMixFinalValue through the mMixLevel pointer (+0x5C) and strength-reduces one pointer fewer, so the loop registers differ. Tried a volume-control reference and the reversed comparison |
| fe/ovstatereplay | `onWidgetEvent__19cOVState_SAVEREPLAYP8cUIThingUi` | 96.02% | equivalent | Registers for the 1/6 constants, order of the last stores |
| fe/ovstatereplay | `onWidgetEvent__20cOVState_SAVEOPTIONSP8cUIThingUi` | 93.09% | equivalent | As SAVEREPLAY's 2026-12-08: retail (and the PSP build) stores mIsProcessing = true before writeSetFileType and again after it; writing it that way gives the right stores but 92.39-92.68% (retail loads the 1 into s3 at the case entry and keeps this in s0). |
| fe/ferider | `addTextureFile__8cFERiderPvb` | 94.97% | equivalent | Retail walks a pointer at the image table's Offset field (file+0x14); ours points at the entry (file+0x10, load at +4), which shifts the prologue order. Tried: INLINESHAPE_pointer with an index (86.54%), an explicit tShapeFile local with an index (86.54%), declaring the name buffer first (83.43%). The name buffer is `char name[8] = "\0"`: retail copies two bytes of a .sdata literal and clears six |
| fe/ferider | `func_0019FD58__8cFERider` | 93.05% | equivalent | Instruction scheduling only: retail fills the MEM_fill size in the jal delay slot and sets the second loop's pointer and constants in another order. Tried: declaring files before count, an (i, item) comma loop, incrementing item at the end of the body, reusing the first loop's pointer (91.99%) |
| fe/ferider | `func_001A0100__8cFERider` | 98.47% | equivalent | Only getBolt's `index * 0x38 + base`: retail loads the table pointer before the multiply and keeps the index in a0, ours loads it after with the index in v1. The first loop needs its slot pointer taken inside the body (`&career->Unknown290[i]`); that gives retail's reload of the spilled career pointer. Tried for the rest: getBoltAt as `mpCharBolts + index`, `index + mpCharBolts`, a ternary (93.87%), the test inverted (93.87%), a local table pointer, and in the caller a local database pointer (96.83%), a local index, and getBoltAt called directly. |
| fe/ferider | `loadModels__8cFERiderP13cBEProfileLibP14tBEProfileSlotbi` | 95.81% | equivalent | Retail sets the first loop's slot pointer after the file manager address; ours before, which moves s0's save in the prologue. Tried: the four orders of the count, db and files declarations (90.07% to 92.48%) |
| render/irradiance | `func_00389308__11cIrradianceffffRC8t3Vector` | 54.19% | equivalent | Same arithmetic and constants. The nine SH projections per channel (0.282095, 0.488603, 1.092548, 0.315392, 0.546274) are stored to a stack array, and the cosine-lobe factors (0.858086, 1.023328, 0.886227, 0.247708, 0.429043, 0.743125) fold them into the ten rows. With the source using the constants in retail's literal-pool order, all 11 are hoisted in the same order. What's left is register allocation: retail moves x to $f16, keeps scale and x^2-y^2 in callee-saved registers (11 saved; ours 9), reloads sh[0] from the stack, and addresses rows 0 and 1..6 through two stepped pointers. Tried: the rows through Row(k), a stepped channel pointer, the array outside the loop, the scaled terms as separate locals (38.31%), and the natural sh store order |
| fe/ovstatenewrecord | `onCreateScreen__22cOVState_HEAT_PREEVENT` | 95.85% | equivalent | Register allocation only (same size apart from one hoisted instruction): retail keeps this in s5, the heat in s4 and the character interface in fp, spills the loop limit and spills the score interface; ours swaps this/heat, keeps the loop limit in s7 and spills the character interface. Tried statement order, argument temporaries, array-pointer locals and a format-string local |
| fe/ovstateeventresults | `onCreateScreen__21cUnknownOVState473E00` | 84.89% | equivalent | Register allocation: retail keeps human rider in s4 and rewards in s5 (spilling human*4); ours spills the raw index and puts rewards in s6. new_record test is 5 instructions shorter |
| fe/ovstateeventresults | `onCreateScreen__21cUnknownOVState473ED8` | 95.62% | equivalent | Register allocation (retail keeps event-6 late in s7, human in s8) and the 0..3 medal test: retail is a four-compare chain (`beqz`, `== 1`, `== 2`, `!= 3`) over one body, ours folds to one range test (sltiu 4). Writing the help text's time/score test as `event - 6` again instead of the `kind` local gave 95.62%. Tried for the chain: `medal == 0 \|\| medal == 1 \|\| ...` on a local, on the array element, nested, negated and on a local enum (all fold), an else-if chain or a switch with the body repeated per case (92.53–94.93%, not merged back), and a volatile local (95.94% but 32 bytes longer). |
| fe/ovstateeventresults | `onCreateScreen__21cUnknownOVState473D28` | 96.57% | equivalent | Register allocation only (same size): retail has human in s0 and medal in s1 (ours swapped), keeps the new_record widget in s2, and the setUnicodeString call args are scheduled in the other order |
| animation/gameanimmap | `func_003150F8` | 97.83% | equivalent | The static initialiser (config/static_inits.txt). The instructions now all match: tWorldPainterRegionType's constructor takes int (it was unsigned int) and this unit passes a layer of -1. What still differs is only relocations: retail never names the addresses of three of this unit's cfm_sav.h copies (kLens0Colour 0x4FE430, kUberPowerGlowColour 0x4FE5A0, kMissionStatusCompleteColour 0x4FE640 and its neighbours) as D_ symbols, only as raw lui/%lo rows, so scripts/match_rules.py has no address to pair them with. Needs a match-rule extension or per-unit names for those copies |
| camera/camera | `updateCamMat__13cSimpleCamera` | 98.96% | equivalent | Written as PSP does it: D_004C53A0 (the racealgorithms axis-swap matrix), the rotation, then translate(t4Vector(-t3Vector(Pose.P), 1.0f)); the stack layout matches. Left: the three position loads/negations come out x, y, z where retail does z, x, y, and retail reuses &CamMat in v1 for translate where we recompute it from a0. Tried: member stores in z, x, y order, a position local, named position/negated locals (98.81%), a t4Matrix& local for CamMat 2026-12-10 (agent-1): a `t4Matrix& view = CamMat` local (DevvyDont keeps &CamMat in one pointer) 99.02%; with DevvyDont's pos/neg component vectors 99.02%, one component-built offset 93.21%, t3Vector pos/neg 98.97%. |
| camera/camera | `func_0015E050__16tUnknownFECameraRC8t4VectorT1` | 95.67% | equivalent | 2026-12-09: 95.13% before 6bd2bfa6c (12-07) made t4Matrix::translate take the offset row as an input operand (the old output operand gives 95.13% back). Before: updateCamMat inlined (D_004C53A0 and the PSP translate expression, as in cSimpleCamera::updateCamMat): retail keeps &Pose.Q (this+0x30) in a1 and CamMat (this+0x40) in a2, we have them swapped; same position-order difference as updateCamMat. Tried: a const tquat& local for Q, swapping the two w stores |
| camera/camera | `updateCamMat__7cCamera` | 93.67% | equivalent | 2026-12-09: 95.15% before 6bd2bfa6c (12-07) made t4Matrix::translate take the offset row as an input operand; GCC now also keeps the CamMat row addresses this+0x50/0x60/0x70 in two more saved registers (1620 bytes against 1584). Tried under it: tPose::setIdentity (PSP name), t4Matrix& locals, the PSP translate expression, offset locals (93.02-93.67%). Before: Same logic, calls and stack layout. Retail keeps sp+0x20 (the getPose/rotation temp slot) in s2 from the prologue and copies the 0.0/1.0 identity constants into the blend loop (mov.s); ours rematerialises the address, and the float and s registers shift from there. The inlined view matrix starts from D_004C53A0, the racealgorithms axis-swap matrix, as in retail. Tried: the PSP translate(t4Vector(-t3Vector(Pose.P), 1.0f)) expression (95.12%; the named locals stay), tPose pose at function scope or per iteration, a block around the inlined updateCamMat, t4Vector(0, 0, 0, 1) for the identity, a 1.0f local, a by-value blend helper (same score as the explicit locals), the two w stores swapped, totalWeight per loop (91.98%) |
| camera/trigger/cameratriggervolumes | `containsPoint__12cCTVolumeBoxRC8t4Vector` | 97.78% | equivalent | 2026-12-09: 98.76% before 6bd2bfa6c (12-07) made t4Matrix::translate take the offset row as an input operand (the old output operand gives 98.76% back). Before: Only scheduling at the static axes table: retail stores the `local - Scale` vector before loading the guard, ours after, and the face loop swaps v0/v1 around the -1 scale and the dot product. Tried: the static at the top of the function (83.04%) or before the face vectors (77.60%), unary minus on the axis, `0.0f <` comparisons, an axis reference, one `||` test (97.27%), no w = 1 on the local point (97.51%), a t3Vector round trip (94.01%) |
| camera/race/racealgorithms | `updateCamTargetLate__21cLookAtChaseAlgorithmRC11cChaseSetupfffff` | 97.90% | equivalent | Which float register holds the speed factor: retail computes it in fv0 (the constant's register), ours in ft0. Tried: the product and the min in two statements, the min's operands swapped, `overSpeed *=` first (97.81%), and fMin (95.28%) |
| camera/race/racealgorithms | `updateDropWithSpeed__21cLookAtChaseAlgorithmRC11cChaseSetupfffff` | 98.20% | equivalent | Float register choice only: the speed-factor block uses ft1/ft2 for fastSpeed and the shared 0.0f where ours uses ft0/ft1 (see the racealgorithms details) |
| camera/race/racealgorithms | `updateHalfPipeCam__21cLookAtChaseAlgorithmRC11cChaseSetupf` | 99.64% | equivalent | Store order of two assigned vector results (HalfPipeFullOut and HalfPipeRotator against their return temporaries); which product register the shared angleInRadians inline uses for (a.a)(b.b) (retail keeps the inbound look's; the (b.b)(a.a) form fixes it but breaks calcPitchHeading); two float registers in the inlined tquat::setAxisAngle. Tried assignment expressions, scoped and named quaternion temporaries, locals in the helper and both argument orders |
| intersect/worldsphere | `IsTriInt__C12cWorldSphereRC8t4VectorN31R8t4VectorT5Rf` | 98.09% | equivalent | The registers holding this and p0 are swapped (s1/s2); Is2SidedTriInt, with the same body, matches. Tried: early returns, a result bool, offset and contact locals, a p0 reference, scalar-first multiply |
| luno/lunotable | `set__Q24luno10cLunoTableRCQ24luno8cLunoVarT1` | 94.18% | scheduling | retail needs saved registers s0-s4, ours s0-s5 (12 bytes more); code is the same (task 4806) |
| object/crowdman3d | `func_00344E18__22tUnknownCrowd3DSection` | 93.43% | equivalent | Same calls and tests. Retail counts the loop down (31 to 0) with a pointer to the instance ID and a separate i*8 offset for TextureFrame; ours keeps i and shifts it, and the this/instance and graphics/pointer registers swap. Tried: Instances[i] everywhere (93.25%, right loop shape but registers swapped), an explicit pointer increment (90.86%), D_004A5B80 at each call (83.15%), continue-style tests (93.25%), the id copied to a local (89.87%), the NumTextures test inverted (73.99%) |
| ai/motion/wipeoutmotion | `func_00137138__14cWipeoutMotion` | 98.85% | equivalent | Same size as retail. The only difference: -fforce-addr keeps the address of the temporary used by the first push (sp+0x3E0) in s0 and reuses it for the applyForce argument of the bounce, so retail's two argument set-ups come out in the other order. `push = ...` as an assignment removes the reuse but adds a temporary; an if block around the rest, other multiply orders, a reference or direct-init for push, a local for the timer rate and an inline board move did not help. |
| ai/motion/wipeoutmotion | `stepGroundMotion__14cWipeoutMotion` | 99.08% | equivalent | Same size as retail. Two spots differ: in the applyForce call on the ground instance, retail keeps the active node in a4 with a plain beqz and sets the info argument in the delay slot, where ours keeps it in a1 behind a beqzl; and the call's argument set-up is scheduled differently around the force temporary. Tried: `info.Inst && info.Inst->m_pActiveNode`, an assignment in the condition, a named force or change vector (all 97.99-99.08%). The patch reset test goes through a short parameter (PSP tIntersectInfo::isPatchResetSurface(short)), which gives retail's lh |
| util/menu | `input__13cTextMenuItem` | 97.74% | equivalent | Only the address of `Text[CursorPos]` before the two shoulder-key loops: retail adds CursorPos to this, then 0x18; ours adds 0x18 to CursorPos first. Tried: a char reference or pointer (several spellings), an index local, an array reference (uses the Text base register instead) |
| intersect/overlaplist | `gettyped__12cOverlapListRC9tBoundBox` | 99.98% | equivalent | Same code; only the stack slots of four spilled octant addresses differ (retail 0x18-0x24 in one order, ours two pairs swapped). Tried: either order of the two invalidating stores, deletecount after the callback, a local nash pointer |
| intersect/overlaplist | `getpatchesandinstances__12cOverlapListRC9tBoundBox` | 99.99% | equivalent | Same code; only the stack slots of four spilled octant addresses are rotated (retail 0x28-0x34, ours starts at 0x34) |
| intersect/overlaplist | `staticObjectIntersect__12cOverlapListR19cWorldIntersectTypeP14tIntersectInfoib` | 96.01% | equivalent | Registers of flags, info and max are rotated (retail s7/s6/s5). Tried: a ternary, flags before count, unsigned flags, flags set inside the loop or in the call |
| intersect/overlaplist | `terrainIntersect__12cOverlapListR19cWorldIntersectTypeP14tIntersectInfoiP8tIntHint` | 99.42% | equivalent | Only the registers of info and &t4Vector::Zero are swapped (s7/s8). Tried: a walking output pointer, a per-hit reference and a per-hit pointer |
| main/memcard | `SetState__17cMCOverlayManager22tMCOverlayManagerState` | 93.17% | equivalent | Only the kMCOverlay_CreateFile case: in the Settings branch our allocator swaps the registers of format and mFileName (s1/s2), so it keeps mFileName in one more saved register (frame 0x670, not 0x660) and the three sprintf tails are not cross-jumped into one. Every other case matches, in retail's case order (not enum order). Tried: a single sprintf after the if/else with argument locals (91.80%), a switch on mFileType (92.07%), a local mFileName pointer (91.83%), &mFileName[0], buffers at function scope, all six buffer declaration orders. 2026-12-06, from the RTL dumps: the extra register is the copy PRE makes for `this + 0x134`. The address is computed in each arm and again for CreateFileSlot, so gcse puts `shared = this + 0x134` at the end of each arm; cse2 turns that into a copy of the arm's register and sched1 moves the copy up above the sprintf, where both are live. Retail has no copy (one register, s2, in the arms and the tail), which is what you get when the copy sits right after the arm's computation. Tried: the four tail statements written in each arm (frame 0x660 and retail's registers, but the tails are only merged at the last call: 86.47%), and a local pointer set in each arm (frame 0x660, but this/pointer and format/prefix swap registers) |
| main/memcard | `ManagerLoadSaveUpdate__17cMCOverlayManager` | 91.28% | equivalent | Same logic and calls. Retail turns the two failed-state tests (`mState != SaveFailed && ...`, the second also `mLastCheckDevice >= 0`) into a 0/1 value with an xori/beqz chain and tests that; ours branches with beq. A file-local inline bool helper gets 93.88% (xori still differs), but the PSP debug build writes the tests inline in the if, so I kept them inline. Also tried: `!(a \|\| b)` forms, a (bool) cast, a ternary, a switch helper, int/bool return types |
| fe/festatebigradio | `updateButtonsText__19cFEStateRequestLinei` | 97.53% | equivalent | Only the owned-song branch: retail copies the 64-bit playlist into a0 for the later selected test and uses v1 for the mask, ours keeps one register (one instruction fewer). Tried (7): nested ifs, the selected or only test in a local first, a playlist local, the add case first |
| fe/festatebigradio | `updatePlayListCheckMarks__19cFEStateRequestLine` | 88.76% | equivalent | **MATCHES with -g** (flag on hold; see docs/notes/compiler_versions.md). Same size; only the row test block differs: ours schedules `li a1,1` and the loop increment above the branch and keeps the icon in a2 (retail a3). Tried: index local, the sum written twice, reversed compare, swapped operands, continue form, a song getter, unsigned song, setVisible before reading the song (worse) |
| object/flexbridgenode | `applyForce__15cFlexBridgeNodeRC14tIntersectInfoRC8t4Vector` | 95.87% | equivalent | Same instructions and frame; retail computes the node address twice (two `mult` by 0x50, the F one in a3 and the T one in a1) and hoists both, with the 0x50 constant, above the invMult/scale, where ours computes it once. Tried (10): nodes[index] twice through a Nodes local (two mults, but late: 92%), Mesh.Nodes[index] twice, node reference or pointer, separate F/T references or pointers, a ForceScale local, a torque local |
| object/flexbridgenode | `updateIntersectInfo__15cFlexBridgeNodeR14tIntersectInfo` | 96.53% | equivalent | Same VU0 sequence. The PSP build reuses one t4Vector local for XAxis * W, the position and the final velocity (named locals for angVel, arm, the transformed V and the cross term); that form takes it from 95.35% to 96.53%. Still different: retail's frame is 0x10 smaller: it puts the arm in the XAxis * W slot and the velocity sum in the position's slot, and keeps the node address in s0 (ours s1). Tried (15): an index and nodes local (needed for the load order), reusing the position or a named arm vector, uninitialised declarations, one declaration statement, const reference bindings, the whole cross term inline; 2026-12-09: the PSP reused-local form with the cross term inline or the velocity named, angVel declared first (95.61%), the temporary reused as the arm and the position as the sum (96.54%). |
| object/flexbridgenode | `setupGrid__15cFlexBridgeNode` | 99.74% | equivalent | Same code and frame; only the stack slots of four spilled values are rotated (retail: &BoundBox 0xF0, &colours 0xF4, numFaces-1 0xF8, &oldBox 0xFC; ours puts &BoundBox last). Tried (12): a BoundBox pointer taken early, oldBox declared first or assigned later, a lastFace local, the local arrays in other orders or declared later, the pad inline or BoundBox.expand, the node from the instance local, numVerts/numFaces/graphicsMan in other orders, the grid pointers declared apart |
| fe/festatecharequip | `onWidgetMenu__17cFEStateCharEquipP7cUIMenuUiUi` | 97.65% | equivalent | Register choice only in event 6: retail keeps the selected index in a0 and the item in a1, ours the other way round. Tried: no item local, the item declared first, a menu local, a function-scope index, a default label before the case |
| fe/festatecharequip | `func_0019B180__17cFEStateCharEquipi` | 98.98% | equivalent | Callee-saved register names only: retail has the profile in s3 and the mItems address in s4 (ours s4/s3), and the store-mode loop counter and mItems base in s5/s6 (ours s6/s5). Matching loop shape: both loops as index for loops, the store-mode add guarded by `!(flags & 0x20) ? (entry->Unknown2 & 2) : func_0019AFD0(...)`. Tried: MEM_fill(&mItems), split declarations of profile and count, no equipping local, loop 1 as one || condition (fixes the registers but hoists the -1 compare constant into s8: 95.19%), loop 1 as a ternary, nested ifs or goto; earlier: pointer and countdown loops in eight forms |
| fe/festatecharequip | `onWidgetEvent__17cFEStateCharEquipP8cUIThingUi` | 91.88% | equivalent | Callee-saved registers only: retail has this in s0 and the widget in s2 (ours s1 and s0), which also changes three branch-likely delay slots. Tried: a row-width pointer local, a folder-stack local (folds the -1 index), a widget local, an if (widget) block |
| fe/festatecharequip | `__17cFEStateCharEquipP9cUIEnginecbT3` | 85.79% | equivalent | Instruction scheduling only: retail builds each texture-bank element lookup as engine in s0 with +0x58 added after the call (ours folds +0x58 first), keeps the store run of mNumItems/Unknown960/mLoaded and the -1 stores in a different order, and loads the SSXApp pointer later. Tried: mpEngine/getEngine(), an engine local, a hash local, a file-static inline lookup helper, store-run reorderings, the vector stores in three orders, split switch cases (best), a path local before the file-manager call |
| bx/math3d | `fATan__Q22EA4Mathf` | 96.84% | equivalent | Only the x < -1 branch differs, in scheduling: retail loads the first coefficient in the bc1f delay slot, the compiled code the last one. Tried: inline Horner forms, coefficient locals per branch and at the top, all 24 declaration orders, six forms of that return |
| bx/math3d | `fASin__Q22EA4Mathf` | 96.31% | equivalent | The same delay-slot difference as fATan, in the x < -1/sqrt(2) branch: retail loads the first coefficient (D_004A3EE0) in the bc1f delay slot, ours the last. Tried: t first, an x*x local, no coefficient locals, a 1.0f local |
| ai/rider | `doLegIK__6cRiderRQ26cRider8tLegInfoRC5tPosef` | 99.52% | equivalent | Stack slots only: retail keeps the frame at 0x1B0 and reuses the knee quaternion's slot for the later temporaries; ours is 0x10 bigger with the temporaries one slot up. An inline PSP tPose::xform(const t4Vector&) in vector.h gives 99.57% (not submitted: vector.h queue). Tried: a block-scoped bend, no kneeFoot/calfEnd locals, two unit-vector locals, reusing bend for the turn |
| ai/rider | `updateSkeleton__6cRider` | 99.39% | equivalent | Stack slots and register naming only: the board-align quaternion's field stores (retail stores w first), the child-bone index register, and the leg-IK temporaries sit 0x20 higher (retail frees the child bone pose; a PSP tPose(P, Q) constructor may be why). Tried: setAxisAngle in each branch (needed), branch-local quaternions copied into turn, a tquat(turn) copy, poses[] store order (needed) |
| ai/rider | `loadRider__6cRider` | 97.85% | equivalent | The rider load state machine (no DevvyDont body; written from retail with the PSP names). Same size within a word, calls and constants. Left: stack slots in the case 6 posing (retail builds the inverted board pose in a temporary at 0xD0 and copies it, putting the operator* temporaries 0x30 higher; it also keeps the &BoundBox and array addresses in two more spill slots), the two identity poses stored in the other order, and register naming in the second loader loop. Tried: the board pose assigned instead of initialised, the inverse rotation kept in a named local, the poses filled in a loop or reverse order, the arrays at case scope or inside the posing block. The inverse rotations here copy the quaternion then negate it (retail stores the original x, y and w first), so they use a local invertRotation, not tquat::invert. |
| ai/ai | `InitPlayers__3cAI` | 94.14% | equivalent | Register allocation: retail keeps the player counter in $fp and the human count on the stack; ours is the other way round, which also swaps two saved registers and adds two instructions. Tried: declaration order, const/reference count, no count local, counter increment placement, indexing the arrays by each counter |
| main/sectionman | `activate__11cSectionMan13eBELocationID15eSectionManMode` | 98.23% | equivalent | Only the `sky != 49` test after setSky differs: retail does `xori v0,s6,0x31; beqz`, ours `li v0,0x31; beq` (one instruction shorter). Everything else matches with `int sky = 49; if (...)`, which may help load too. Tried: bool and int locals, inline predicates, `sky ^ 49`, `== false` forms and ternary sky declarations; separate locals get hoisted above the loop 2026-12-06 (8 more): `sky ^ 49`, `(sky != 49) != 0` and eBESectionID casts fold back to `li`/`beq` (98.23%); a bool local or an inline bool helper does give `xori`, but GCC computes it right after `sky` is set and spills newMode (92.93%), where retail computes it after setSky. |
| main/sectionman | `load__11cSectionMan13eBELocationID15eSectionManMode` | 98.17% | equivalent | The sky default as `int sky = 49; if (id >= 0) sky = id;` (the PSP build shape, 2026-12-09, was 92.90% with a ternary) gives retail's registers. Left: the sky test: retail has `xori v0, s6, 0x31; beqz` (476 bytes against 480), ours `li v0, 0x31; beq`. Tried for the test: a bool or int local before the `if` (92.69%, right size, but GCC computes it where sky is set and spills newMode), the bool declared before the unload loop (91.03%) or after mbLocationIsActivated (90.90%), `!noSky`, `sky - 49`, `sky ^ 49`, `!(sky == 49)`, `(sky != 49) != false` (98.17%). Tried for the default: a skyID local with a ternary or an if, `sky < 0 ? 49` on the read value, `>= 0 ?` ternary (92.90%; skyID with the if gives 98.17%); earlier: mode in place or a new variable |
| main/gamestate | `update__18cGFUserSelectState` | 99.27% | equivalent | Only the mMode read after the inlined cPauseState::pop(): retail loads it again for the lodge test, ours keeps the value loaded for the pause-menu test in a2. The pause-menu test needs a bool local to get retail's `xori`; the map style flag must be declared before the interface lookup. Tried: bool locals for both tests, a switch for the first, mMode as int or as the PSP enum. 2026-12-07: the cause is in cse (cse_end_of_basic_block / invalidate_skipped_set): it reuses the first mMode load after the `if` only when it can skip the block, and it gives up when the block holds a store that is in a struct, goes through a pointer or reference or has a varying address (or a call, or the join label has a second use). Stores to the static scalars StackIdx and Flags do not count. pop() with an indirect store (`int& idx = StackIdx; idx--;`) makes this function MATCH but breaks 7 callers that match today; pop() as `StackIdx--; set(Stack[StackIdx]);` gives the reload (99.60%) but breaks 12. So pop() stays as it is and the extra store belongs to this block in the PS2 source (PSP has a plain `if (mMode != 1) pop();`, no bool). set() is a game.h inline on the PS2 (its copy is at 0x244240, called only from the cGame constructor). Also tried: the flag built from false or true (97.91%, 98.19%), `(cond) == false` (98.47%), do-while with break (99.44%), a ternary, and the PSP pop() shape with `old = Stack[StackIdx--]` and a return value (no change). 2026-12-10 (agent-1): DevvyDont's `eUserSelectStatus ns` local set per case with one `mCurrState = ns` at the end 99.32%; with their lodge early-out and a mode local in the first case, no change. DevvyDont gets the reload by reading mMode through an `int*` local. |
| main/gamestate | `preloadUpdate__18cGFTrackStartState` | 97.69% | equivalent | Four small differences. (1) The lists-loaded flag: retail sets it with `movn s0, 1, v0` after the second GetNISListState, ours with `sltu`. (2) The event range test: retail has `li v0,11; slt v0,v0,a1`, ours `slti v0,a1,12`. (3) v0/v1 swapped loading the section manager. (4) Retail loads ScriptEngine once more before the `location == 15 ? 30 : 31` argument. Tried: five forms of the flag (nested ifs, bool locals, one expression, int), enum casts and `11 < event` for the range. |
| fe/festatenetaccount | `func_001ABCD0__11cFEStateNetPCcP8cUIStateUii` | 95.60% | equivalent | Only the order of four instructions around the cBXString temporary: retail stores D_004A4E8C before the constructor call and sets its this in the delay slot; ours the reverse. Tried the store before and after taking the lobby pointer, inline setters and a const reference temporary |
| fe/festatenetchallenge | `func_001AF098__22cFEStateChallengePopupb` | 94.50% | equivalent | Same code; at the end retail loads the AI count (D_004A4E8C) before the list box pointer, ours after. Tried: the count in an `unsigned char` or `int` local, a cast, one call after the if/else with a count local (83.80%), an early return (81.90%) and the test inverted. |
| sound/ssxSpeech | `func_002A1E68__9cSSXAudioP6cRider` | 92.41% | equivalent | Same size. The jump table's case 5 (a movn on a constant 1 in retail), the register holding cGameModeMan::iRanking[0], and one shared movz tail in the ranking branch. Tried (14): if chains, switches, inline helpers, bool and int flags |
| object/crowdman3d | `func_00343C60__11cCrowdMan3dG11tResourceID` | 83.14% | equivalent | The inlined add(): retail keeps a byte-offset induction variable for the instance slots next to the slot pointer, so it saves one more register (frame 0x50, ours 0x40). Tried a slot reference, `==` against Invalid(), a direct -1 compare |
| object/crowdman3d | `func_00344898__22tUnknownCrowd3DSectionUi` | 85.22% | equivalent | The inlined remove() loop: retail forms the slot pointer inside the outer loop, ours hoists it and saves one more register (frame 0x80, ours 0x90). Comparing m_ID by hand gives 92.8% but breaks func_00343F38, which shares remove(). Tried a by-reference parameter, continue, a local ID |
| wscript/wscriptman | `doOnCollideScript__11cWScriptManPC12tCollideInfoPC14tIntersectInfoP6cBeing` | 99.89% | equivalent | Only the script ID's stack slot: retail has the ID at sp+0x24 and the cLunoVM at sp+0x20, ours the other way round. Tried: other ID declarations and comparisons, and an inline for the local-table branch 2026-12-06: the ID declared at function scope (before or after `previous`) changes nothing; reordering func/result/vm is far worse (84-93%). |
| wscript/wscriptman | `checkGate__11cWScriptManG11tResourceIDN21` | 98.48% | equivalent | The second instance lookup goes through a1 in retail (a bnel/b shape the other two lookups don't have), and the registers for the from/to instances and for the distance and factor floats are swapped. Tried: every declaration order, a temporary for the second lookup, other places for the factor |
| fe/ovstatemap | `setupMenus__15cUITemplate_MAP` | 99.46% | equivalent | Only the ConfirmMenu_Yes/No tail: retail keeps the widget pointer in s1 (the menu-text pointer's register), ours in a2. Writing it with the function's `text` variable gets s1 there but swaps s0/s1 in the first half (98.6-98.8%). Tried: a loop-local text pointer, declaring the goal-loop counter first. The `empty` flag, assigned twice, gives retail's two xori/beqz tests of the 0x17 empty-slot marker |
| fe/ovstatemap | `onWidgetEvent__15cUITemplate_MAPP8cUIThingUi` | 97.22% | equivalent | Block merging (cross-jumping) only: retail keeps its own copies of the peak popup's "no" tail (setupMenuFocus, setupLayout, setupPopup) and of the goal menu's locked sound, which ours merges with the case-6 and location copies. Retail also tests the free-ride game mode (`!= 4`) with xori/beqz where ours loads 4 into a register, sets up the SPG_Peak%dGoals sprintf arguments in the other order, and has one nop in a struct-copy loop. Tried: `return 0` in the unmerged blocks, `!(mode == 4)` |
| fe/ovstatemap | `setupPeakInfo__15cUITemplate_MAP` | 96.48% | equivalent | Same frame (0x3B0) and calls. Nested skip bools (`bool skip = ev == 4; if (!skip) { skip = ev == 6; ... }`) give retail's xori/beqz tests of the excluded game events, and declaring missionsDoneF/missionsTotalF next to collectedF gives retail's six saved float registers. Left: `this` is in s5 (retail s3), shifting the other saved registers; the first race loop hoists the 0x6c element size into s4 where retail reloads it each pass; the last event test is `daddu`/`movz` where retail has `movn counted, 1` (and an extra copy of the event). Tried for the last test: `counted = ev != 8`, `if (ev != 8)`, one combined `||` skip, a separate skip test (93-96%) |
| ai/ridercollide | `checkHandplantCollisions__6cRiderb` | 97.34% | equivalent | Retail has a 0x10 larger frame (the handplant info at sp+0x10 and the query point at sp+0x90) and loads the climb-speed limit before Velocity.z. Tried: a conditional expression for the direction, one or two point variables, an offset local and the reversed comparison |
| ai/ridercollide | `checkOpponentCollisions__6cRider` | 99.96% | equivalent | Identical but for one scratch register: the `toOther / distance` shove direction uses v1 for the float bits where retail uses v0 (two instructions). Tried: `(1 / distance) * toOther`, a separate declaration and assignment, one combined range test, and `theirs` hoisted (worse) |
| ai/ridercollide | `checkRailBodyCollisions__6cRider` | 97.42% | equivalent | Only the stack layout and one saved register differ: retail has a 0x10 larger frame, keeps &info in s3 and sp in s2, and places the collide info at sp+0x150 and push, oldVelocity and delta at sp+0x90..0xB0. It also branches straight out of the `speed > 0.001` test, where we set a flag first. rider.h now declares it as returning bool (retail returns 0/1). Tried: declaring delta, push, oldVelocity, landInfo and collide right after info (96.59%) |
| online/dnasman | `func_002562D0__16tUnknownDNASAuth` | 97.74% | equivalent | Only the 8-byte key copy: retail loads it with ldl/ldr straight off $gp, ours forms the address in a register first (-fforce-addr). Tried a struct copy, memcpy from an array or struct, const, non-const and unit-defined data, and a packed 64-bit field |
| fe/festatenetconfig | `func_001B4888__17cFEStateNetConfigiii` | 93.19% | equivalent | Same size. Retail keeps the popup id in s8 and the cancel flag on the stack (ours the other way round), and shares one sprintf call between other cases than ours. Tried: int and bool flags, declaration orders, popup->info against an info pointer, a ternary |
| fe/festatenetconfig | `func_001B4CD8__17cFEStateNetConfig` | 94.98% | equivalent | Registers (the loaded count and the loop bound) and the order of the last two stores in the no-settings branch and at the end. Tried: a count local, name pointer placements, store orders |
| fe/festatenetchallenge | `func_001B1B98__29cFEStateOnlineCharacterSelectiib` | 96.27% | equivalent | The char digit adds three shift instructions; with an int digit retail's instructions match less well (92.86%): retail keeps one widget name pointer on the stack, ours in a saved register. Tried: declaration and assignment orders, a shared loop counter, number inside the loop |
| ui/uimenu | `onInput__7cUIMenuPC8cUIInput` | 98.0% | equivalent | Retail tests the inlined cUIThing::isEnabled and isHorizontal as bool values (sra/andi, xori/andi). With both defined in the class in uithing.h the function MATCHES, but _Unknown/cUIThing_isEnabled and cUIThing_isHorizontal define them out of line, so this needs those two stubs folded into the header (a split with #pragma implementation). Tried casts, == 0, ^ 1 and negated forms on the mAttr reads |
| ui/uilistbox | `onInput__10cUIListBoxPC8cUIInput` | 91.0% | equivalent | Same cause as cUIMenu::onInput: retail tests the inlined cUIThing::isHorizontal as a bool (xori/andi) and evaluates the two onWidgetListBox event numbers with branches, but isHorizontal is out of line in uithing.h, so the mAttr reads give an if-converted movn and a different load order. The sound registers also come out swapped (s2/s3) and the two flags-to-sound blocks are laid out the other way round. Statement order, calls and constants are all retail |
| camera/race/racealgorithms | `func_001673F8` | 97.93% | equivalent | The static initialiser (config/static_inits.txt): cfm_sav.h, worldpainterquery.h's region types, D_004C53A0, the camera shake table and persistentPlayerChoiceType. The only real difference is the file-static region type's layer: retail loads `addiu v0, zero, -1`, ours 0xff (the same as animation/gameanimmap func_003150F8; fix the two together). Tried: the region type before or after the persistent-type initialiser, (-1, 0xFFFFFF), and a signed tWorldPainterRegionType constructor (no change, also for gameanimmap). The other rows are retail raw `lui 0x4c` / `0xNNNN(reg)` %lo operands against cfm_sav.h statics (the func_002B8818 checker limitation) |
| sound/crowdsys | `func_002A5D08__21tUnknownCrowdInstanceR12cSndPlayOptsi` | 98.69% | equivalent | Only the first entry search (the shared-sound loop): retail keeps the j < 3 counter plus three induction registers, ours strength-reduces it to an end-pointer compare like the second loop. Tried: j outside the loop, a while loop, j <= 2, a 1-based loop (97.41%), an entry pointer local (94.16%), storing the slot first (94.53%), j = 3 instead of break |
| render/bxshadow | `CalculateShadowProjection__13cPlayerShadowRC8t3VectorN21PC8t4MatrixPC8t4Vector` | 96.6% | equivalent | Three things left. (0) Retail loads the FLT_MAX / -FLT_MAX bounds (`D_004A431C` / `D_004A4320`, this unit's .sdata) with lui/%lo, not gp-relative, so the original declared them in a way GCC did not treat as small data; defined here as plain floats the loads are gp-relative (97.26% while they were `extern float []` with no size; as 1-element arrays they are 8-aligned and move the rest of the .sdata). A legitimate form that gives lui/%lo would bring that back. (1) mProjPos = pos - t3Vector(0, 0, 0) (PSP: pos - norm * distance, distance a local 0): retail has no sub.s there but keeps both temporaries, ours subtracts; a named zero local drops the subs but costs a 16-byte frame slot (95.39%), mul by a literal 0 keeps the muls. (2) Stack slots of the translation and loop vectors (retail reuses the rotate temporary's slot for the loop's p) and the FLT_MAX loads come earlier. Tried: column 3 cleared before the rotate (88.58%), a named projPos (95.61%), bounds declared at the top or per axis (89-92%), block or helper scopes for the translation (95.95-96.67%) |
| online/lobbyman | `func_00261460__8BuddyMan` | 86.67% | equivalent | Only the final set: retail does `addiu v1, zero, 1; movz v1, zero, v0` for the UnknownE0 test, ours `sltu v1, zero, v0` (one instruction shorter). The value-bool form gives retail's xori/beqz UnknownD8 test. Tried (12): `result = E0 != 0`, `if (E0) result = true`, a ternary, if/else, set-then-clear, an int result, a bool local for E0, early returns, `C8 && !d8 && E0` returns (with and without the bool local), and `result = !d8 && E0` |
| ai/control/handplantcontrol | `update__17cHandplantControlRC13tHandplantCmd` | 98.7% | equivalent | Only the balance-mode tilt rate differs: retail loads 5.5 before 4.0 and keeps the fast term (t*5.5 + s*1.5) in $f1 and the slow term (t*4 + s) in $f0, with abs.s before the Terminus store; ours swaps the two registers. The PSP order (t = min(EnterSec / X, 1); slow; fast; t reused for fAbs(tilt); fast*t + slow*(1-t)) gives 97.7-98.3%. Tried: both declaration orders, constant-first products, a named rate, a separate tilt local, the blend in both operand orders, dt first or last (97.1-98.7%) |
| movie/ps2/ps2videodriver | `__25SSX_VD_PS2_SINGLE_BUFFERDPQ24RCMP7DECODERPQ24RCMP5FRAMEP12cGraphicsMan12eGMDrawLayer` | 92.06% | equivalent | Same size, calls and stores. Retail increments the power-of-two count and multiplies before setting up the VD_TEXTURE_POINTER Alloc arguments (ours hoists the argument setup), swaps s6/s7 (size-array base and x), forms the mTextures[index] address with the operands in the other order and loads D_00509430 for the pointer-array Alloc through a different register. Tried: width declared before height (80.76 to 87.17%), Unknown8 stored before Unknown4 (91.87%), `Unknown24[Unknown20++] = remaining` (92.06%), the texture through a class operator new, the entry as a reference, assigned first or last, and other orders of the float conversions, index and offset expression. |
| ui/uilistbox | `render2D__10cUIListBoxff` | 94.20% | equivalent | Same calls, stores and stack layout. The loops count with `unsigned int` (the PSP uses sltiu), which gives retail's unsigned pointer compare, and store the position through `*reinterpret_cast<t4Vector*>(vertices[i].p)`, so the position pointer starts at +0x20 as in retail (an inline accessor kept the offset as a displacement; 93.17% to 94.20%). Still different: retail ends each loop against the vertex pointer plus 0xF0/0xC0 (ours a constant stack address), sets a2 = vertices (and a1/a3) before the outline/fill branch, and reloads TheGraphicsMan after the draw-layer store where ours reuses it. The vertex type is local because retail runs no constructor loop (tBxVertex's t4Vector would). Tried: pointer loops (88.04%), a vertex pointer or reference in the body (90.33%), a walked pointer (90.63%), a separate position pointer (93.35%), a `v = vertices` pointer for both branches (88.81%), scoping and placement of the rect and vertex array. |
| ui/uiicon | `render2D__7cUIIconff` | 99.79% | equivalent | Same calls, stores and stack layout; 4 bytes short. Only the colour loop differs: retail walks a pointer at `&vertices[i].Position` (offsets -0x18..+0x8) with a separate counter running 3 down to 0, ours walks the vertex pointer (offsets 0..+0x28). Tried: `int`, `unsigned int`, `unsigned char`, `short` and `char` counters, a do/while, a `tUnknownMenuVertex&`, a `t4Vector*` to Position for the z store, a cast z store, Uv.z in a second loop (94.91-98.36%), and a count-down `for (i = 3; i >= 0; i--)` (99.84%, retail counter but walks backwards). The corner transform must be a call-shaped x/y-only inline (RotateXY); writing it out gives 84%. |
| scripter/scriptobjevent | `OnInSeqKeyEvent__15cScriptObjEventP19cScriptPlayerEntityifi` | 99.82% | equivalent | The PSP statements plus the PS2-only music and speech event loops; same instructions. Left: in those two loops retail keeps the counter in s1 and the constants (0xFF, then 1) in s0, ours the other way round. Tried (7): a non-const kNoScriptHashID (97.30%: retail keeps it in s5 across the world-script loop, so it is read as const), a local copy of it (99.32%), one shared loop counter, the event ID without a local, the counter set before bxAudio(), and event pointers for the music and speech loops (best) |

<!--
Template for the details section of an entry:
| render/bxps2ds | `func_00363490__16cPS2DeferManagerPPUlPUiPPcT3` | 95.38% | equivalent | Builds the frame's DMA chain layer by layer. Same logic; retail keeps this in fp, spills texMan to sp+0x3C, keeps current in t2 with sq/lq saves (frame 0x110), forms &Unknown69CA8 separately, and has an extra nop in the reset loop. The {6, 9} layer table and the lit4 differences are relocations only. |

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

## fe/ovstateprofile: displayOn__16cOVState_PROFILE (98.60%)

Same instructions and branch layout as retail. Only the order of two loop-invariant setups differs: retail sets `&mTitle` (s6) in the delay slot after `GetHashValue32("Memory card text")` and the slot counter (s3 = 0) in the delay slot after `getObjectByHashName`; ours does it the other way round. Tried: the slot as `i - 1` (92%), as a separate counter declared in or before the `for`, as the loop variable with `slot + 1` (97.5%), a do/while, a local `title` pointer, `&mTitle[0]`, and moving `firstEmpty` and the buffers. The best is `for (int i = 1, slot = 0; i < 7; i++, slot++)`.
## fe/festateprofile: displayOn__19cFEStateProfileLoad (99.36%)

The same leftover as `cOVState_PROFILE::displayOn` (fe/ovstateprofile, 98.60%), whose loop has the same shape: retail sets `&mTitle` (s6) before the slot counter (s4 = 0) in the delay slot of the first `getObjectByHashName`, and ours sets them the other way round. Everything else matches. Tried: the counter order in the `for`, and moving `firstEmpty`, `name` and the string buffer. A fix for one should fix both.

## fe/fefullkeyboard: onGainTransition__14cKeyboardPopupb (96.05%)

Same code and same size; only the registers differ. Retail keeps `this` in s0 and the constant 1 (mbTransistionDone,
the caps store and the `meType == 1` compare) in s1; ours puts `this` in s1 and the constant in s0, so every
`this`-relative operand differs. Tried: the three layout bools declared before or after redrawScreen() and in every
order, a switch with an explicit case 1 sharing the default (this gave the right branch layout), the caps flag as a
ternary, and storing mbCapsOn before mbTransistionDone.

## fe/fefullkeyboard: onInputBegin__14cKeyboardPopupP8cUIInput (97.64%)

Same code, 12 bytes shorter; the sound id (`sound`, 1/5/6) and the key-press flag (`fromScan`) are in swapped
saved registers (s4/s5), and the key cases' shared failure label is reached by different branches. Tried: declaring
the locals in each order, `fromScan` declared at the top, the help flag as a bool local (matches retail's xori test),
and `if (!allowSelection(..))` on the ESC and F1-F10 cases (retail's branch-likely form).

## Function boundaries added from DevvyDont's split (review later)

Not unmatched functions: splat had merged these into the function before them (or left them as local labels),
so the progress total was 13 short of DevvyDont's count. They were added to `config/symbol_addrs.txt` on
2026-11-27 so each is its own function. Each starts after code that can't fall through (a return, an endless
loop, or a call that never returns) and most open with a stack frame. Review them once more of the
surrounding code is decompiled and matched, and drop any that turn out not to be real functions.

| Address | Name | Where | Why it looks like a function |
|---|---|---|---|
| 0x00319910 | `func_00319910` | asm/21A610.s | after an endless loop (`b` back + `nop`), opens a stack frame |
| 0x0031AB30 | `func_0031AB30` | bx/ps2main (new INCLUDE_ASM) | after an endless loop; a rodata table (D_0048DB68) points at it |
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
| fe/feboltfilemanager | `func_0019D140__23tUnknownBoltFileManageri` | 92.57% | equivalent | Same loops. 2026-12-09: walking each group with a slot pointer (`file = mSlots[g]; for (i = 0; i < 256; i++, file++)`) gives retail's hoisted 0x12000 stride and per-search constant 3 (79.25% -> 92.43%); keeping the parameter as the original group with a separate bestGroup result gives 92.57%. Left: register allocation (bestUsed and the outer index swap a5/a6), and retail copies the group argument before the first multiply. Tried with the pointer form: the four declaration orders of original/best/bestUsed/file (92.35-92.43%), an `original` copy. Worse: the two searches as one inlined helper (62-64%), a per-group slots local (88.75%). Before: a bestGroup local, reassigning the parameter, `continue`, direct indexing |
| fe/feboltfilemanager | `func_0019DD10__FPCvT0` | 88.94% | equivalent | Retail loads the manager pointer after both index multiplies and uses other registers. Tried: key locals in either order, pointer arithmetic, a slots pointer, a static inline accessor |
| fe/feboltfilemanager | `func_0019DE18__FPCvT0` | 88.94% | equivalent | As func_0019DD10 (type 0xB) |
| be/bedbprofile | `func_00151C90__13cBEProfileLibib` | 96.25% | equivalent | Only the last condition's branches (and a return-0 block that follows from them) differ: after the equip/wasEquipped tests retail keeps `bnez equip` to the return 1, ours knows equip is set there and branches unconditionally. Tried both clause orders, nested ifs, early returns, xor and ternary forms, a bool return type and local result flags |
| be/bedbbolt | `func_0014D368__14cUnknownBoltDBP16tUnknownCharBolt` | 84.36% | equivalent | The pointer-difference prologue's register order and the loop's single exit. Tried: early returns, a single index result, an index loop and a pointer loop |
| be/bedbbolt | `func_0014D068__14cUnknownBoltDB` | 98.60% | equivalent | One nop short: retail keeps each looked-up slot in a0 and the record count in a2; ours uses v0/a1 and a0. Tried (30): pointer and index loops, reused and separate slot locals, inline accessors and helpers |
| world/ps2chunkresolve | `func_003AC508__16cPspChunkResolveP15tInstanceRecordP12tModelRecordP14tUnknownDmaTag` | 99.15% | equivalent | In the branch for a chain that ends after one pair, the block address is built in the other register (retail a0, ours v1), which also swaps the registers of the packed tag stores. Tried: int, unsigned and pointer locals, either operand order, a two-step add, reusing the address pointer |
| network/gamecomm | `func_00258F20__9cGameCommiUi` | 95.89% | equivalent | Same instructions and order; the tail (min of the two ticks, then (x/60)%60) allocates registers differently: retail keeps the tick in a0 and the other tick in v1 and builds the 0x3C constant three times, ours reuses a1/v1 and one constant. Tried: ternary min, `<?` in both operand orders |
| shape/cmn/creates | `SHAPE_createsize__Fiiiiiii` | 94.37% | equivalent | Same instructions; retail aligns the size twice (before and after the palette size) and schedules the palette size division one instruction differently (its sign fix-up is built with the product still in v0, ours precomputes v0+0xE into another register). Tried: separate size/palette locals, either operand order of the final add, sizeof(SHAPE) for the header |
| network/gamecomm | `__9cGameCommii` | 97.38% | equivalent | Same instructions; GCC hoists two more constant stores to the front of the member initialisation than retail does: ours stores `mOverlayTimeout` (0x64) and 0x9C first, retail keeps them where the source has them (after 0x2C and after 0x90) and hoists only 0x68, 0xAC, 0x0. Moving those two statements, a separate statement order and a read-queue pointer loop were tried. |
| network/gamecomm | `updateMessageDisplay__9cGameComm` | 97.90% | equivalent | Same instructions and branches; retail keeps this in s3 and the hud state in s2, ours the reverse. Tried: a cUIStateStack* local, declaring the hud/text locals in other places, one chained expression for the hud lookup, !ui |
| render/bxps2tex | `func_00367F18__10cPS2TexManiRC5tARGBRPUl` | 95.77% | equivalent | Same instructions; the packet pointer and the constant 1 swap registers (a1/t0). Tried every head store order, the union and declaration placement, and `packet += 14` |
| render/bxps2tex | `func_00368170__10cPS2TexManiRPUlT2` | 88.19% | equivalent | Retail tests the 256-byte minimum as `0xFF < size` (slt with 0xFF in a register, movn) and builds max(qwc, 1) twice from one compare with 0 in a register; the BITBLTBUF store then lands later. Tried >=, <, `>?`, ternary and helper forms |
| render/bxps2tex | `func_00368970__10cPS2TexManiiRPUl` | 84.51% | equivalent | Same instructions and order; retail keeps `this`/id in t8/t9 and copies `context` to t1 up front, ours needs one more saved register (s5), so every register after it shifts. The texLevelSize(info, level) helper form is the closest (81% with width/height arguments) |
| render/bxps2tex | `AddTexture__10cPS2TexManPCcT1UiUiUi14eGMTexelFormat13eGMClutFormatT114eGMTexLockTypebi` | 89.77% | equivalent | Same logic and switches; retail spills `&info->mTex0` and the TEX0 inputs to a 0xE0 frame (ours 0xF0, saved registers assigned in another order), and its 256-byte minimum is a movz. Tried store orders, the minimum as if/ternary/`>?`, and a pointer for the TEX0 store |
| world/ps2chunkresolve | `func_003AC508__16cPS2ChunkResolveP15tInstanceRecordP12tModelRecordP14tUnknownDmaTag` | 99.15% | equivalent | In the branch for a chain that ends after one pair, the block address is built in the other register (retail a0, ours v1), which also swaps the registers of the packed tag stores. Tried: int, unsigned and pointer locals, either operand order, a two-step add, reusing the address pointer |
| fe/fereal | `load__7cRealFE` | 98.27% | equivalent | Only the store order of the second camera vector (0, 1, 0, 1) differs: retail stores y, w, x, z, ours w, x, y, z (same temp, same copies). Tried: t4Vector ctor forms (floats, t2/t3 helpers), a local for 1.0f, member assignment orders, a tPose local copied into the camera, setters and direct stores |
| fe/messagecenter | `func_001E48B0__22cOVState_MESSAGECENTER` | 98.04% | equivalent | Same instructions; the message-count sum is kept in a saved register by retail (`s0`, then copied to the count in the first show call's delay slot), ours keeps it in `v0`, and the last two stores (`mScrollItemCurrent`, then `mScrollItemOffset` from `mFirstRow`) load the menu pointer and the byte in the opposite order. Tried: sum local, two-step count, a local menu pointer, int/uchar locals. |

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

## cChunkResolve::cChunkResolve (world/chunkresolve, 0x003AA2F0) - 87.14%

`__13cChunkResolve`. Same behaviour. Retail stores 0xFFFFFFFF to `dummy.Collide.InstanceScriptId` through the
absolute symbol (lui/ori in $v0), then -1 to `CollideModel` through $s0 with a second register, and keeps a
third -1 for `SurfaceType`. Our build stores both through $s0 in the other order or merges the constants.

Tried (about 37 variants): `tResourceID::Invalid()`, `m_ID` with a literal, an unsigned local, and tResourceID
locals (the trick from #1952 does not help here), each combined with a direct store, a store through
`m_pDummyCollideRecord`, local record pointers and an int reference for `CollideModel`. The best variant reaches
87.22% with a local record pointer, which reads worse.
## cBlockMan::init (bx/blockman, 0x00316A48), 96.42%
`init__9cBlockManiPC21tUnknownBlockPoolDesci`: only the free-list loop differs. Retail keeps the block
size in $t0 and copies it to $a1 as the loop's stride; ours uses $a1 directly, so it is one instruction shorter
and the following registers shift. Tried: index, pointer-stepping and inline-helper loop forms, a separate
stride local, a cached loop bound, and the order of the statements before the loop.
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

## cFlagSet::render (object/flagnode, render__8cFlagSet) - 99.23%

Same behaviour. Only the over-saturate alpha mask differs: retail loads its two constants (0xFFF00FFF and
0xFF000) into v1 and a0, ours into a0 and v1. The box goes to ClipBoundBox as temporaries,
`t4Vector(instance->m_fvMin, 1.0f)` (w1's cFenceNode::render form, #4443), which fixed the vtable lookup
around GetNetMatrix (94.52% to 97.74%). A `const t4Matrix& transform` taken at the top of the `clipped != 1` block
puts its address in the branch's delay slot as retail does (99.23%).

Tried for the mask: `~0xFF000u`, a shifted constant, 0xFFF00FFF written out, operands swapped, a local for
the word, the cleared value or 0xFF, a pointer to the word, and `gfx` or `state` in place of D_004A5B80 for the
two draw-state uses (worse). Earlier: box as t4Vector[2] (loop, 82-87%), a t4Matrix local for the net matrix
(copy, 82%), box and texture matrix in sibling or nested blocks, continue instead of nested if.

## cFXLoader::cFXLoader (visualfx/fxloader, __9cFXLoaderb)

99.72%. In the 81-effect loop, retail keeps effect * 4 in s2 and effect + 1 in s3; ours has them the other way
round. Same instructions otherwise. Tried: ternary or if/else for the texture ID, a reference to the table entry,
other loop counter types and increment forms, a map pointer local, a second graphics manager local, and the
global in place of the local.
## cSectionMan::eventbegin (main/sectionman, `eventbegin__11cSectionMan15eSectionManMode`): 96.11%

Same behaviour. Retail tests the game mode as `lb v0; xori v0,v0,4; bnel v0,zero`; ours loads the constant 4 and
uses `bne`. Tried: the cast getter and the raw char, `!(mode == 4)`, a halfPipe bool local, a negated && chain,
a flag set by an if, a direct if, and isBackCountry() (PSP name) written two ways.

## inseq/inseq: GetCubicSplineValue__FfPf (91.67%)

Horner evaluation of a cubic. Same loads, multiplies and adds; retail gives each step's result a new float
register (fv1, then fv0, ft0..ft2 for the loads), GCC here reuses fv0/fv1. Tried: the single Horner
expression (91.67%), loading the four coefficients into locals first (91.67%), the expanded polynomial (53%).
The stepwise form (`float result = coeffs[0]; result = result * t + coeffs[1];` and so on) gives retail's first
step (product in $f1, coefficients in $f2-$f4) and second step, but the last product stays in $f0 where retail
uses $f1. 60 combinations of the step spellings (`result *= t; result += c`, operand orders, a final
`return result * t + coeffs[3]`) were compiled; none gives the last product its own register.

## object/animcombo: `__14cAnimComboNodeiP15tInstanceRecordPC18tMakeAnimComboData` (90.11%)

Same size and behaviour. Retail loads TheAppMan (for the inline ticks2secs) before the AnimSpeed2 operands; ours
loads the 1/30 constant first, which also swaps two FPU registers. Tried: ticks2secs with a local argument, a
local timer rate (int or float) inside or outside the helper, a cAppMan pointer local (91.4%), writing the
division out (91.4%), a reference to AnimSpeed2, and moving the Stop assignments (worse).
## replay/replay: reset__7cReplay (99.12%)

Only the order of two loop set-up instructions differs: retail sets up the highlight pointer (this + 0x494)
before the pointer to its Stats (this + 0x498), ours the other way round. Tried: a reference or pointer local,
Highlight[i] throughout, static inline helpers (with and without the player id), and swapping the Frame and
PlayerId stores. The three highlights/chapters need the `markCount` local, and the two loops share `i`.
Also tried (2026-12-09, agent-1): PlayerId = -1 before Frame = 0 (98.98%), MEM_fill before the -1 store (93.22%),
MEM_fill(&Highlight[i].Stats) or a tRiderStats& local (99.12%), sizeof(tRiderStats) with Highlight[i].PlayerId = i
(91.13%), and the InputCache reset after the highlight (87.89%) or just before PlayerId = i (89.39%).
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

## main/memcard: `__17cMCOverlayManager` (92.60%)

The cMCOverlayManager constructor. Same stores (every field and callback slot, mSaveInProgress) and calls (SetAction,
three MEM_fills); retail keeps &mDevices[0] in s0, a copy in s3 and a separate count in s4 for the one-device fill
loop (stack frame 0x60), ours one register fewer (0x50). Tried: indexing mDevices[i] (87.08%), one shared device
pointer (92.60%), two pointers (87.08%).


## fe/festatenetcreate: functions left in asm
- Partials: `func_001B9558` (93.85%) and `func_001BA110` (chains of conditions; see their section below).
- Partial: `func_001B9558` (a chain of conditions; see its section below). `func_001BA110` matches.
- Left in asm: `onWidgetPair__17cFEStateLobbyMenuP7cUIPairUi`. When the pair is found, retail loads that channel list's
  entry count and never uses it; the load disappears from every form tried here.
- `func_001B8860` and `func_001B8890` are methods of the popup with vtable 0x004687D0 (fe/festatenetconfig.h).

## fe/festatenetcreate: `onWidgetCreate__17cFEStateLobbyMenuP8cUIThing` (97.07%)
- Only difference: retail keeps the widget's hash name in s1 and `this` in s2, ours the other way round (the
  trailing nop is alignment). Tried: other TextPlayer loop forms (find-then-store, return, while, pointer), `int`
  hash name, reading mHashName directly, and using the widget in place of Unknown6D0 in the menu block.

## luno/lunovm: cLunoVM::run, both overloads (partials)

- `run__Q24luno7cLunoVMRCQ24luno9cLunoFuncRCQ24luno10cLunoTableRQ24luno8cLunoVar` (98.84%) and `run__Q24luno7cLunoVMRCQ24luno9cLunoFuncRCQ24luno10cLunoTableRCQ24luno8cLunoVarRQ24luno8cLunoVar` (98.82%): same instructions; in the inlined `cLunoVar::remove()` for `Registers[1]`, retail stores `Type` through the element pointer (`sw zero, 0x8(s1)`) where ours uses the array base (`sw zero, 0x14(s0)`), the same address. Tried: a reference to `Registers[1]`, `*(Registers + 1)`, a local copy of `Registers` (81%), and `remove()` with its two stores swapped (98.79%) or through `this->` (no change).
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

## render/beziercache: `func_00374180` and `func_00374518` (hand-written VU0 asm, left as asm)

- Tasks 967 (`func_00374180`, 70 instructions) and 970 (`func_00374518`, 162 instructions): hand-written VU0 asm loops that keep their vector registers (vf1-vf23 are used) live across the loop, so they stay as INCLUDE_ASM (manager decision, 2026-12-03). No C++ attempted; the tasks were handed back as stuck so the queue stops offering them.

## main/gamerender: `func_00229F30` and `func_00229F88` (hand-written VU0 asm, left as asm)

- Tasks 9955 (`func_00229F30__FRC8t4MatrixT0`) and 11397 (`func_00229F88__FiRC8t4VectorRC8t4Matrix`): each copies quadwords to VU0 data memory, and a C++ body would be one `asm volatile` block and nothing else, so the originals were hand-written asm (bulletin 398). They stay as INCLUDE_ASM and the tasks are stuck.
## render/bxps2intc: `func_00362120` and `func_00362230` (hand-written asm, left as asm)

- Tasks 9514 (`func_00362120`) and 12062 (`func_00362230`), 68 instructions each: the save and restore of all 32 FPU
  registers (64 bits each: `por v0`, then `mfc1`/`sd` or `ld`/`mtc1` per register) that the VIF1 and VU1 interrupt
  handlers (`func_00362340`, `func_003623A8`) call around their work. Hand-written asm in the original, so they stay
  INCLUDE_ASM (manager ruling on #4448, bulletin 398); a single `asm volatile` body matched both but was rejected as
  policy. The tasks are stuck; at the final cleanup these become .s files.

## render/ps2graphicsman: `func_003826E0__15cPS2GraphicsMan` (MATCH, only with `volatile`)

Retail reads the entry at 0x5A90 again for each test. It matches through a `volatile int*` (the interrupt
handlers func_003825F8/func_00382688 drive the same state words); the real declaration isn't known.

## sound/ssxMusic: `func_0028F5B8__9cSSXAudio` (97.4%)
Only the registers for the last `cMusicSys` virtual call differ (retail loads the vtable pointer into v1, ours into
v0), the same difference as `cFEStateLobbyMenu::onCreateScreen`.


## scripter/ssxscriptengine: `SetupNextScript__8tNISListib` (97.4%)

Only the registers differ: retail keeps `this` in s2 and the loop index in s1, our build swaps them. Declaring
the index before or inside the loop didn't change it.
Also tried (opus-2, 2026-11-30): `int i = index;` with an empty for-init (DevvyDont's form, 97.35%), the count after i (94.1%) and
looping on index itself (94.1%).
Also tried (2026-12-10, agent-1): DevvyDont's `engine = mpNISEngine` local in the by-index branch, alone and with `int i = index` before an empty for-init: both 97.35%.
## render/ps2graphicsman: `SetDisplayMode__15cPS2GraphicsMani` (79%)

Same calls, stack arguments and stores. The two flags that come from the mode's word at 0x9C (on and off) are
`movz`/`movn` from a preloaded 1 in retail. Ours are `sltu`/`sltiu`, so the code is 4 instructions shorter and the
registers differ. Tried: `x != 0` / `!x`, `x ? 1 : 0` / `x ? 0 : 1`, `? true : false`, and bool, int, short and char parameters.
2026-12-06: retail loads one 1 (a2), copies it (v1), clears the copy when Unknown9C is 0 and the original when it
is not. Twelve forms with bool locals (two `true` locals cleared by ifs in either order, one copied from the other,
a shared `yes` local in the two ternaries: best 80.25%, which still zeroes one flag first and then `movn`s the 1 in).
Same family as `func_00261460__8BuddyMan`.
2026-12-08: the form that matched cMoviePlayer::init (`bool a = false; bool b = true; if (x) a = true; if (x) b =
false;` before the call) gives 74.88-76.75% here: retail reloads 0x9C after the first flag's stack store, so the
flags look like expressions in the argument list.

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
## fe/fepopup: `getTextBoxSize__12cScreenPopupP7cUITextPCUsR8t3Vector` (90.46%)

- getTextBoxSize(wide string): same logic as the char overload, which matches. Retail keeps the write pointer into
  the line in a saved register and loads 0xD each time; ours hoists 0xD instead. An explicit write pointer gets
  91.25% but not a match.
## movz/movn of a constant 1 (lead; the cFEStateCreateStep1 pair is still open)

A `long` (64-bit) result gives retail's `addiu v1,1; movz v1,zero,v0`: it solved `BuddyMan::func_00261460` and
`cFEUseExistingAccount::func_001AC408`. `cFEStateCreateStep1::func_001B9558` is still 93.85% with long locals.

## render/ps2graphicsman: `LockFrameToTexture__15cPS2GraphicsManib` (95.98%), `ShadowClearLockTexture__15cPS2GraphicsManiRC5tARGB` (95.83%), `RestoreFrameLock__15cPS2GraphicsMan` (97.20%)

All three end in the July 17 inline cPS2GraphicsMan::AddDMAToWorld (header). Same instructions; only the registers in it
differ: retail builds the uncached packet array base in a2 and the new packet's address in v0 (count in v1, the 0x69CC0
word in a0); ours uses v1 for both and a2 for the word. Reading Unknown69CC0 into an int before the increment gets
retail's `lw` and its place (a short or a direct read gives `lhu` after the copy). Tried: `packets + index`, the base
cast in one expression, a cast of `&Packets[n]`, unsigned arithmetic, the increment as a separate statement or a
pre-increment, the mask statement before or after, and a helper inline returning the packet. RestoreFrameLock also
needs each scissor term as `int right = X - 1; right += W;` in its own block (fold otherwise reassociates X + W - 1);
its other differences are a3/a4 swaps for the 0xE and 0x800 constants and the halfword loads.

## render/ps2graphicsman: `func_00384FD0__12cLineBuilderRC18tUnknownLineVertexRC8t4Vector` (81.6%)

Same three packet words. Retail moves the S float to an int through the stack (`swc1`/`lw`, sign-extended) and T with
`mfc1`. Ours uses `mfc1` and zero-extends S. A signed S (`*(int*)&s` or a signed union) crashes cc1plus ("insn does not
satisfy its constraints", a sign_extend from an FPU register). A {float, float}/unsigned long union is worse (64%).

## render/ps2graphicsman: `func_00385A38__12cPS2GridMeshPsiRC8t3Vector` (97.7%)

The register choice for the three halfword stores differs. `index + index * 2` gets retail's shift-add address (`index * 3` gives `mult`). 2026-12-06: `pos * PackScale`, the vertex pointer taken first, `index * 3` in two spellings (79.42%, a mult) and member-by-member assignment in z, x, y order (97.35%) don't change it.

## camera/trigger/cameratriggervolumes: getBoundaryPointClosestTo__9cCTVolumeRC8t4Vectorf (99.10%)

`cCTVolume::getBoundaryPointClosestTo`. Same size; the only differences are two swapped stack temporaries inside the
first loop (`center + delta * scale`) and the order of the `distance` register copy against the first call's argument
set-up. Tried: the expression as one statement, a named step or next vector, compound operators and both declaration
orders of `scale`. The box slot is only freed early (as retail does) through `tBoundBox::getCenter()`.

Not attempted in this unit: both `containsPoint` overrides and the trigger cameras' getPose/snap/update (they need an
axis-angle matrix helper or long VU0 float code). 0x00176270-0x00176320 and 0x00176438 look like this unit's local
copies of header inlines (the cCameraAlgorithm set matches in slot order).

## render/ps2graphicsman: cPS2GridMesh::Update overloads (partials)

- `Update__12cPS2GridMeshP8t3Vector` (99.73%), `Update__12cPS2GridMeshP8t2Vector` (99.72%), `Update__12cPS2GridMeshP8t3VectorP5tARGB` (98.57%): same instructions; only the walking pointers into the two source rows are bumped in the other order at the end of the inner loop (retail bumps the first row's pointer first). Tried: operand order of both indexes, references taken before the calls, `k++` between the calls, `k = i * 2` in the body (91-95%), `k += 2` in the for header, a separate `i` declaration and a while loop (62-82%). The width is the unsigned short at 0x190, and the second row's start has to be computed once before the inner loop (`nextRow`); with `row + m_iWidth + i` at the use it drops to about 63%. 2026-12-06: twelve more forms (`i + row`, `(strip + 1) * width`, row pointers, explicit `row++`/`nextRow++` in either order, `k++` in the calls, `i * 2`): none better than 99.73%.

## render/ps2graphicsman: `func_0038A618__FRC8t3VectorR8t4VectorPC12tLightRecordPfT3` (99.4%) 2026-12-06: pos.z in a local, `dz = light.z; dz -= pos.z` (96.39%), the squared range in a local before or after distSq, and the test reversed: all 99.39%.

Only the z difference differs: retail loads pos.z before the light's z (registers swapped), while the
func_0038A530 sibling loads them the other way, as ours does. Tried a t3Vector difference (56%), `-pos.z + light.z` (80%)
and four statement orders for the rest.


## render/irradiance: `func_0038A6A8__11cIrradianceRC8t4VectorPC12tLightRecord` (99.14%)

Same instructions and constants. In the spot branch the cosine and the running intensity sit in each other's float
registers. The point branch matches. Tried: five orders of the locals, the intensity split into two statements
(99.10%), the drop-off test inverted (89%), the products folded into one expression (95.8%), the spot falloff as an
inline helper (92.9%), and the clamp result in a new local or passed directly (97.6-98.2%).

## fe/festatenetaccount: `func_001A89B0__11cFEStateNetP8cUIState` (94.42%) 2026-12-06: a `result` local copied from state at the top and returned (83.44%, 94.42% with an early `return 0`), and `state = 0; return state` (83.44%) don't move retail's early copy of state into a2.

Same instructions; retail copies the state argument into a2 in the second instruction, ours after the saves. Tried: a result local, nested ifs, a local hash name and returning 0 or clearing the argument.

## wscript/wscriptfunc: script functions (partials)

- `UpdateDisplayHeightFunc__FiPQ24luno9cLunoCArg` (96.64%): retail reads the script's being through the register that first holds TheWScriptMan and builds the instance lookup in a2; ours uses the saved copy and v0. Tried: locals in both orders, a reference, a const being, inline helpers and the lookup written out. 2026-12-09 (agent-1): the PSP reads getTheWScriptMan() twice with no man local (95.93%); the lookup before the Being read (94.96%); man->Being in the call (95.06%); the Being read before the man local (96.64%). The rest of the diff is inside the shared inline getInstanceResource (retail bnez where ours is bnezl). 2026-12-10 (agent-1): DevvyDont's only other difference is a `found` temporary inside the shared instance lookup (GetScriptInstance), not changed for one caller.
- `IsGamePathFunc__FiPQ24luno9cLunoCArg`, `IsGameModeFunc__FiPQ24luno9cLunoCArg`, `IsGameEventFunc__FiPQ24luno9cLunoCArg` (99.34% each): only the registers holding `numArgs` and the result pointer are swapped (retail s1 = numArgs, ours s1 = result). Tried: the helper returning bool and int, a result local, a bool local, returning the cLunoVar through a local, and passing the argument through a local. 2026-12-06: `return func(...)` directly, an implicit `return result;` and a named cLunoVar local: no change or 76%.
- `MiniAvalancheFunc__FiPQ24luno9cLunoCArg` (98.48%): only the position of the Type load before the addAvalancheNode call differs. Retail loads the four floats first and puts `lw a2, 0(s4)` in the delay slot; ours loads a2 first and puts the Speed load in the delay slot. 2026-12-07 (was 97.24%): the pointer registers now match. The six pointers must be declared and incremented in the order Type, Speed, FadeOut, FadeIn, Life, InstId: sched1 halves the priority of the insn where the base register dies (the last one declared) and moves it to the front, and register allocation follows that order. Retail builds the InstId pointer with `ori s5, s0, 4`: that is combine merging a temp-plus-copy pair (the plus becomes an ior because the low bits of the base are known zero). It is reproduced here by reading Id through `int* p` with `*p++` and using p as the InstId pointer; the original statement is unknown. Local pointers indexed by i (`types[i]`) also give the ori and six strength-reduced pointers, but the loop then ends on a pointer compare instead of the down-counter (95.13%). Tried for the Type load: the getInstanceResource call nested as the argument, type and float locals, a tResourceID temp, one moving pointer with fixed offsets (84.7%). Tried earlier: indexed loops on params and on data (80-87%), about 35 other declaration and increment orders, post-increments in the call, and a tResourceID or unsigned local for the ID. 2026-12-09 (agent-1): an `int type = *types` local before the lookup (97.67%) or after it (98.48%), and the lookup inline in the call (98.48%). 2026-12-10 (agent-1): DevvyDont's `InstId[i]` indexing instead of the pointer walk 89.51%; with an `_tResourceID instId` copy 96.66% (right size).
## render/ps2graphicsman: 11 tasks not attempted yet (blocked on conventions or types)

Left over from the ps2graphicsman groups (#3149-#3179); none has C++ yet. What each one needs:
- **TImode (128-bit) values first.** 871 `func_0037BA50` (vtable slot 101: DMA/VIF tags with 64-bit `sd`, a VU0 matrix
  copy, two `sq` vectors into the packet at 0x5A00, then the draw state at 0xE84); 911 `func_0037E040` (one `sq` of a
  128-bit DMA tag 0x10000005 built with `por`/`lui`/`ori`, a VIF unpack and a VU0 matrix copy into `*packet`); 912
  `func_0037E098` (a DMA tag, a VIF unpack, three `lq`/`sq` rows and a 10-quadword copy loop; a1 is unused, so the
  signature is unclear). A shared `unsigned int __attribute__((mode(TI)))` typedef and the tag constants should be
  designed once.
- **GS packet constants.** 898 `func_0037D668(packet**, int, int mode)`: modes 0/1 write GIF A+D packets (registers
  0x4C/0x4D) from 0x5A50/0x5A3C/0x5A84. Doable with 64-bit constants as in cLineBuilder, but the constant forms need care.
- **VU0 microprogram call.** 907 `func_0037DE88` (slot 93, ClipBoundBox(min, max, transform)): loads vf15/vf16/vf10-13,
  `ctc2 vi27, D_570 >> 3`, `vcallmsr`, then reads vi1/vi2. Needs a convention for microprogram address symbols (D_570).
- **Untyped callees or arguments.** 5996 `func_00386640` (slot 115: calls func_0036ABA0(this), func_00390458(this, a1)
  and func_0036C740(this, a1), all untyped); 5997 `func_00386688` (slot 116: pushes the matrix at 0x6AF0 onto a
  0x40-stride array at 0x5930 and 8 bytes from 0x5900 into 0x59B0, count at 0x59C0; needs the 0x5900 header region
  declared); 889 `func_0037CBC8` (forwards to func_003691B0(texman, ...), which has no signature); 951 `func_00385BE0`
  (cPS2GridMesh slot 7, a Render overload: calls slot 8 with (a1, *(short*)(a2 + 4)); argument types unknown); 955
  `func_003865D8` / 956 `func_003865E8` (push an object onto a list, next at +8 and vptr at +4; delete every object on a
  list through its virtual destructor; like the PSP cGarbageMan Trash/Purge, but the PS2 versions take the list
  explicitly, so the names aren't certain).
## sound/speechsys: `func_002B1348__10cSpeechSysP16cMonitorInstance` (98.32%)

Same instructions; retail keeps `this` in s0 and the channel in s1, ours the other way round (and the same sibling,
`func_002B1268`, matches). Tried: a local for mStreamSys, declaring then assigning the channel, a void* copy of
instance->mPtr, a float delay, a switch and an early-return form (all the same or worse).
- 2026-12-07 (opus-2): the re-armed monitor passes &cSpeechSys::func_002B1268 (retail loads D_004A37D8, the
  same pmf 1811 uses for it); the earlier &func_002B1348 only looked equal because check_func ignores data names.
  Also tried: `> 1` (96.2%), instance->mPtr as the monitor argument (94.3%), a const channel, a C cast,
  this->func_002B1268, an if/else on STREAM_Playing (65.1%), && conditions (80.3%), a result local.
## fe/festatenetchallenge: `func_001AF098__22cFEStateChallengePopupb` (94.50%)

Only the last call differs: retail emits `lbu a1` from D_004A4E8C, the call, then `lw a0` in the delay slot; ours the
reverse. Tried an int, unsigned char and reference local, the box in a local, a cast, the `if` inverted and (as a
test only) a volatile read.

## fe/festatenetchallenge: `onWidgetCreate__22cFEStateChallengePopupP8cUIThing` (97.83%)

The same last-call pattern as func_001AF098 above: before `setCurrentEntryByIndex(D_004A4E8C)` in the
ListBoxCPURiders branch retail loads the count (`lbu a1`) before the list argument and puts `daddu a0` in the delay
slot; ours the reverse. Tried the call through `this->Unknown6E0`, an assignment expression, int and unsigned char
locals, a cast, the store after the call and the widget cast in place of the local. Possibly D_004A4E8C is really an
unsigned char (all four declarations say int).
## fe/festatenetchallenge: `onWidgetEvent__22cFEStateChallengePopupP8cUIThingUi` (99.09%)

Event 9 on the CPU-riders list box: retail stores the entry into D_004A4E8C and then loads newRace's vtable for
submit(); ours loads the vtable first (v0/v1 swapped). Tried an int local for the count, submit through a
cBEInterface cast and through a second local.
## fe/festatenetchallenge: `func_001B35B0__16cFEStateChatRoomP8cUIStateUi` (98.77%)

Retail stores the message data before its element type. Tried the orders of setPopupType, setReceivePrevCommand,
setPopupMessage and the miMiscData store.

## fe/festatenetchallenge: `func_001B3D20__16cFEStateChatRoomib` (87.79%)

In the loop that clears the six entries retail builds sprintf's arguments in another order and ends with `bnezl`; the
last lines also differ in where the entry's colour is built.

## be/beintbagt: `func_00150558__FiP16tUnknownBAGTData` (89.93%)
## be/beintbagt: `func_00150558__FiP16tUnknownBAGTData` (86.94%)

Fills the first 15 slots of a career's tUnknownBAGTData with a character's default uber variants (a 9-case
switch plus default, which matches, shared tails included), then sets each slot's two variant masks. In the
slot loop retail indexes each field from the slot address (`i*6 + data`, then +2/+4) and keeps the masks in
registers; this build hoists `data+2`/`data+4` out of the loop. Tried: unsigned short/int/unsigned int mask
locals, for and do-while loops, the count in a local, a slot reference or pointer (85.99%), and four forms
of the final mask (`~((1 << UberVar[1]) | 3)` is best). Best: a `slots` pointer local.
July 17's copy (0x0014E9D0-ish, found with the retail-to-July map) reads `kGrabDB[i].numUbers` before clearing
the two masks, then reloads both masks from memory inside the `numUbers != 0` block; this build forwards the
zero stores instead. It also recomputes `i*6` per access with the stride in separate registers. Tried
(2026-12-08): every access as `data->Slots[i]` with in-memory `|=` (79-82%), the final mask as two `&=` or
one expression, stores and loads through different expressions (`ubers` local vs `data->Slots`, 83-86.6%).
2026-12-10 (agent-1): the DevvyDont loop (`i` at function scope, both masks cleared then or-ed in place in the inner loop, then `Unknown4 &= 0xFFFC` and `Unknown2 = (Unknown2 & 0xFFFC) & ~(1 << UberVar[1])`) through a `slots` pointer: 89.93%, 20 bytes short. Retail keeps the masks in registers across the inner loop and saves s2 (a 0x40 frame where ours is 0x30). Tried since: the same loop through `data->Slots[i]` (80.91%), `slots` used in the switch too (no change), our accumulating loop with `i` at function scope (86.94%), that loop with the DevvyDont tail (89.26%) or with no count guard (86.62%).

## be/beintbagt: `func_0014FF90__C16cBEBAGTInterfaceiiPi` (79.00%) 2026-12-06: four more orders of the two reads and the store (45.00–75.50%).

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

Same behaviour. updateCamTargetLate (97.90%) differs only in the register of the clamped speed factor (g++ `<?` gets
retail's min.s into the branch delay slot; EA::Math::fMin doesn't; also tried the multiply's operand order and in-place
forms, up to 98.07%). updateFollowDistance matches with `<?`/`>?` for both the distance clamp and the ExtraBoostDist decay (fMax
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

## sound/icepick/worldsound: two partials
- `AddInstanceToGrid__11cWorldSoundP14tInstanceAudio` (88.06%): `RemoveInstanceFromGrid` matches with the same box expression, but here retail loads the nash pointer and stores `Unknown08 = 5` around the box loads in another order. Local game, nash and box variants were tried. 2026-12-08: the PSP order (getGame()->getNash() into a local, then the type store, then addnode with the tBoundBox temporary or a named box, a reference local, or the store through an inline setter like cTypedSpaceNode::settype) gives 81.29%: retail loads the nash pointer first but stores the 5 between the box loads and stores.
- `update__17cAudioOverlapListRC8t4Vector` (98.39%): one `lq` of the difference vector is scheduled before the 10.0f constant load instead of after it.
- Not attempted: `CalcAudioVolumeBox` (246 instructions, oriented-box cross products) and `TriggerGridAudioNode` (546).

## sound/ssxMusic: one partial and one operator match
- `func_0028F108__9cSSXAudioP6cRider` (63.93%, different behaviour fixed 2026-12-08): retail clears Unknown628C on both paths: the store follows the branch label, with 0 in a0 from the delay slot, and v0 is 1 or the level's own 0. The old 76.79% form cleared it only for a non-zero level and is kept commented out in the source. The correct form `bool restart = level != 0; Unknown628C = 0; return restart;` gives `sltu` and `sw zero` (63.93%). Tried: if/else bool and int results, a merged zero local, `restart - restart`.
- `func_0028F000__9cSSXAudio`: matches only with the g++ `<?` and `>?` operators for the 0 to 1 clamp (fMin and fMax leave other registers).

## render/particle: the other tParticleEmitter and cBaseClass_DynamicEmitter partials

All have retail's behaviour; what differs is the scheduling around the VU0 asm helpers. Worth another look after
the pending vector.h constraint changes.

- `setupEmitter__25cBaseClass_DynamicEmitterPC13tParticleDataf` (97.53%): retail converts `fCeil(life * 60.0f)` to
  an int a second time for the store; GCC reuses the first conversion.
- `setupEmitter__16tParticleEmitterRC8t4MatrixPC13tParticleDataR9tBoundBoxf` (97.58%): the PSP statements in order
  (setSize, setLife, seed or randomize, stopMotion, Position/Xr0/Xr1 from transform, V0/Vr0-Vr2 divided by Damp,
  setColour with 128 * the colours, setTime, calcBoundBox). Left: the loads of the second and fourth colour vectors
  are scheduled in a different order. 92.76% with a volatile operator/. Tried `v * 128.0f`, a `scale` local
  (both 97.58%) and a `life` local for setColour's duration (97.43%).
## fe/ferider: `__8cFERider` (99.56%)

The cFERider constructor. Same instructions; retail loads the -1 for the texture refs (`li a0,-1`) before taking
the address of mTextureRefs[0], ours after. Tried: an indexed loop with and without a tTextureRef::clear()
inline, a do-while, an end-pointer loop and a shared -1 local for the first two members.

2026-12-06, ten more forms: every indexed form (plain, a per-iteration `ref` pointer or reference, a `name` local,
do-while, a `none = -1` local before the pointer) gets the -1 first but swaps v0/v1 between the pointer and the
count-down counter (99.06%); every walking-pointer form (comma for-init, `while (--i >= 0)`) keeps retail's registers
and loads the -1 after the pointer (99.56%). The three loads land in fixed slots; which register the second and third
get follows their order.
## visualfx/boardwakefx: `render__12cBoardWakeFX` (97.8%)

Same instructions and order apart from the two copies of the line count. Retail keeps `mNumWakeLines` in two registers
(a5 for the clamped draw count, a6 for the copy that feeds the newest-line index and the float conversion); ours
propagates the copy and uses one register for both, so the `addu` for the index and the `mtc1` read a5 instead of a6.
Tried: either variable first, one local or two, a second read of the member, computing the overflow before or after the
index, and `over = n + 2; over -= max` (matches retail's `(n + 2) - max` scheduling but not the registers).
## visualfx/lensfx: `__10cLensFxMan` (89.6%)

The halo and sun-halo constructor loops, the callback registration and the flags match. The difference is the loop
that clears the halo counts: retail runs it once over a leading dimension of 1 with two separate pointers (this+0x60
and this+0x64, both stepping 8, spilled to the stack before the constructor loops); ours folds them into one base.
Tried: `mNumHalo[i * 2]`/`[i * 2 + 1]`, an `int (*)[2]` view with nested and unrolled stores, a two-int struct view,
and Reset calls.
## visualfx/lensfx: `Process__10cLightHaloR9tViewInfo` (99.22%)

Same instructions apart from registers in the last statement: retail reads the second projection's z into fv0 and
the screen x into ft1, ours the other way round, which swaps the operands of the angle's first subtraction. Tried a
local for the angle, `2.0f * (...)`, the constant first, a local for screen.x.

Also tried (2026-12-09, agent-1): the PSP's normalised t2Vector with its y half (92.34%, 32 bytes longer, so the PS2 source has only x), an nx local, a coord local for the GetScreenCoord z, and file-local vecX/vecZ reference accessors (the PSP calls t4vect::x()/z()); all 99.22%.
## ai/motion/groundmotion: checkWallCollisions__13cGroundMotion (99.09%)

Same behaviour and frame. The only difference is one instruction slot: after `Velocity - info.Ivel` retail
loads the result for its copy into `relVel` after the `-1.0f` constant (`lui`/`mtc1`) of the unary minus; ours
loads it first, so the copy and the qmtc2 use other registers (v1/a0 for v0/v1). Tried: copy-init, direct
init, a const local, a separate assignment (worse), `info.Inorm * -1.0f` and the PSP's unary minus (same).
include/vector.h was on hold (bulletin 103/106), so a clobber on the binary operator- wasn't tried.

## fe/festaterewards: three partials

- `__20cFEStateMountainRoomP9cUIEnginec` (97.31%, equivalent): retail leaves the first-unlocked-peak loop with
  a branch-likely whose delay slot stores mPeakNum, and sets up four of the clear loops' pointers before their
  counter. Tried: for, while, do/while, an endless loop with two breaks, `continue` and an enum counter.
- `updateMarkers__20cFEStateMountainRoom` (52.86%, equivalent): six marker counters live on the stack with their
  strength-reduced offsets; ours assigns the spill slots and registers differently and copies each marker array's
  base through another register. Tried: a switch or a shared element local (both merge the six branches),
  a loop condition for the table's end test, a wrapped or ranged trophy test and function-scope loop counters.
- `updateMedalsList__16cFEStatePeakRoomi` (99.98%, equivalent): two strength-reduced pointers use each other's 2026-12-10 (agent-1): DevvyDont's array pointer locals for the second loop 99.95% (with or without a function-scope i); a function-scope i alone 99.98%.
- `updateMarkers__20cFEStateMountainRoom` (91.34%, equivalent): six marker counters live on the stack with their
  strength-reduced offsets. 2026-12-10 (agent-1): each marker written as DevvyDont does, `if (level < 4)
  setElement(done) else setElement(not done)` then `markers[count++]->setVisible(true)`, in place of one ternary
  argument (52.86% -> 91.34%). Left: ours hoists the race markers' base (`this + 0x58`) out of the loop into one more
  stack slot, so every later slot is 4 higher and the race case reads the base back. Tried since: the two field
  stores written out in DevvyDont's order (86.30%), and a static inline taking the marker pointer, in either order
  (no change). Earlier: a switch or a shared element local (both merge the six branches), a loop condition for the
  table's end test, a wrapped or ranged trophy test and function-scope loop counters.
- `updateMedalsList__16cFEStatePeakRoomi` (99.98%, equivalent): two strength-reduced pointers use each other's
  stack spill slot. Tried: shared or separate loop counters and locals declared in other places.
- `SetCurrVolume__9cSSXAudio14eVolumeControlf`: matches only with the g++ `<?` and `>?` operators for the 0 to 1 clamp.

## bx/ps2main: cPS2ExecutionMan thread flags (MATCH, only with `volatile`)

`Quit`, `Halting` and `LoadModule` are declared `volatile`. The timer thread, the load thread, the interrupt
handler and the main thread share them, so this is probably what the original did. Without it, `halt` and
`init` fill a delay slot that retail leaves empty (91.67% and 97.99%), and the load thread `func_0031AC60`
uses `beqzl` (88.97%).

## inseq/inseq: `DoUpdateFrame__17cScriptPlayerMain` (99.90%)

Only the two registers of the restart loop are swapped (retail keeps the index in $s4 and the "still playing"
flag in $s1). Reordering the declarations, moving the loop into an inline helper, `do`/`while` forms and
function-scope variables all give the same allocation.

## visualfx/splashfx: `update__5tDropf` (99.46%) and `update__8tCrystalf` (99.45%)
One instruction each: in the length-zero path of the second `t2Vector::operator!` (the velocity clamp), retail
reloads y through the vector's address; ours still has it in a register. Tried: other else-branch forms (index
off &x, a source pointer, swapped stores, *(&y)), assigning a t2Vector, copying first, spelling out the length,
a named unit vector, vector * float. `component()` stands for the PSP's reference-returning t2vect::x()/y(); it
is what makes retail's reloads of the random state.

## visualfx/splashfx: `update__14cSplashManager` (96.42%)
What differs: `this` and the loop's byte offset swap s0/s1, the 0.036f load comes after the 59.999996f one at a
different point, and the AddDrop argument set-up is ordered differently (4 bytes shorter). `randomBelow` is
frand(count) with the count read after BXrand(), as retail does.
## ai/motion/airmotion: `checkTerrainCollisions__10cAirMotionR8t4Vector` (90.48%)
Retail's frame is 0x10 bigger and keeps a second pointer to the cWorldRider for the early-return destructor call
(s2 and s3). Tried: local order, the push inline, named or scoped, a named negated normal or up axis.

## fe/festateruleselect: `func_00193DE0__22cFEStateBraggingRightsiii` (95.23%, assembler layout)

The function's source did not change and it matched before the rest of the unit was decompiled. cc1plus emits no nops
(checked with -S); ee-as inserts four, one before each `b` back to the shared store tail. The result depends only on
what precedes the function in the compiled object: removing any earlier SKIP_ASM body, or adding a small dummy function
before it, gives MATCH. The linked build uses the INCLUDE_ASM, so the binary is not affected. Retry whenever the
unit's earlier code changes.

## fe/festatecharsetup: `updateCharacter3DPos__17cFEStateCharSetup` (97.9%), `updateCharacter3DPos__18cFEStateCharSelect` (98.95%) and `onUpdate__17cFEStateUberTrick` (98.5%)
Both build a tPose (position, identity rotation turned about X, Y and Z with tquat::rotate) for cFERider::setPose.
The code is right; only the stack layout differs: retail keeps the rotation inside the pose (pose at sp+0x10, its Q
at sp+0x20) and also copies the position to sp+0x0, which looks like the PSP's tPose(const t4Vector&, const
tQuaternion&) constructor. tPose has no constructors here (adding them changes every tPose user). Tried: the rotation
in pose.Q through a tquat reference, aggregate initialisation, a separate position local, and two poses (99.03% for
onUpdate, but a 0x20 bigger frame). These needed tquat::operator* as non-volatile asm with a "memory" clobber: with
the volatile form retail's argument setup for the next fSinCos could not move above the VU0 block.
2026-12-09 (opus-2, CharSelect): with the PSP ctor `tPose(const t4Vector&, const tQuaternion&) : P(p), Q(q) {}` added
to vector.h (the PSP has it): the pose built after the three rotations 83.29%; from a position local 96.44% (either
declaration order); built before them with Q reassigned 96.01%; built with an identity tQuaternion and turned in place
through a `tQuaternion&` to pose.Q 94.47% (90.9% with position or identity locals). None beats 98.95%, so vector.h is
unchanged.

## ai/motion/groundmotion: setupGroundVectors__13cGroundMotionR14tIntersectInfoRf (97.68%)

Same behaviour and frame. Only the registers differ in the no-hit branch: retail sets the false return value in v0
right after loading the rider pointer, before the GroundNormal/GroundVelocity stores, so the copies there use
a1/a2/v1 where ours use v0/v1. A single `bool hit` returned at the end is worse (96.92%).

## ai/motion/groundmotion: step__13cGroundMotion (96.49%)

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
## fe/festatenetmainmenu: func_001C3D68__13cFEStateStatsii, func_001C2A18__24cFEStateNetQuickMessages

- **Best:** 84.58% and 98.16% (`scripts/check_func.py fe/festatenetmainmenu <name>`).
- **Differs:** func_001C3D68 (places the stats slider along its box) only in the float schedule: retail copies the
  slider's position to the stack after the slti/movz that picks the divisor and does all the float arithmetic after
  that copy; ours loads the box y and computes earlier. func_001C2A18 differs only in a delay slot: retail loads the
  popup pointer for the strcpy source into the bnel's delay slot, ours loads it inside the else block.
- **Tried:** func_001C3D68: the sum in a local before or after the position copy, getPosition/setPosition, the
  divisor as a local, the quotient stored in pos.y first (80.6 to 84.6%). func_001C2A18: reloading Unknown69C for the
  source (kept), a separate source variable (87.8%), the text pointer taken before or inside the if (98.2% best).
## fe/festatenetmainmenu: func_001C2578__24cFEStateNetQuickMessagesP7cUITextPCc

- **Best:** 93.11% (`scripts/check_func.py fe/festatenetmainmenu func_001C2578__24cFEStateNetQuickMessagesP7cUITextPCc`).
- **Differs:** register allocation only. Retail copies the buffer pointer into s4 for the final strcat and
  setAsciiString and passes the rect addresses as plain addiu; ours keeps one &rect register in s4 and uses s0.
- **Tried:** a local copy of the buffer pointer, taking strcpy's return value (88.4%), a pointer to the "..."
  literal, rect declaration order (fixed the 0x70/0x80 slots), the last-index decrement form.
## fe/festatenetcreate: func_001B9558__19cFEStateCreateStep1, func_001BA110__19cFEStateCreateStep1

- **Best:** 93.85% (func_001B9558, 2026-12-09) and 76.15% (func_001BA110).
- 2026-12-09, func_001B9558 at 93.85% (was 59.6%): `bool yes = true; bool ok = false; if (len0) { if (len1) ok = yes; }
  bool ok2 = ok; if (ok2) { ok2 = false; if (len2) ok2 = yes; } bool ok3 = false; if (ok2) { if (len3) ok3 = yes; }
  return ok3;`. That gives the shared `li a2,1`, every `movn` and both result copies. The only difference left is that
  stage 2 branches with `beqzl` where retail has `beqz` with `v0 = 0` in its delay slot. Tried for that: `ok2 = false`
  with a separate copy of ok (90.6%), an else branch, a negated test, a ternary (89.8%), stage 3 in the stage 2 form
  (86.9%), declaring ok before yes (60.0%), and `!isEmpty()` or `!= 0` tests (no change).
- **Best:** 59.6% (func_001B9558). func_001BA110 matches (2026-12-09).
- 2026-12-09, func_001BA110 MATCH: `bool ok = a(); bool yes = true; bool r = false; if (ok) { if (b()) r = yes; }
  bool t = r; r = false; if (t) { if (c()) r = yes; } return r;`. Retail keeps one result variable, loads the 1 once
  for every `movn`, and tests a copy of the result at each stage. The same form gives func_001B9558 82.9%.
- **Differs:** both are `&&` chains of bool tests (four account strings non-empty; three member checks); retail
  keeps a 0/1 result per step built with `movn` and branches on it, ours branches directly. func_001AC408
  (cFEUseExistingAccount, 90%) has the same shape. The callees return bool and match, so their types were not changed.
- **Tried:** plain `&&` and stepwise `ok = ...; if (ok) ok = ...` for the chains; `bool ok = a && b; return ok && c;`
  (and `ok = ok && c`), an int `ok`, `?:` forms, `if (a && b) ok = true;` with separate result bools, a local inline
  helper for the first pair, and a `do { } while (0)` around the stages. All of them end with `sltu` for each stage.
- **Why:** jump.c turns each stage's last test into a conditional move (`x = 0; movn x, one, test`) with its own
  register holding 1; combine then folds a single-use `1` back into `sltu`. Retail's `movn`s all read ONE register
  loaded with 1 near the top (`li a2,1` / `li s1,1`), which is what stops that fold. A shared `bool yes = true;`
  local used as each stage's value reproduces retail's `li s1,1` and `movn` (but not the result registers), so the
  original has some shared true value there; what it was in the source is not known.
## bx/cubicspline: evaluate__15cCSICubicSplinef 2026-12-06: with `linear = C * dx + D` and `quadratic = B * dx2` locals it is 93.00%: all registers match and only the loads of D and A are in the other order. Ten more orderings of the locals and operands (88.31–93.00%) don't swap them.

- **Best:** 91.1% (`dx = x - X0; dx2 = dx * dx; return dx * A * dx2 + (C * dx + D + B * dx2);`).
- **Differs:** float register allocation only: retail loads D into $f4 before A and B and keeps dx*dx in $f2;
  ours swaps which of $f1/$f4 hold B and dx*dx. Same loads, multiplies and adds in the same order.
- **Tried:** the plain polynomial `A*dx*dx*dx + B*dx*dx + C*dx + D`, `dx2 * B`, reusing `x` for dx.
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
- **First copies (2026-12-03, w3):** camera/race/racealgorithms also has `#pragma implementation
  "cameraalgorithms.h"`. Retail emits the header's inlines in both units (the first copies at 0x167DE8-0x167F70,
  the second ones here), so the four destructors there now MATCH: _$_16cCameraAlgorithm (was func_00167DE8),
  _$_22cManualCameraAlgorithm, _$_22cEditorCameraAlgorithm and _$_15cChaseAlgorithm. ~cBasicCameraAlgorithm is
  an inline {} (retail expands it in the cManual and cEditor destructors).

## be/beintbolt: `func_0014B560__16cBEBoltInterfaceiiii` (98.8%)
Retail keeps the bolt that getBolt returns in s0, ours in v0. Tried: reusing the loop's pointer, a new local,
the table in a local first. 2026-12-06: no database local, the getBolt call inside the reduceMoney argument (92.79%), a price local, and the test inverted (90.48%): retail still reuses the database pointer's s0 for the bolt.
2026-12-10 (agent-1): db declared at its first use after the loop, reusing the loop pointer or a new local: 98.80%; DevvyDont's if-form price (`v = price; if (v > 0) v *= 10`) in place of the getUnknown0E ternary: 98.80%.

## fe/festatenetcreate: func_001B7E40__21cFEStateNetAccountMemi (94%)

- **Differs:** which saved register holds `this`, the result and the second option, and the order retail loads
  sprintf's destination where the buffer address is also copied into `message`.
- **Tried:** assigning `message` before, after and inside the sprintf call, a local destination pointer, a temporary
  inline buffer accessor, `getString` in place of `getStringByHash(GetHashValue32())`, and a second text pointer in
  the cases (it helps only for case 2).
## main/inputsync: preupdate__10cInputSync (94.01%)

- **Fixed (2026-12-09, was 92.6%):** the queue tests as `latency + (1 - numsamples)` give retail's order: load
  latency, add 1, load numsamples, subtract. The plain `latency + 1 - numsamples` folds to
  latency - (numsamples - 1).
- **Differs:** ours keeps the constant 24 in s5 (the pad stride mult and `compressed.NumButtons = 24` share it, so
  the frame is 0x170 against 0x160); retail loads `li 0x18` again at each use. The `tick` modulo and its store are
  scheduled differently after that.
- **Tried:** parentheses, `1 + latency`, reversed and <= forms; an inline returning latency + 1 gives 93.5% but has no
  known source name. 2026-12-09: `latency - numsamples + 1` (91.91%), `-numsamples + latency + 1` (93.94%, 1412
  bytes), a `window = latency + 1` local (90.40%), `(latency + 1)` and `latency + 1u` (92.58%). With the new form:
  NumButtons from a sizeof, sample and compressed at function scope, `*(syncedpads + i)` (no change).

## sound/speechsys: `func_002AFD40__15cSpeechInstanceiPcii` (98.33%)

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
## camera/trigger/cameratriggerman: checkCollisions__17cCameraTriggerManR6cRider (98.37%)

- **Differs:** retail computes &ActiveTriggerList[view] twice (for clearFlags and again for the callback, after
  loading the nash pointer); ours keeps the first in s0. That shifts a few registers, and four of the inlined
  octant queries' spilled values sit in other stack slots. The query (all eight octants, inlined through
  nash::Nash::intersect) and the exit/enter processing are the same.
- **Tried:** member assignment of the callback (98.4%, kept), an aggregate initialiser (93.2%), the aggregate
  after a nash local (93.8%).
## ai/airpredictor: simStep__13cAirPredictor (99.50%)
The only code difference: retail keeps the address of the line's first endpoint (sp+0x40) in s5 and of the
second (sp+0x30) in s6; ours swaps the two registers (the stack slots and all values agree). Tried: other
declaration orders and split declarations for the two endpoints, a reference to the first one, and building the
extension with the compound operators; the others move the stack slots or add copies.
2026-12-09 (opus-2): the PSP declares lineEnd (sp+112) before lineStart (sp+128), as ours does. Also tried: startPos
itself as the end point (95.09%), `(lineStart - lineEnd) * 0.02f` (98.58%), `lineStart +=` before `lineEnd -=`
(98.98%), the extension from `CurSimPos - startPos` (99.47%).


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

## camera/cameraalgorithms: `update__19cSplineCamAlgorithm` (98.94%)
98.94% with the g++ `<?` operator for both time clamps (93.87% with EA::Math::fMin) and the lead written factor first,
`LeadDistance * Target->getFront()`, as the PSP build calls operator*(float, const t4vect&); that loads LeadDistance before
the getFront call, as retail does (97.28% with the factor last). Left: the first block's float registers (retail
LastEvaluatedTime fv1, TotalTime ft0, the 1/60 constant ft1) and the stack slots of the focus temporaries: retail puts
getPosition's result at sp+0x20, focus at sp+0x10 and the final sum at sp+0x0, ours each 0x10 higher (0x30, 0x20, 0x30).
Tried (2026-12-09, agent-1, with the factor-first lead): `HeightOffset * t4Vector::ZAxis` too (98.94%), `TotalTime <?` first
(98.94%), the PSP's named `t4Vector diff = point - last;` (98.77%) or a const reference to it (98.77%), the PSP's `delta`
local (98.77%), one CamTargetPos expression (98.74%), and a scope block ending before focus: from `diff` on (98.98%,
the middle Position temporary then matches, the focus ones don't), from `point` (98.84%, focus and getPosition land in
retail's slots but the frame is 0x10 short), from `step`, `last` or `time` (98.74 to 98.84%). Also tried earlier with
`<?`: a separate time statement, a TotalTime local, a HeightOffset local (95.53%), the ZAxis product as a local (87.35%).
Notes from the fMin version: its first float loads are ordered LastEvaluatedTime, TotalTime, then Speed after the Position
copy. Tried: a `delta` local and a `result` local (the frame then grows by 0x10: 93.7%), moving the Position copy before the
Speed load, a local for the advanced time (that one helped: 86% to 94%).
## object/railmodifier: cRailModifier partials (0x0035B708 ctor, 0x0035C0E8 buildXform)
- `__13cRailModifierRC12tAddRailDataP15tInstanceRecord` (97.52%): same instructions, bigger frame by 0x10. Retail keeps a 16-byte
  temp (a copy of the box maximum) next to the `expand(100)` extent vector, so the extent sits at sp+0x20 and every spill slot
  moves up; a named `tBoundBox box` local made it worse (96.11%). 2026-12-06 (97.61%): retail builds the box at sp+0, then stores each corner both to BoundBox and to a second copy at sp+0x20/0x30, whose first half `expand`'s delta then reuses. Tried: a chained `tBoundBox box = BoundBox = ...` and `BoundBox = box = ...` (97.39%, 4 bytes short), a copy of a named box (97.35%), a copy-initialised local and a const reference (96.21%).
- `buildXform__13cRailModifier` (95.83%): same instructions; the pointer temporaries of the parent-chain loop (matrix temps at
  sp+0x30/0x70/0xD0) are allocated to different registers (t4/a6 instead of a6/a5). Tried: local `xform` pointer, the scaled
  offset declared before/after the copy (the order in the file fixes the stack layout).
## fe/debugfe: `update__16cDebugMenuScreen` (98.9%)
Same instructions and control flow, same frame; only register choices differ in two cases. Playlist (case 11): retail
keeps `this + 0x8000` in s0 across the bxAudio() calls (and the first call's count in s1); ours recomputes the base
into a1 after each call. Network (case 12): retail holds the interface in a2 and builds `&networkOpt` after the first
store; ours uses a1 and hoists the address. Tried: a `count` local (helped: 96.6% to 96.7%), the up/down skips as
`(x +/- n + 15) % 15` (retail's folded 26/27/29), `bool` locals for the mNetConnState tests (retail tests them with
`xori`), numAI read before getMaxAIRiders, and a peeled `for` for the event retry (all needed for 98.9%).

## shape/cmn/shpgetoffset: swizzle offset code (partials)
- func_003B4338 (76.62%): the 8-bit offset. Same operations; what is left is register choice (retail copies both arguments with daddu first and keeps the terms in a3/a4). 2026-12-06: computing `lx` and `lo` first, then folding the block terms back into `y` and `x` and the product into `width`, moved it from 57% to 76.62%; func_003B42B0 next to it matched by writing `lo` before `lx`.
- func_003B43C0 (58%): the 16-bit offset (retail branches on page x < width / 128 with a delay-slot add). Same arithmetic; scheduling and registers differ.
- func_003B3E40 (80.9%) and func_003B4010 (79.8%): the shape pixel offset and pixel address. Logic checked branch by branch against the asm; retail keeps the shape pointer in s2 with x and y in s4/s5 and the working copies in s6/s7, and keeps a second copy of the type byte; our allocator numbers them differently and one block of the 0x60 (DXT) path is scheduled differently. Tried locals declared before/after the depth call, a ternary or an if for bpp (the ternary matches retail movn/movz).

## shape/cmn/shpsize: shape sizes (partials)
- `func_003B3CCC` (46.67%): retail is hand-written assembler like shpsubs func_003B3CD8 (the load comes before `jr ra`, with a nop in the delay slot); GCC always fills the delay slot with the load. The logic matches.

## shape/cmn/shpsubs: shape file helpers (partials)
- func_003B3CD8 (45%) and SHAPE_name (40%): retail is hand-written assembler (the assembler bgeu macro, an sltu with at, and the usw macro for the unaligned 4-byte name store, swr before swl, with a nop after the load). GCC emits the bounds check as sltu/bnez and a packed-int store as swl then swr, so the instruction order cannot match from C. The logic matches.
- func_003B3D40 (62%): same length and logic as retail (104 bytes); retail keeps an extra copy of the shape pointer in a1 and uses bnel with the type constant in v0, we put the constant in v1 and add one more addiu. Tried a plain while loop (55%), a do/while with the type test duplicated before the loop (62%). Retail facts (2026-12-06): the pointer being walked is in a1 (copied from a0 at entry and again in the loop), a0 is reused for the next pointer (`a0 = 0; movn a0, node + off, off`), the result is in a2, the 0x69 constant is reloaded in the loop instead of hoisted, the found code exists twice (once on a1, once on a0) and there is one return. Tried about 30 more forms in the scratchpad: inline next/find helpers, goto loops, do/while and while loops, the parameter reused as the next pointer or as the walking pointer, a separate `next` local, and different declaration orders. Reusing the parameter as `next` gives the a0/copy pattern but GCC then merges the two found blocks and uses a0 at entry; a separate `next` local keeps both blocks but puts it in a1.

- `set__Q24luno10cLunoTableRCQ24luno8cLunoVarT1` (94.18%): one more saved register than retail. Retail reuses the register holding `index` for the `&entry->Value` pointer once `index` is dead and fills the head-match delay slot with the hoisted constant 4. Tried: early returns vs a single exit, a prev/entry for-loop vs while, setIndex/setValue inlines, reference locals for the assigned slot, `prev` declared first.
| visualfx/punchfx | `render__8cPunchFX` | 83.31% | equivalent | Same instructions in the draw state setup; the sprite loop differs only in register allocation (retail keeps the three array pointers in s2/s1/s0 and the two UV addresses in s5/s4, reloads TheGraphicsMan into v0 at the end of the loop and fills the bgez delay slot with it; ours allocates the pointers in another order and loads the manager once more in the body). Tried: pointer-walking and indexed loops, up and down counters, do-while, declaration orders of size/uv0/uv1, a gm local. |
## shape/cmn/unpackf: DXT decoders (partial)
- decodeAlpha__FPUiiPCUci (83.1%): logic checked against the asm (DXT3 nibble expand into the top byte with 64-bit `long` read-modify-writes, DXT5 8-value or 6-value alpha table, 3-bit indices through the jump table). Retail keeps the six interpolated alphas in t-registers and the stride/row counters in a different set than ours (frame 0x20 against our 0x30, one more saved register), and retail schedules the DXT3 second `ld` after the first `sd` with a single 0xFFFFFF mask register. Tried: `*src++` reads, a copied input pointer, `dst += 2` steps in place of an offset.
- decodeRGB__FPUiiPCUc (89.13%): logic checked against the asm (565 endpoints widened in 64-bit lanes, `| 0x40204` rounding bits, 4-colour 5:3/3:5 or 3-colour average palette, alpha 0xFF000000, then each entry swapped to 1555 through an `unsigned short` read of its low half, rows unrolled with dst stepped by stride). Retail keeps the second endpoint in $a1 where ours puts it in $s0, which shifts the channel registers in both palette branches; the 1555 conversion schedules the `& 0x1F` before the shift. Tried: endpoint and palette store orders, declaring the endpoints first, six channel extraction orders, inline casts in the 3-colour sum, three forms of the 0x8000 OR (the `(short)` form gives the retail `addiu -0x8000`).

## render/ps2bezierman: `Init__13cPS2BezierMan` (99.67%)
The code is right. The only differences are `lui v0, 0x50` / `addiu a2, v0, 0x4a00` (and 0x4b80) in retail, against
`%hi/%lo(gBezierUvGrid6x6/8x8)`. Naming 0x504A00/0x504B80 in symbol_addrs.txt breaks the link: a rodata pointer
in asm/data/397A58.rodata.s then refers to `gBezierUvGrid6x6`, which splat leaves out of undefined_syms_auto.txt
(even after `configure.py -c`), so ld reports an undefined reference. The names stay in the C++ only until splat
defines them (or the .bss split gives them a home); then this matches through the raw-%hi/%lo rules.
| visualfx/avalanche | `renderLines__20tActiveAvalancheNode` | 99.88% | equivalent | Same instructions, registers and stack offsets up to 0xD0; retail's frame is 0x40 bigger (0x1D0 vs 0x190), so fSinCos's s/c slots sit at 0x110/0x114 instead of 0xD0/0xD4: one unused t4Matrix-sized slot after preRotate's saved offset. Tried: the copy-constructed rotation (PSP form), position declared first, the axis as a named local or a temporary, a named angle local. Unused locals are dropped, so a dummy can't fill it. 2026-12-09 (agent-1): an unused `t4Matrix` local in eamath.h's preRotate, between the saved offset and setRotation, makes renderLines match (the extra slot sits exactly there), but it breaks calcPose and calcLookVectorFromPitchAndHeading in camera/race/racealgorithms and the PSP t4mat::preRotate has no such local, so the slot is specific to renderLines. `*this = *this * old` in preRotate 89.55%; a separate rotation matrix copied into *this 90.89%. |
| visualfx/avalanche | `getFrameData__20tActiveAvalancheNodef` | 97.63% | equivalent | 2026-12-09 (was 96.20%): the emitter loop's time step as the PSP writes it, a ternary that repeats `time + cAvalanche::m_UpdateTimeStep * m_node->m_speed` in both the test and the chosen arm (the PSP calls UpdateTimeStep() twice), against a `last` local (the same with `last` written out); now 24 bytes short (was 28). Left:`this` in s0 instead of s1 (renames registers throughout) and three history-pointer stack slots in another order. Earlier notes: Same control flow, frame size and stack layout; register allocation only. Our inner emitter loop keeps the 30.0f constant in a callee-saved register (an extra fs7 save) where retail reloads it in the loop test, and `this` lands in s0 instead of s1, which renames registers throughout. Tried: do-while with an explicit precheck, while, for(;;) with a break, frameTime assigned in the test or carried between iterations (drops fs7 but CSEs the int frame), the test operands swapped, 30.0f * time, a local rate variable, passing true for the emitter's bool, one history pointer. The time/nextTime split (retail's mov.s fs3, fs0) needs nextTime as its own local. |
| visualfx/avalanche | `calculate__14tAvalancheNodeP10tAvalanche` | 98.41% | equivalent | Two causes. (1) Retail hoists the 0.5f of the history offset (`(position - lastPosition) / 2.0f`) into fs8 before the frame loop (so it saves fs8 and has a 0x3E0 frame); our build loads it in the loop (0x3D0 frame). A `float half = 0.5f` local before the loop gives the right frame and 99.50%, but sets it before the loop guard, so it isn't the source. (2) `velocity *= 1.0f - m_VelocityDamping; fixVelocity(velocity);` twice: our assembler moves operator*='s sqc2 into the jal delay slot; wrapping that asm in `.set push/.set noreorder` (as operator+= does) fixes both (98.92% with it), but it turns cRailslideMotion::getRailUpNorm from MATCH to 99.3%, so it is not applied (bulletin 193): the wrap would cost getRailUpNorm its match. Also left: the three hoisted inner-loop addresses (&position, &info, &sphere) come out in another order (same slots, other temp registers). Tried: `* 0.5f`, a temporary cWorldSphere (won't bind to the non-const reference), loop forms for the colour blend (the `k < i - lastColourFrame` form matches) |
| visualfx/dynamicsprayfx | `func_002DFE88__15cDynamicSprayFX` | 99.49% | equivalent | Only the 1.0 of the three clamps: retail keeps it in its own temporary (ft3) and the `across` value in ft4; ours folds it into the saved 1.0 (fs0) one register lower. The chance is `braking < clamp(carve) ? clamp(carve) : braking` with the clamp evaluated twice, as retail does (a single local gives 83%, `>?` 79%). Tried: if/else, ternary and minf forms of the `across` cap (99.26-99.49%). DevvyDont's body only matches with a fake `if (self)` branch. |
| visualfx/dynamicsprayfx | `func_002E02B8__15cDynamicSprayFX` | 97.73% | equivalent | All 25 float constants and the carve/brake and off paths match apart from two register swaps (s6/s7 for `&position` and the 0xE8 stride; fv0/fv1 for B8 and 1250.0). The gap is the landing loop: retail counts it up (`slti s7, 2`) and hoists 2.52 and 1.0 into fs9/fs0, so its two `<= 1.0` clamps compare against fs0 and preset a fresh 1.0 (`bc1tl`); ours turns the loop into a down-counter, leaves 2.52 in the loop and shares one unhoisted 1.0 between the clamps and the second jitter. Tried: preset, if/else and ternary clamps, do-while, unsigned, `<= 1`, `!= 2` and short counters, one function-scope `i` for both loops, `cps2kph(70)` for 2.52, and removing the jitter, scale or velocity block (the loop stays reversed every time). In the brake branch `FXRand(1.0f) * 200.0f` (not `FXRand(200.0f)`) keeps 200.0 out of a saved register, as retail does. |
| visualfx/renderstateman | `update__15cRenderStateMan19eRenderStateQueryIdfff` | 89.83% | equivalent | Same logic and calls; the differences are register allocation and frame size (ours saves s6/s7, frame 0x360 vs 0x330), the early `id >= eRSCamera0` return (retail beqzl), the in-tunnel blend (retail keeps &m_inTunnel in a0 and picks between x*0.9 and x*0.9+0.1), the patch-resource inline (retail `andi 0xFF` on the RID, ours lbu) and the air-predictor bracket (retail max.s/min.s). Tried: reference/pointer/temporary forms of the tunnel blend (all 89.15% or worse), holding m_state[id] in a reference |
| fe/ovstatelodge | `setupRidersBest__19cFEStateCareerStats` | 98.50% | equivalent | Every instruction matches; the only difference is the gp-relative load of the 0.01f constant (retail `-0x5548(gp)` = 0x0049DBA8, ours `[.lit4]+0x4(gp)`), value identical (0x3C23D70A). The constant sits in a separate _Unknown lit4 unit. |
## ai/rider: `OnEndObjectUse__6cRideri` (92.79%)
Same behaviour; only the illegal-bolt loop differs. Retail computes the profile slot pointer
(`index >= 0 ? &Unknown290[index] : 0`) in v0 with a `b` over the null arm, and fills the two `continue` branches
with branch-likely `s3--` from the loop bottom. Ours sets the first func_0030E9E0 call's a1/a2, and a3 = 0, before
the test, so the null arm has no branch and the delay slots fill differently (8 bytes shorter). The same expression
matches in func_0011BBE8. Tried: if/else for the pointer, the pointer inline in the condition, a bool local, the
`continue` form, and a count-down loop (92.50%).
2026-12-06: `career->findSlot(bolt->BoltID)` (as a local or in the condition) gives the same code. Retail keeps the
index and the slot pointer in one register (v0), which stops the post-reload jump pass from hoisting the null
assignment; ours has them in v1 and a3, so it is hoisted. Register allocation, not source shape.

## sound/ssxAudio: `LoadMixes__9cSSXAudio` (96.68%)
Same instructions, stack slots and constants. Retail spills the hoisted `&mAudioMixes[0].musicLevel` to
`paLevel`-style addresses through a0/v0 in a different order in the prologue, and each `mAudioMixes[mNumAudioMixes].x =
value` store puts the index in v1 and the value in v0 (ours swaps them). Tried: `value` at function or loop scope, the
config-file object declared before `mNumAudioMixes = 0` (94.82%), a per-branch copy of `value`.
## online/sharedloginman: `func_00266578__Fi` (88.39%)

The memory card error mapper: a switch on D_004A33D4 (the request) and, inside, one on the error code (-2 to -8) giving a
result code (3 when unknown). Same switch tables and values as retail, but retail shares its tails (one `return 4`, one
`return 9`, one `return 3`, reached by jumps from several states) and tests with branches, where ours makes separate
returns or movn/movz conditional moves. Tried: nested switches everywhere, `if` chains, `!=` forms for the -2 test, and
`break` vs `return 3` for the default states 1/3/10.

2026-12-09, 76.69% -> 88.39%: every state whose inner switch falls through to 3 now ends with `break;` (to the
function's single `return 3`) instead of its own `return 3;`. Case 8 keeps `return 0x11;`. Still different: retail
cross-jumps the shared `if (error == -2) return 9; return 3;` tail of case 2 from later states and tests -2 with
`bne` to the shared 3, where ours tests it with `beq` to the 9 and jumps to the 3 (ours is 448 bytes, retail 432).
Tried: one `int result = 3` with a single `return result` (47.5%), `default:` labels inside the inner switches
(76.7%, or 71.8% with default first), `if (error != -2) break;` for case 9 (no change), and listing `case -2` before
`case -4` in the two-case switches (72.9-81.3%).

| _Unknown/func_00236250 | `gainFocus__18cGFUserSelectStatei` | 93.55% | equivalent | Same calls and stores. Retail stores the startupFlag register into mOverlayDone inside `if (startupFlag == 1)` and rematerialises 1 for the compare; ours keeps a constant 1 in a saved register, which shifts the register allocation (and the frame by 0x10). Tried `= startupFlag`, `= true`, testing mMode instead, and a switch for the mode (the switch fixed the signed range test). |
| _Unknown/func_00296088 | `CollisionSound__9cSSXAudioPC6cRiderP15tInstanceRecordi` | 98.91% | equivalent | Only register allocation: the clamp constant 127 and the instance's sound table swap a2/t1 (a5), and the fallback select comes out as movz instead of movn. Tried the fallback as an if in both directions and as a ternary, and loading the table before the clamp. |
| _Unknown/cUIThing_ctor | `__8cUIThing` (and `__Q28cUIThing10tAttrThing`) | not attempted in source | - | Both match with an inline `tAttrThing()` that sets mOrientation, mActive, mEnabled, mVisible = 1 and mPivot = 9 (the rest 0), as #pragma implementation copies of ui/uithing.h. But adding that constructor makes cUIThing(cUIScreen*, cUIThing*) in ui/uithing stop matching (it would run it too), so it is left out for now. |
| inline/rider_140738 | `__11cRiderState` | missing | equivalent | The constructor is now the implicit one: PatchRID and IntersectRIDList are tInvalidResourceID (whose constructor stores -1), which gives retail's array-constructor loop, and synthesizing it where cRider::cRider first needs it is why that calls it instead of inlining it (cRider::cRider matches). The objdiff build of inline/rider_140738 doesn't emit it because nothing in that unit uses the constructor. |
| object/flexrailnode | `updateNodes__15cSpringRailNode` | 99.17% | equivalent | Only the last loop's vector temporaries sit one slot (0x10) higher than retail, which makes the frame 0x110 against 0x100; a few registers follow. The first three loops match once `accel` is `t4Vector[8]` and one vector holds the angular step and then the summed rotation (retail shares sp+0x80). Tried: inline `~V`, a named direction, a named `V + V % rotation`, `!(...) * length`, `v += v % rotation`, rotation declared at the top |
| object/instancenode | `buildMeshMat__13cInstanceNodePC15tInstanceRecordiR8t4Matrix` | 99.15% | equivalent | Only stack slots in the parent walk differ. Retail multiplies `transform * scaled` (the reverse of vector.h's animscalemult, which puts the parent first) and passes both that product and the final `transform * root` through an extra 0x40 temporary, as an inline returning a matrix would; the explicit scaled-matrix code here has no such temporary. Tried: animscalemult (98.21%, product reversed), named result matrices. The parent index reuses `mesh` (retail keeps both in s0) 2026-12-10 (agent-1): the PSP's `animscalemult(const t4Matrix& local, const t4Vector& scale, const t4Matrix& m)` overload (returns m * scaled local) as a static inline in the parent walk: 98.25%, also with a named chained local (DevvyDont). |
| object/instancenode | `__13cDeadFadeNodeiP15tInstanceRecordP17tMakeDeadFadeDataP13cInstanceNode` | 99.38% | equivalent | Identical but for one instruction position: at the end of the parent-mesh branch of the matrix loop, retail keeps the last `sqc2` of the multiply before the `b` and leaves a nop in the delay slot; ours moves the store into the delay slot. Data is copied as a tMakeDeadData (the first 0xC bytes of the fade data, as retail's ldl/sdl copy shows) 2026-12-10 (agent-1): the PSP's `t4Vector(s, s, s, 1.0f)` scale 99.38%. cInstanceNode::makeAnimMats has the same inline loop and matches, so a noreorder store in t4Matrix::operator* is unlikely. |
| fe/ovstatehud | `renderFinishMessage__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPQ213cOVStateHUD1P13tHUDRiderInfoib` | 95.50% | equivalent | Same instructions and constants. Retail multiplies size by elemScale into fv0/fv1 and loads the two pivot bytes (`lb a6`/`lb a5`) after the size stores, next to the calcElemPos jal; ours swaps fv0/fv1 and schedules the `lb`s between the multiplies. Tried y-before-x (93.8%) and an inline `scaleSize(t2Vector&, const t2Vector&)` helper (no change). |
| fe/ovstatehud | `renderUberChar__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPQ213cOVStateHUD1P13tHUDRiderInfoiiR8t2VectorRC8t2Vectorii` | 90.93% | equivalent | Same size and frame. Register allocation differs: retail keeps `mode` in s8 and spills &colour, ours spills mode; in the inlined glow, retail copies the glow colour before the position and size copies. Tried: defs[element] in place of a def pointer (84.9%), a separate `under = layer - 1` (86.9%) and `bkgdElement = element + 1` (90.9%). |
| util/menu | `render__21cUnknownGraphMenuItemRC5tRect` | 97.05% | equivalent | Same instructions, size and frame layout apart from one register: GCC keeps `%hi(kGraphLineColor)` (the curve colour) in s7 from early in the function, which costs an extra saved register (frame 0x1F0 vs 0x1E0) and shifts a few registers in the curve block. Tried: setGraphColour for the box colour too (91.5%). Block-scoped uv/position (sharing retail's sp+0x110 slot) and the const tARGB& helper (colour reloaded after the draw-layer store) got it from 81% to 97%. |
2026-12-06: eight while/for forms with `cur != 0 && !(key < cur->mKey)` as the loop condition and the step through
`(*link)->mHashLink` or `cur->mHashLink`: 72.97-78.91%, none better.

## fe/festatenetmainmenu: func_001C3310__13cFEStateStats (99.55%)
Logic and frame match (0x110). Only the order of two argument-address spills differs: retail stores &value (sp+0x60)
to 0x6C(sp) first and &rank (sp+0x64) to 0x68(sp) second; ours stores them the other way round. Tried: explicit
pointer locals for both or for one (hoists the addiu out of the loop, 89-96%), a struct holding both (frame grows to 0x120).
## fe/festatenetmainmenu: onWidgetEvent__13cFEStateStatsP8cUIThingUi (90.34%)

- **Best:** 90.34% (`scripts/check_func.py fe/festatenetmainmenu onWidgetEvent__13cFEStateStatsP8cUIThingUi`).
- **Differs:** logic matches. Retail keeps `this` in s3 and the widget in s2 (we swap s3/s4 with the loop counter). In
  case 1 the "event_hl" branch jumps into the "course_hl" branch's GetHashValue32/getObjectByHashName/setVisible tail
  (a0 loaded in the delay slot), while in case 2 the two highlight hides stay separate; ours inlines the event_hl pair
  and merges case 2 differently (24 bytes short in total).
- **Tried:** a shared `const char* highlight` (88.7%, loads it through v0 and puts the shared tail after the loop),
  testing CourseList first with the loop in the if (71%), chained getObjectByHashName()->setVisible (82%).

## ai/motion/handplantmotion: init__16cHandplantMotionfRC14tIntersectInfo (97.97%)

- **Best:** 97.97% (`scripts/check_func.py ai/motion/handplantmotion init__16cHandplantMotionfRC14tIntersectInfo`).
- **Now:** uses the inline `tquat::invert` and `tquat::getAngleAxis` (include/vector.h, eamath.h): 97.65% to 97.75%, then 97.97% with invert filling a tquat w first. An invert returning tQuaternion (97.2%) or building a copy and then negating it (97.1%) is worse.
- **Differs:** logic and instructions match apart from the conjugate of `Orientation.Q` (PSP `tquat::invert`).
  Retail builds it in a temporary (copies w, x, y, z, then stores the negated x, y, z again) and copies that to
  the multiply operand, as an inline returning a tQuaternion would; our named local gets its own stack slot, so
  the frame is 0x10 bigger (0xF0) and the later slots shift. The HeadSkelIndex load also swaps registers.
- **Tried:** the local in a block scope, a copy through `tQuaternion(const tquat&)`, an indexed and a pointer
  form for the skeleton pose. A PS2 `tquat::invert` inline would need a declaration in include/vector.h.
## ai/control/wipeoutcontrol: updateLaunch__15cWipeoutControl (96.35%)

- **Best:** 96.35% (`scripts/check_func.py ai/control/wipeoutcontrol updateLaunch__15cWipeoutControl`).
- **Now:** uses the inline `tquat::invert` (include/vector.h): 90.79% to 94.60%, then 96.35% with invert filling a tquat w first (x, y, z, w order: 94.9%). Returning tQuaternion gives 94.7% but costs alignRiderAxis and cHandplantMotion::init.
- **Differs:** same logic, calls and stores. As in cHandplantMotion::init, retail builds the conjugate of the pose
  quaternion (PSP `tquat::invert`) in a temporary (copy w, x, y, z, then store the negated x, y, z) and copies
  it to the multiply operand; our named tQuaternion local takes its own slot, so the frame is 0x10 bigger and
  the later slots shift. The velocity math is written out twice (the PSP calls cWipeoutControl::calcVelFromAnim
  for the board): the rider copy initialises vel/diff/spin/angVel and the board copy assigns them, which gives
  the extra stores retail has.
- **Tried:** calcVelFromAnim as an inline member (92.88%, but without those stores), the clip time in a local.
  Likely fix: a PS2 `tquat::invert() const` inline in include/vector.h returning a tQuaternion by value.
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


## _Unknown/func_00329DC8: `GetMaskBoundBox__C16cRiderSphereTreeR8t4VectorT1` (95.97%)

Same logic (min/max start at +-1e10 with w = 1; the bounding sphere when sphMask is 0, else each masked sphere's
+-radius). Retail keeps one 0x40 frame with the radius vector rebuilt at sp+0x10 for each use and the running
vector at sp+0; ours uses 0x50 bytes and other slots, and stores the first vector's x/z in the other order. Tried
separate radius/lo/hi locals (93.34%), one reused temporary with inline radius temporaries (95.97%), and the
chained assignment in both directions.
## object/meshanimnode: render__13cMeshAnimNode (96.33%)

- **Best:** 96.33% (`scripts/check_func.py object/meshanimnode render__13cMeshAnimNode`).
- **Differs:** same instructions in the same order, only the register numbering of the texture check: retail keeps
  `this` in t4, the material count in a7 and the counter in a6, ours `this` in a4, the count in t4 and the counter in
  a7, which also swaps the two 0xFF/-0x100 constant registers of the inlined cWorld::isValidResouce.
- **Tried:** the count in the loop condition (94.49%), a local for the model or its material block (96.33% / 94.49%),
  an instance local (94.76%), the matrix array declared first (91%), the texture index or the world in a local, the
  resource ID fields in the other order (92.56%).
| ai/rider | `alignRiderAxis__6cRiderRC8t4VectorT1ff` | 97.85% | equivalent | Same calls and maths (prerotateto onto the axis, prerotate by -fATan2 of the inverse-rotated velocity, delta = target * Q.invert(), getAngleAxis, fMin(maxAngle, angle * blend) / 60, Q = turn * Q). Two diffs left: blend and maxAngle sit in swapped saved registers, and retail builds the final turn w-first in a temporary and copies it. The w-first tquat::setAxisAngle (animation/animmodel.h) took it from 97.56% to 97.85%; the `*this = tQuaternion(...)` form reaches 98.5% but costs cRider::OnStartObjectUse its match. |
| ai/control/boardpresscontrol | `checkForWipeout__18cBoardPressControlRC14tBoardPressCmd` | 94.66% | equivalent | Retail loads the 1/31 literal again for getBoardPivot (a second .lit4 entry); ours reuses the register from getBoardPress, which shifts float and argument register allocation through the middle of the function (the rider pointer is a3, not a1). Tried: `>?`/if/`0.0f >?` floors, a rider local, explicit BoardPress/BoardPivot maths instead of the inlines, a BalanceSec local, if-forms of the min clamps, and statement orders (see below) |
| _Unknown/func_00395288 | `__15cPS2GraphicsMan` | 91.19% | equivalent | The body is empty; the diff is in the compiler-made member array construction. Retail constructs arrays of 12, 8, 2, 2 and 4 elements (the t4Matrix view stack Unknown10E0, ProjTextures, Unknown5930, an unplaced one, ViewportStack); ours builds only 12, 8, 2, 4. The missing 2-element array of a type with a constructor lies somewhere between 0x5930 and 0x6D20. Ruled out: Unknown59B0 is tUnknownScissor (no constructor); the gaps Unknown5ACC and Unknown6B30 have no accesses that settle their type |
| render/ps2bezierman | `func_0038D448__13cPS2BezierManiPCiPC18tUnknownPatchEntryiRPUl` | 93.71% | equivalent | Same instructions. Retail loads entry->Flag after the loop's first NumProjTextures test (hoisted out of the body); ours loads it first, which shifts the saved-register order. In the queued packet the address and copy registers differ (v0/v1/a0). Tried: the cached pointer inside the loop or inline in p[13] (not hoisted, 83.8-87.6%), the queue index as a separate statement or local (89.2-89.5%), the uncached OR on the element (90.8%), and the draw-state update with its operands the other way round (91.4%) |
| _Unknown/func_002ADDE0 | `MONITOR_DestroyAll__8cMonitorPM11cControllerFP11cControllerR11cControllerP16cMonitorInstance_i` | 96.19% | equivalent | Only the loop counter: retail counts i up with a signed compare (slti 48); an int counter is reversed into a down-count (92.33%), so the counter is unsigned (sltiu). The callback copy and bool come from the PSP inline cMonitorInstance::Calls(callback), which takes it by value; adding Calls to the locked sound/monitor.h gives 91.52%. Tried: while, <= 47, a sizeof bound, a continue form, a pointer counter, an index or reference local, and static inline helpers |
| _Unknown/func_002C29D0 | `func_002C29D0__FPFPv_vPvi` | 95.74% | equivalent | Same calls, stores and results. Retail does not thread the failed stack allocation past the final `if (!thread->Stack)` (it branches to the reload at 0x88) and keeps the reloaded Stack in a0, so the inlined free re-tests a0 without a load; ours jumps straight to the `if (thread)` test and reloads Stack into a0 there. Tried: an inline destroy helper (second half of func_002C2AA8, and all of it), a single `return thread` with `thread = 0`, and the test inverted (`if (thread->Stack) return thread;`). |
| _Unknown/FocusCallback___cl | `__cl__C13FocusCallbackRCQ24nash4CellRCQ24nash7CellKey` | 96.58% | equivalent | Same instructions and size. Retail hoists numboxes out of a loop with its test at the top, and adds i*32 to boxes with the other operand order (a0 vs v1); our goto loop reloads numboxes each pass and branches past the hit block. A for or while loop gets rotated (86-94%). Tried: continue and break forms, an IsNear helper, a numboxes local, and the near branch inverted |
| render/ps2graphicsman | `__12cPS2GridMeshiiP15cPS2GraphicsMani` | 80.18% | equivalent | Same stores and calls. Retail stores the members in the order m_iStripLen, m_pGfxMan, Scale, PackScale, m_iWidth, m_iHeight, m_iNumStrip, and stores Unknown1AC[1] and Unknown1B4[0] as soon as it computes them, then reloads Unknown1B4[0] for the first func_00386128 call (4 bytes longer). Ours keeps them in registers and stores them after Unknown1B4[1]/mbOK. Tried: an initializer list (72.70%), several assignment orders (72.55-72.70%), SetScale (58.16%), an else branch instead of the early return, a local mem pointer (best, 80.18%), Unknown1B4[0] from Unknown1AC[1] |

- **Also tried (2026-12-09, agent-1):** the PSP builds the ID with a `tResourceID(unsigned int section, unsigned int index)` constructor (body: m_Section = section; m_Index = index); added to wscriptman.h it gives 96.45% as a local, through a material local or as the call argument (not kept: too small for a header change); a material local alone 96.33%.

## visualfx/worldlightman: GetIntensity__14cWorldLightManRC8t4VectorRC12tLightRecord (99.48%)

- **Best:** 99.48% (`scripts/check_func.py visualfx/worldlightman GetIntensity__14cWorldLightManRC8t4VectorRC12tLightRecord`).
- **Differs:** one register. On the point-light path retail keeps distanceScale in $f6, ours in $f5 (three
  instructions). The spot path matches. The trailing nop is padding.
- **Shape:** the PSP build calls cGraphicsMan::adjustDistanceIntensity, getIntensityInv and calcLightPowf (plus
  ipowf); the PS2 inlines all four (render/graphicsman.h). Retail multiplies by 1/(fadeEnd - fadeStart) and uses
  the >= spelling of the cosine tests.
- **Tried:** the PSP single-expression intensity (99.31%), split multiplies (99.44%), a separate decay local
  (99.31%), function-scope temporaries (97.64%), point case before spot (53.15%), early-return point case (99.48%),
  single-exit calcLightPowf (95.55%) and ipowf (93.74%).

## ai/control/boardpresscontrol: checkForWipeout__18cBoardPressControlRC14tBoardPressCmd (94.66%)

- **Best:** 94.66% (`scripts/check_func.py ai/control/boardpresscontrol checkForWipeout__18cBoardPressControlRC14tBoardPressCmd`);
  same behaviour.
- **Differs:** retail has two .lit4 entries for 1/31 (gp-0x7628 for getBoardPress, gp-0x7624 for getBoardPivot)
  and loads the second inside the BalanceSec > 1 branch. Ours loads 1/31 once and keeps it in a register for the
  pivot, so the float and argument registers are allocated differently from there on: the rider pointer ends up in
  a3 instead of a1, and the second graph pointer in a0 instead of v1. Retail also floors the press with max.s.
- **Tried:** `press >? 0.0f` (max.s, but BalanceSec is then loaded earlier: 90.71%), `0.0f >? press` (90.71%),
  `if (press < 0.0f) press = 0.0f` (best, 94.66%), a `cRider* rider = this` local (86.53-88.13%), a ternary for the
  kPM_Tail negation (88.26%), explicit `cmd.BoardPress/BoardPivot * (1.0f / 31.0f)` instead of the inlines (no
  change), a BalanceSec local (91.10%), if-forms of the two min clamps (91.23-92.38%), `0.5f < stick` (no change),
  and computing the pivot before the stick local (no change). Computing ~Velocity before copying Pos into the
  tCollideInfo is retail's order (86.10% -> 90.71%).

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

| sharedfileio/sharedfileio | `SFIOGetNumDevices` | 77.9% | equivalent | Same loop. Retail zeroes count, then copies it into device (daddu a1, a2); ours zeroes both separately. Tried: count = 0 at the declaration, device = count = 0 2026-12-06: eight more forms (device = count in the for init, separate inits in either order, do/while, `count += (bit != 0)`, unsigned and short counters, count = device) all zero both registers separately; cse folds the copy every time. Seven more: an empty `do {} while (0);` between the two inits or before the `for`, the whole loop inside a `do {} while (0)`, and `count += (devices >> device) & 1` (shorter code) change nothing in the two zeroing instructions. `_SLoginStepCurrentStartup` has the same leftover (loop counter copied from the zeroed result), so it is one idiom of this library. A copy written in the source (`device = count`) is folded by cse1, by gcse across a join label and by cse2, so the copy is made by a later pass or the zero is not a plain constant in the original. Checked without result: cse_set_around_loop (cse.c), combine_movables and the reversal code (loop.c). 2026-12-08: `count = 0; device = count` and `count = device = 0` (78.2%) don't give retail's copy of count into device. |
| tagfile/tagfile | `_TagFileAddTagToMap` | 91.3% | equivalent | Same stores and result. Retail copies the entry pointer with a daddu and reloads _TagFileData after storing the value at +0xC; ours keeps it in a register. Tried: a pointer-typed value field (no change). 2026-12-06: the reload position is an alias rule: GCC 2.95 lets a struct-member store through a pointer skip a fixed-address scalar like `_TagFileData`, so retail's store at +0xC is not a member store. With `memcpy(&entry->unk0C, value, 4)` or a cast (`*(int*)&entry->unk0C`) the reload moves after the store as in retail, but the registers shift (67.8%). The `daddu a3, v0` copy at the join stays unexplained: a second variable copied after the `if` is removed by copy propagation; also tried an index variable and reassigning `entry` inside the `if` (78.8%) |
| tagfile/tagfile | `TagFileProcess` | 97.7% | equivalent | Same state machine, calls and results. Retail loads `*state` again for the `!= 2` test after the `== 0` test; ours keeps the first load. Tried: an if chain for the open step's error (89.5%; the switch fixed the layout), store order of the reset. 2026-12-06: the real difference is the scheduler: ours moves the first `*state` load above `error = v0` (so the load lands in v1 and the second load is dropped), retail keeps source order (load in v0). An empty `do {} while (0);` between the call and the test (a compiled-out assert would look like this) pins the order and gives 99.48%, but its loop note aligns the next label and adds one nop retail does not have, so it is not the answer and was not kept. Also tried: nested ifs, comma expression, `state[0]`, a switch on `*state`, the loop around the call alone (same nop), around the size check and call (97.1%), around both checks (97.6%), around everything (96.1%), and the rest of the function in `do { ... break; } while (0)` (loop pass hoists constants, frame grows) |
| dirtysock/dirtyelf | `_DirtyElfRelocateSection` | 90.5% | equivalent | Same R_MIPS_32/26/HI16/LO16 handling, import remap and HI16 queue (31 entries). Register allocation and the placement of the loop increments differ. One try |
| dirtysock/lobbyapi | `LobbyApiUpdate` | 99.38% | equivalent | Same instructions as retail (6300 bytes plus the trailing alignment nop). The only rows check_func flags are relocations: the string literals (our `[.sdata]+N` at the same addresses as retail's D_004A48xx, based at 0x4A4870) and two `lui s5, 0x4a` that retail leaves raw (a %hi shared by two paths) against our `%hi([.sdata])`. match_rules only pairs a raw lui with a named symbol, as for fe/ovstatenewrecord onGainTransition (#5189). DevvyDont port, first try |
| _UnknownLib/func_003B5158 | `SNDSYSI_init__FPvii` | 97.4% | equivalent | Same install check, heap set-up, getopts/setopts, chan and banklist allocation, platform init with its failure path and srcchancfg3d table. Only the li 0x7F for Unknown175 is scheduled before the Unknown330 store instead of after it. Tried: every order of the four stores after SNDSYS_leavecritical, unsigned or volatile field types, a void* Unknown330, a local SNDGLOBALSTATE pointer (91.1%) |
| sharedlogin/sharedlogin | `_SLoginStepCurrentStartup` | 97.4% | equivalent | Same step reset, step copy into `previous`, empty three-pass loop and switch. Retail reuses the `result` register (a1) for the loop counter; ours gives the counter its own register. Tried: loop before the copy (80.0%), loop before `step.current = 4` (78.3%), while loop, signed counter (94.9%), declaration order (no change). 2026-12-06: seven more loop forms (`result == 0` in the condition in either order, `result = 0` or a `result != 0` break in the body, do/while, `i = result` in the init) give the same code; see `SFIOGetNumDevices`, which has the same copy of a zeroed register into the counter. |
| realcore/codec/cmn/unpack | `unpackz` | 82.4% | equivalent | Same 0xFB check and RefPack (0x10/0x90) decode; the other formats (0x18, 0x1C, 0x46, 0x98, 0x9E) are compiled out. Retail keeps every empty case label in the compare tree; our build drops 0x1C and 0x9E. Tried: each case on its own, other case orders, `default: break` (no change), `default: len = 0` (83.5%, but bigger), `default: return 0` (70.5%). 2026-12-08: `len = 0` in the 0x1C/0x9E case or in all three empty cases (79%, 208 bytes, the store stays), `len = len` (no change), `return len` there (67%), and moving the 0x1C/0x9E group before 0x18 or after 0x46 (no change) |
| realcore/file/cmn/locatbig | `BIG_locateentryz` | 99.1% | equivalent | Same code; in the index loop retail computes the name address (entry + offsetbytes + sizebytes) before copying entry + offsetbytes to its own register, ours copies first. Tried for/while, i++ placement, compare order, a fields variable and several spellings of the name address 2026-12-10 (agent-1, now 99.14%): DevvyDont's early return on a null size, i reused for the strlen, and a signed 64-bit getm64: all 99.14%. |
| lib/spch/spchevnt | `iSPCH_ClearEvent` | 99.24% | equivalent | Register names only: retail keeps the D_0044FFF8 base in a5 and slot*4 in a4, ours the other way round. Same instructions otherwise. Needs `int next = -1` (the -1 stores reuse it), `while (next != -1)` with a separate `(unsigned)next >= 16` break (a combined test folds the -1 check away), `active != 0` as the main branch, and `voices[next].active = 0` before `next = voices[next].next`. Tried: slot as unsigned int / unsigned char, declaration order, slot = 0 up front |
| lib/spch/spchbank | `iSPCH_SetCycleBits` | 99.76% | equivalent | Same loads, divides and bit loop. Retail computes r*width twice (written as `(r + 1) * width`, which got it from 84%), then forms the bitmap pointer as `(first >> 3) + 1` added to data after the `remaining > 0` test; ours does the +1 before the test and adds in the other operand order (one addiu/addu pair). Tried: the pointer inside the if (80.41%), a byte local (89.43%), `&data[(first >> 3) + 1]`, `data + 1 + (first >> 3)` and `(first >> 3) + 1 + data` (95.41%), `data + (first >> 3) + 1` (best) 2026-12-08: computing `first = (first >> 3) + 1` before the remaining test and `p = data + first` inside it gives 99.76%; only the final addu's operand order differs (data + first, first + data, &first[data] and an unsigned add are the same). |
| lib/spch/spchpick | `iSPCH_CheckTemplateSample` | 97.50% | equivalent | Register names only: retail builds the bitmap pointer in a3 (width's register), and ours uses a1 (the slot's). Tried: col += width*row (84% -> 97.5%), the width read at the top, an inline helper shared with iSPCH_SampleExists's shape, and the order of the n and p statements |
| lib/spch/spchsamp | `iSPCH_GetSampleSizeData` | 94.28% | equivalent | Same code and size. Retail keeps the slot pointer in t2 and out+0xC in t3 (ours swaps them), stores out->ids[3] before the other initial stores, and adds the row offset as rec + off. Tried: the rec/base split (85% -> 94%), the end and start products split into two statements, the order of the initial stores and declarations, and rec = rec + off vs off + rec |
| lib/spch/spchpick | `iSPCH_SentenceIsContextMatch` | 95.09% | equivalent | Same code and size. Retail keeps the loop counter in a3 and the middle triple byte in t0, and ours swaps them. Retail also computes the words pointer before the count > 0 guard. Tried: a do-while under count > 0 with the triple stored after the loop (41% -> 85%), the pointer copy inside the guard (95%), declaration orders, and for-loop forms (48%) |
| lib/spch/spchpick | `iSPCH_SaveChosenSentence` | 92.31% | equivalent | Same stores and loops. In the entry-copy loop, retail walks the entries with a pointer biased to the third short (stores at -4/-2/0) and a countdown copy of the count, loads STATE.w8 only after the count test, and has no second guard; ours tests the count twice. Tried: do-while countdowns with index or pointer walks (85-88%), an unsigned count (78-85%), and dropping the if around the loop (62-87%) |
| lib/spch/spchevnt | `iSPCH_AddEvent` | 95.23% | equivalent | Same code and size. In the linked branch retail builds the voice-state base in a3 and reads a[slot] into a2 (ours uses a2/a1), and it lays out the level load as one lhu per branch with two jumps where ours joins first. Tried: the bounds check as && (branchy, 91.7%), & and a ternary (87-93%), good = a < 16 then cleared when b >= 16 (95.2%), one call per branch, the level as int/unsigned short/sound pointer, an unsigned slot, declaration orders, and the bank search in pointer vs indexed form (88.9% -> 93.7%) |
| lib/spch/spchpick | `iSPCH_MatchSample` | 84.66% | equivalent | Same logic, 16 bytes short. Retail keeps the shift constant 1 in s4 for the whole iteration and copies it into ok (daddu s1, s4, then movz/movn), and so runs out of saved registers: vals stays in a2 and is saved around the iSPCH_GetGlobalMatchParmsArray call with n. Ours folds the 1 into immediates and an sltiu, and keeps vals in a saved register. Tried: a do-while with a mask pointer (68% -> 79%), 0xFFFFFFFC vs ~3 and the word-address grouping (83%), one shared bit & m test for the words and vals paths (85%), an int one = 1 local for the shift and the ok stores, unsigned bit and int id, and moving ok = 0 |
| lib/spch/spchbank | `SPCH_AddBank` | 96.94% | equivalent | Same logic, 4 bytes short. The slot-data check loop holds count and i in swapped registers (retail a1/a0), and retail builds the bitmap byte pointer as ((start >> 3) + 1) + bm where ours adds bm first. Tried: one exit through result (71% -> 89%), bit and byte computed before the count > 0 test and end as (r + 1) * width / n (97%), the pointer as bm + ((start >> 3) + 1), &bm[...], a byte local and (start >> 3) + 1 + bm, p++ before the loop and (p + 1)[i], and a count local |
| lib/spch/spchpick | `iSPCH_ChooseSentenceIteratively` | 98.25% | equivalent | Same logic and branches, 4 bytes short (only the trailing alignment nop). Registers only: retail keeps done in s8 and limit in s7 (ours the reverse), the inlined iSPCH_SentenceLength sum and buf pointer in s3/s2 (ours s2/s3), and loads count before start for the entry end (ours start first). Tried: indexed and pointer entry access, end held before the increment (what gave retail loop shape), for/break and while forms, swapped stop/wrapped/done/total declarations, limit compare forms, a local for the percent, count + start order. |
| lib/spch/spchpick | `iSPCH_TestMatchParms` | 89.79% | equivalent | Same logic and branches, 12 bytes short. Retail runs out of saved registers: it holds the pattern offsets pointer (rec + 8) in s8 and keeps q and ok in t4/t5, saving them around the iSPCH_GetSampleSizeData call (sq/lq); ours keeps q in s8, needs no spill and has a 0x10 smaller frame. Tried: a separate index for the word-clear loop (kept), block-scoped loop variables, an `unsigned char* hdr` local (outside and inside the retry loop, which gives the frame size but spills hdr to the stack), byte-pointer and pointer-arithmetic forms for the offset read, an entry pointer for q->entries[i]. |
| lib/spch/spchpick | `iSPCH_MakeSampleRequests` | 95.00% | equivalent | Same logic, 4 bytes long. Retail sets v0 = 0 before the callback check and branches straight to the shared epilogue; ours branches around a `b` with the 0 in its delay slot. Otherwise registers and store order only: the bitmap byte address is added in the other operand order, and the callback info stores (id/length, and the key/value loads before the call) use different temporaries. Tried: one result variable for both returns (it moves to s8), a goto to a shared end, early and late `return 0` forms, a ternary, a counted for loop (kept, it gives retail loop counter), a do/while with a pointer, a separate byte index (kept) and the bitmap address written without SLOT_DATA, several store orders. |
| fe/festatememcard | `onPopupEvent__15cFEStateMemCardP8cUIStateUi` | 99.84% | equivalent | Same code and size; registers only. The constant 1 for mIsRetryPressed, loaded in the beqz delay slot after the xori, is in v1 in retail and v0 in ours. Tried: an if/else on event == 0x10 (94%), a switch on event (83-87%), early returns (87-94%), a bool retry local stored or tested (91-95%), the cancelled bool form used here (99.84% once the callees carry their member names), int and xor forms of it, !cancelled and a retry = true local as the stored value, declaring it at the top, a >= / <= range and a nested type check. 2026-12-06: eleven more forms of the retry branch (if/else either way round, early return, switch, `bool retry`, `int retry`, `!cancelled`): 87-98%, none better. |
| sound/speechsys | `func_002B04D8__15cSpeechInstancei` | 99.12% | equivalent | Same code and size; registers and load order only. Before the three unknownSlot1 calls retail holds the cSpeechSys pointer in t0 (ours a3) and loads request->mOffset before mStream and Unknown8CC. Tried: a non-const request, a reference, request[0] and int-array indexing for the offset, an offset local (92%), int/unsigned/pointer/enum types for mOffset, C-style casts, &path[0], a lang local, declaring bank first, a shared MONITOR_Create after the branches (86%) or one unknownSlot1 call (83%); a return in each branch (kept) gives retail tail layout. 2026-12-10 (agent-1): a cSpeechSys* local loaded before each unknownSlot1 call (DevvyDont) and the handle declared outside the if: 99.12%. |
| snd/cmn/spktplay | `SNDPKTPLAY_create` | 88.03% | equivalent | Same logic and stores, 20 bytes short. For the final sndpps.ppc[i] = pc, retail keeps %hi(sndpps) in s8 and a separate i*4 offset in s3 across the platform calls, then adds them (so it saves s8 and has a 0xA0 frame); ours reuses the search loop's &ppc[i] pointer in one saved register. Tried: the create code inside the loop (62%; it reloads the channel count), goto out of the search loop (88%, used; 88.03% with sso.set.maxstreams, as the D_0050A92E relocation name differs), while and do-while forms (87-88%), break with a count local or a reloaded count (71-74%), a pointer induction variable (77%), an SNDPACKETSTATE* local at the top, after entercritical or in the loop (83-88%), *(ppc + i) for the store, and unsigned/short/char indexes (82-87%). |
| sound/ssxSFX | `BigChallengeBegin__9cSSXAudioUi` | 98.40% | equivalent | Same code and size; registers only. Retail keeps the music system pointer in s1 and the music event in s2, ours the reverse. Tried: a `switch` on the radio state (94.88%; retail folds it to a range test), `state >= 1 && state <= 3` with an early return (the current form), a `cMusicSys*` local at the top (uses a fifth saved register), from the state test on or after the radio block (97.38%), `event` declared at the top, declared just before the switch, or set only in the cases with a default (97.93%), the radio block as an if/else, and a `switch` without a state local (95.90%). 2026-12-09 (agent-1): a `cMusicSys*` local at the state call used for the tail (97.38%, also with `event` declared first), a music local after the switch (98.40%), `event` declared just before or after the state local (97.03%), an unsigned `event` (93.70%), `(unsigned)(state - 1) < 3` (98.40%). |
| sound/ssxSFX | `WipeoutHit__9cSSXAudioP6cRider` | 99.89% | equivalent | Same code and size; registers only: retail keeps the bank in s7 and the patch in s6, ours the reverse. The two powder surfaces are an if/else-if pair with the same body (`== 2 || == 3` folds to a range test, 97.61%; a switch gives 98.50%). Tried: patch declared first, bank declared late, at the top or set in the else branch (99.23-99.31%), an unsigned patch, `0x30 +` first, a pick local, patch initialised, the declarations before the table or after vol, the inverted test (96.46%), a default-first switch (96.80%). 2026-12-10 (agent-1): DevvyDont's order (bank then patch in both powder branches, bank/patch declared before the volume clamps) 99.90%; DevvyDont itself only matches with a goto into the deep-powder branch. |
| sound/ssxSFX | `WipeoutTumbleStart__9cSSXAudioP15cWipeoutControl` | 99.08% | equivalent | Same code; ours loads the patch constant 0x34 with OPTS_Open's constants (0x7F, 1) after the memset, retail just before the mPatch store (4 bytes shorter here). `SFX_Begin(0, 0x34)` keeps the constant in a saved register across the memset (97.79%), so OPTS_Open and the two stores are written out. Tried: 52, a patch local (97.79%), the two-player test elsewhere. The callback is retail's D_004A36B8 = &cSSXAudio::HandleWipeoutTumble (checked). |

## Attempts, 2026-12-06 (second round)

- `func_002562D0__16tUnknownDNASAuth` (online/dnasman, 97.74%): retail reads the 8-byte key straight off gp
  (`ldl -0x211(gp)`), ours takes its address first. Tried memcpy over the struct and over its bytes,
  `__builtin_memcpy`, a const reference, a local copy and a 64-bit load: same or worse.
- `activate__11cSectionMan13eBELocationID15eSectionManMode` (98.23%): retail tests the sky section with
  `xori v0, s6, 0x31; beqz`. Tried `!(sky == 49)`, bool locals (these spill, 92.93%), `sky ^ 49`, `sky - 49`, enum
  and unsigned casts.
- `func_001A89B0__11cFEStateNetP8cUIState` (94.42%): only where the copy of `state` to a2 is scheduled. Tried a
  result local, clearing the parameter instead of returning 0, nested ifs, an early return, one hash local and a
  switch.
- `isBoxValid__10cWorldViewRC9tBoundBox` (93.21%): retail reloads the global hull index and loads the cache
  pointer in the call's delay slot. Dropping the `cache` local, nesting the two tests or indexing `mp_Section[0]`
  gives 90.06%.
- `func_001AF098__22cFEStateChallengePopupb` (94.50%): also tried a list-box local, the test inverted, early
  returns and a reference to the count.

- `putAt__6cRiderRC8t4VectorT1f9tAIAnimID` (ai/rider, 99.67%, equivalent, first written 2026-12-06): the heading
  quaternion (`setrotation(t4Vector::ZAxis, heading - pi/2)`) computes `s * y` in f2 and `s * x` in f4; ours has
  them the other way round, and so stores w before y. Tried: `setAxisAngle` straight on Orientation.Q (96.95%),
  a local tquat with either function (99.45% scoped, 99.58% unscoped: its stack slot isn't reused), `rotate` from
  the identity, and the sin/cos written out with a tQuaternion temporary (96.10%).
  2026-12-10 (agent-1): value accessors for the atan2 arguments (the PSP's t4vect::x()/y() const) and a `tquat&` local for the heading setrotation: both 99.67%.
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
- `func_003E4F80` (realcore/system/cmn/timer, 71.67%, equivalent, first written 2026-12-06): "has the timeout 2026-12-08: `(int)(...) > -1`, an int delta local and `-1 < delta` all fold to the same nor/srl. |
  ended". Retail loads -1 into a1 and does `slt v0, a1, tick - end`; ours folds every form to `nor` / `srl 31`
  (`>= 0`, `> -1`) or to `slti v0, end - tick, 1` (`end - tick <= 0`, 80.42% but 4 bytes short).
- `STREAM_taphandle` (realcore/file/cmn/stream, 85.00%, equivalent, first written 2026-12-06): retail branches 2026-12-08: retail falls through to `v0 = 0; b exit` for taps < tapnum. No change from: nested ifs, an early return, `>=` ternary, inverted early returns (all 85.0%); a result or tap local gives 108 bytes. |
  with `beqz` to the pointer calculation and falls into `b end; v0 = 0`; ours uses `bnezl` and is 4 bytes
  shorter. Tried: early returns, a result local (75.83%), and a `?:` return.
- `func_003E4F80` (realcore/system/cmn/timer, 71.67%, equivalent, first written 2026-12-06): "has the timeout 2026-12-08: `(int)(...) > -1`, an int delta local and `-1 < delta` all fold to the same nor/srl. |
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
- `WorldSound__9cSSXAudioP15tInstanceRecordi` (sound/ssxSFX, 98.90%, equivalent, first written 2026-12-07): retail
  loads the 80 of `OPTS_MapToMaxVol(80)` into v1 just before the store (which sits in the delay slot of the
  play call); ours loads it into a3 right after GetClosestCamera returns, and a1/a2 swap around it. Tried: the
  member written directly instead of through the inline, and the 80 in a local.
- `func_0029B818__9cSSXAudioPcRi` (sound/ssxSFX, 93.22%, equivalent, first written 2026-12-07): same instructions;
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
  func_003EFD30's length argument before its text argument, and uses v0 where ours uses v1 for the 1 stored in
  Unknown18.
- **Tried:** the strlen result in a local, a 3-byte and a 16-byte SPAM buffer.

## online/lobbyman: LobbyMan::~LobbyMan (99.92%)

- **Symbol:** `_$_8LobbyMan` (was func_00259628). Same behaviour: calls func_0025B800, then destroys the members
  in reverse order (both account records, the event list, the strings at 0xE8, 0x9C-0x80, the four persona names,
  0x4C and 0x48) and deletes itself when asked.
- **Differs:** only where the address of the string at 0x88 is prepared. Retail computes the spilled member
  addresses in the order 0x88, 0x94, 0x90, 0x8C, 0x84; ours 0x94, 0x90, 0x8C, 0x88, 0x84. The stack slots and
  everything else are the same.
- **Tried (2):** the plain member list; the member at 0x88 wrapped in a one-string struct (no change).

## online/lobbyman: LobbyMan::func_0025F338 (94.50%)

- **Symbol:** `func_0025F338__8LobbyMan`. Same behaviour: 0 with no connection or no current rank list, else
  DispListCount of Unknown1EC[UnknownF8].
- **Differs:** with the not-connected test in an inline (LobbyMan::getCurrentRankList) the branch shape matches
  (`bnezl` over a `b`); only the zero set in that branch's delay slot differs: retail clears v0 (the result),
  ours a0 (the inline's list).
- **Tried (12):** if/return for both tests; a ternary on the list; two early returns reading the array twice; a
  local list pointer with a ternary; a count local; if/else forms; an inline count helper; the inline plus the
  outer test; the whole body as an inline (64-77%).

## render/bxps2ds: tUnknownGSPacket::func_003626D8 (92.79%)

- **Symbol:** `func_003626D8__16tUnknownGSPacketiiii`. Same behaviour: TEST_1/2 = 1 | atst<<1 | aref<<4 |
  1<<12 | 1<<16 | ztst<<17, with atst 2, 6 or 1 and ztst 3, 2 or 1 from the two mode arguments.
- **Differs:** only the depth-test selection: retail branches (`beqzl a1` setting 3) where ours uses `movz`.
- **Tried (3):** switch with default; `case 2: default:`; an int initialised to 1 with cases 0, 1 and an empty
  case 2 (the current, closest version).

## _Unknown: func_0014ABE0 (94%, left as a stub)

- **Symbol:** `func_0014ABE0__Fv`: creates the "BEBoltInt" interface on first use (D_004A11C8) and returns it.
- **Differs:** retail allocates 0x10 bytes but stores the vtable at 0x0045AE88, the one
  cBERewardInterface::getThis also stores (`_vt$18cBERewardInterface`). `new cBERewardInterface` gives the right
  vtable and the wrong size (0x18); `new cBEBoltInterface` the right size and its own vtable.
- **Tried (2):** both classes. Needs the two classes' real relationship before it can be written.
| lib/spch/spchpick | `iSPCH_ChooseSentence` | 74.30% | equivalent | Same logic and calls, 44 bytes short. Retail keeps the sentence count on the stack (frame 0x280; ours 0x270 with it in s7), keeps the flag t4 = 1 and tests it before the loop (ours folds it away), builds the context match flags with movz (ours sltu), and has the loop's hoisted rec+0xC and &q spilled. Tried: do/while, for and while(1) loops, flag forms for the two switch cases, an inline chance roll, an inline context-mask helper, the context pointer as a macro and as an inline. |
| snd/cmn/sst | `SNDSTRM_destroy` | 93.38% | equivalent | Same instructions and logic; only the registers and order around the final flag test differ: retail holds the flag byte (0x11) in a0 and builds the table slot in v0/v1, ours holds it in v0 and builds the slot in v1/a0. Tried: all orders of the flag read, handle read and table store (reading the handle first scores 94.75% but reverses retail's two volatile reads), a slot pointer or table local, no flag local, signed char/const char/int flag, == 0 and early-return forms. |
| lib/spch/spchpick | `iSPCH_SentenceGetChoices` | 93.30% | equivalent | Same logic and calls, 12 bytes short. Retail hoists the phrase-offset pointer (r + 8) before the inner loop and spills it (ours indexes r + 8 each time; a hdr local makes it 4-16 bytes long), uses other registers in the word-check loop, and keeps the ChooseSamples failure store separate from the shared fail block. Tried: mode-check forms (if chain, switch, ternary), unsigned switch value, goto placement, -1 compare forms, GetPhraseBank inlined (93.30%), hdr locals, tail forms. |
| lib/spch/spchpick | `iSPCH_ChooseSamples` | 94.89% | equivalent | Same logic and calls, 8 bytes long. Registers only for the most part: retail keeps q in s2 and the row pointer in s1 (ours swaps them), and puts the next-row pointer at 0x1C and s + 0xC at 0x20 (ours swaps them). Tried: declaration orders, a rows local against s->rows, pointer step in the for header, mask constants (~3 and 0xFFFFFFFC), one and two copies of the post helper. |
| object/fencenode | `__10cFenceNodeiP15tInstanceRecordP14tMakeFenceDataPC12tCollideInfo` | 98.34% | equivalent | The constructor for a fence that was hit. Same instructions and calls; only the FPU registers of the two force products differ (retail holds the 0.001 and |Vel| the other way round in each arm). Tried: both operand orders in each arm, fabsf and EA::Math::fAbs, locals for the speed, dot and force, and one setForce call per arm |
| snd/cmn/stagpat | `SNDBANKI_playtimbre__FiiPvP11SNDPLAYOPTSP15SNDIPATCHHEADERiii` | 89.8 | yes | Register allocation: retail hoists 0x7F into s7 for the pan/level clamps and the /127, ours hoists &index into s8 (so 0x7F is reloaded and sp+4/sp+8 become ori). Tried loop shapes, clamp forms/macros, a variable for 127, -fno-force-addr, statement order. |
| snd/cmn/slib | `iSNDcalcvol__Fi` | 99.81% | equivalent | Two instructions: retail converts the volume table index through ft2 (`cvt.w.s`/`mfc1`), ours through fv1. Tried: an index or scaled local, operand order, a table pointer local, explicit pointer arithmetic |
| main/gamerender | `cUnknownPatchPass::func_0022C410` | 98.43% | equivalent | Same instructions apart from when the first of the two `indices` words is stored: retail stores it before the table lookups, ours just before the call. Tried: every position of the two assignments among the `lod` assignments, and an initialiser list. |
| main/gamerender | `cGame::renderVideo` | 87.74% | equivalent | Same calls, stores and order. Retail keeps the draw-state masks in saved registers across the view loop (s3-s7 and fp); ours reloads them inside the loop, so the frame is 0x90 instead of 0xE0. After the loop only register names differ. |
| visualfx/ps2lensfx | `sampleZBuffer__13cPS2LensFxManR10cLightHaloRf` | 96.87% | equivalent | Same GS readback (FINISH packet, BITBLTBUF/TRXPOS/TRXREG/TRXDIR local-to-host packet, the D1/D2/VIF1/GS_CSR waits, the VIF1 receive into Unknown6510) and the same counting loop and result. The packet setup at the top differs in registers and store order (retail writes the TRXDIR address word 0x53 right after BITBLTBUF data). Tried: the TRXDIR line at every position in the packet block (93.65-96.87%), the display mode indexed in place instead of through a pointer (88.11%). The inner-loop sample pointer as `&Unknown6510[(y * W + x) * 3]` (a per-row pointer gives 87.90%), a single `depth = result` at the end and EA::Math::fMax for the clamp are needed. |
| render/ps2graphicsman | `func_0037D968__15cPS2GraphicsMan` | 99.24% | equivalent | Same instructions; two adjacent addiu are swapped. |
| render/ps2graphicsman | `DrawSprite__15cPS2GraphicsManRC8t4VectorRC8t2VectorN22RC5tARGB` | 98.79% | equivalent | Same packet and calls. Float register allocation differs; the rest is the reloc-only %lo(D_30000060) uncached-address artefact and register choices inside the AddDMAToWorld inline. Tried: reordering the statements in the inline (worse for every user of it). |
| render/ps2graphicsman | `AddTexture__15cPS2GraphicsManPC5SHAPEPCc14eGMTexLockTypebi` | 98.59% | equivalent | Same code and size; only the LOD clamp's minimum differs: retail puts -0x87 in a register, copies it to the result and `movz`es the value in, ours copies the value and `movn`s -0x87 in. `bracket(-0x7FF, k, -0x87)` gives the right branches. Tried: a conditional expression with `k > -0x87` (94.86%), `-0x87 <? k` (96.13%), an if/else with a result local (96.13%), bracket on the expression without a local. |
| render/ps2graphicsman | `RenderSnowBoxFlakes__15cPS2GraphicsManRC12tSnowBoxData` | 99.15% | equivalent | Same packet, draw state, matrix product (box matrix times Unknown5860) and copies. Retail forms &matrix before the view matrix's address, and the registers inside the AddDMAToWorld inline differ as in RenderParticleEmitter. Tried: the product the other way round (99.12%), a `const t4Matrix&` to the box matrix (98.74%), assigning the product (94.45%), the view reference at the top or before the Unknown6B90 test (96.54%) |
| render/ps2graphicsman | `RenderSnowBoxFluffs__15cPS2GraphicsManRC12tSnowBoxData` | 99.15% | equivalent | The same code as RenderSnowBoxFlakes (the row above) with the fluff microprogram at VU1 address 0x81 (D_408), and the same two differences |
| render/ps2graphicsman | `RenderParticleEmitter__15cPS2GraphicsManRC16tParticleEmitter` | 98.40% | equivalent | Same packet, draw state and calls. The registers inside the AddDMAToWorld inline differ (as in DrawSprite), and retail's MSCAL address is an absolute 0 with no relocation, which C++ can't produce (ours uses `extern char D_0[]`). |
| render/ps2graphicsman | `Render__12cPS2GridMeshPC8t4MatrixiP8t4Matrix` | 97.09% | equivalent | Same code. The deferred packet is written out (retail stores End last and sets Unknown5A00 to end + 2, unlike the AddDMAToWorld inline); its registers differ the same way as in every AddDMAToWorld user (LockFrameToTexture, RestoreFrameLock, ShadowClearLockTexture, DrawSprite, RenderParticleEmitter): retail puts the packet base in a2 and the Unknown69CC0 load in a0. Tried for the inline: `unknown` read after the base (no change), the index in its own statement (worse), `Unknown5A00 = end + 2` (worse for all five); `0x30000000 | base` here (no change). Ours also keeps `start` in a1 where retail keeps it in t1 and copies it. |
| render/ps2graphicsman | `RenderBoardWake__15cPS2GraphicsManPP16tBoardWakeVertexiiiiff` | 98.00% | equivalent | Only the AddDMAToWorld inline's registers differ (see cPS2GridMesh::Render). July 17 has AddDMAToWorld out of line (0x0041C9C0, asserts `mNumSubmitDMA < kMaxSubmitDMA` and `mActivePortIndex >= 0` from bxps2deferman.h) with retail's register pattern. Also tried for the inline: a cPS2DeferManager::SubmitDMA inline taking the draw state (91.79% on LockFrameToTexture), the packet indexed straight off the uncached base with Unknown69CC0 read at the store (91.79%). The July 17 copy (0x00367B08) has the same order and asserts mNumSubmitDMA/mActivePortIndex, so the AddDMAToWorld body sits in a cPS2DeferManager inline; moving it there, reading Unknown69CC0 at its store (96.32%), and the uncached-mask operand forms gave no change. |
| render/bxps2ds | `func_003627A8__16tUnknownGSPacketRPUli` | 95.22% | equivalent | Same stores in the same order. Retail uses one more register (it keeps `this` in t1, ours in t0) and 4 more bytes. Tried: the DMA call tag in a local before or between the writes, the static buffer's address in a local, the GIF tag constant in a local (worse). |
| render/ps2graphicsman | `func_003856B8__12cPS2GridMeshP8t3VectorP5tARGBP8t2Vector` | 92.54% | equivalent | The third Update overload (positions, colours, UVs), with the same size as retail. Left: one more 4-byte stack slot shifts the later spill offsets; retail loads m_iWidth before storing the bumped row offset at the end of each inner loop (bnez with the store in the delay slot, ours bnezl) and has a nop before each inner loop. Tried: the second fill through Unknown1A0, buffer ^ 1, !buffer, a new or top-level zero variable, an inline fill method taking the buffer (81.93-92.54%) |
| render/ps2graphicsman | `_$_12cLineBuilder` | 97.07% | equivalent | Same size, calls and stores. Only registers differ: in the DMA tag writes, and in the queued-packet code, which differs the same way in every AddDMAToWorld user (see cPS2GridMesh::Render). The packet code is written out because this one does not step VifPtr. Tried: the two masks in either order, Unknown08 in a local for the count and first store, a byte-difference count, masked values in locals first. |
| render/ps2graphicsman | `func_0037A430__15cPS2GraphicsMan` | 97.38% | equivalent | Same calls, fields and packet. Only the registers inside the AddDMAToWorld inline differ (the documented residual shared by all its users). |
| render/ps2graphicsman | `func_0037A260__15cPS2GraphicsMani` | 82.73% | equivalent | Same size, calls and packet words (GIF/VIF tags written through `Unknown5A2C`, reloaded per store as retail does). Only the instruction scheduling of the 64-bit tag arithmetic and the order of the constant ORs differ. Tried: named temporaries for the GIF tag and the word count (no change). |
| render/ps2bezierman | `func_0038D168__13cPS2BezierManPC24tUnknownBezierCacheEntryPC12tPatchRecordiPCiPC18tUnknownPatchEntryRPUl` | 98.69% | equivalent | Same instructions and order; only register numbers differ: the unpack tag, the 0x20000000 constant and the Unknown360 address, and the temporaries of the inlined defer-packet add (as in func_0038D448). Tried: the vif pointer computed before p[18] (98.64%; inline in p[19] 96.16%, after p[19] 97.60%), `entry->Flag * 8 + vif` (98.69%, other address forms 98.64%), constant-first tag operands, a matrix pointer local, and five forms of the defer add (no local for Unknown69CC0 96.13%, separate NumPackets++ 97.39%, the rest no change). |
| render/ps2bezierman | `func_0038D690__13cPS2BezierManPC12tPatchRecordPC18tUnknownPatchEntryRPUl` | 96.02% | equivalent | Same instructions. Two differences: retail loads the 1/3000000 literal before cDetailSystem::m_PS2SparkleCount (ours the other way round, so the float registers of the diagonal dot product differ), and the register numbers in the inlined defer-packet add, the known AddDMAToWorld issue (see the LockFrameToTexture section). The three quadword copy loops match. Tried: the density product as a local before or after the diagonal, the literal first, the dot product in a local, a reference-bound diagonal (all 96.02%), a copy-constructed diagonal with -= (89.66%) or one assigned after declaration (86.80%), and the defer add as a file-local inline (no change). |
| render/ps2bezierman | `func_0038CA70__13cPS2BezierManiiPC18tUnknownPatchEntryRPUl` | 97.40% | equivalent | Same instructions. Left: register numbers around the DMA call tag, the texture stores and the program table load (retail loads D_0044B9D0[level] between the p[3] and p[4] stores), and the known register numbering of the inlined defer-packet add (see the LockFrameToTexture section). Found: the toggle tests need the disabled case first (bnezl, 93.59% → 95.79%); 0x80000 is clamp mode 2 and 0x100000 mode 1, in that case order; the call tag must be a local computed before the texture stores (97.40%). Tried: the table local before p[4] (97.35%), or with the call tag (88.49%), or right after the texture stores (92.75%). |
| render/ps2bezierman | `func_0038CE20__13cPS2BezierManiPC18tUnknownPatchEntryPCUcRPUl` | 97.65% | equivalent | Same instructions. Left: the known register numbering of the inlined defer-packet add (see the LockFrameToTexture section), which also moves the 0x30000000 constant from a7 to a2, and one store (p[4] = 0) scheduled before the program table index load instead of after. Found: the lod word must be read as a signed int (lw), and the table indexed as `[(Flag + 2) * 2]`. Tried: p[4] after p[5] (no change). |
| render/ps2bezierman | `DrawPatches__13cPS2BezierMan` | 96.42% | equivalent | Same instructions, size 4636 vs 4640 (one loop alignment nop). Left: the float registers (retail gives the constants 1/(2 pi), 1.0 and 2 pi f20-f22 and the angles f23-f25; ours the other way round), the spill slots of `unknown` and the defer manager + 0x68000 base swapped (0x23C/0x238), the cDetailSystem sparkle loads for Unknown430 scheduled before the Unknown420 store instead of after, and register numbers in the second defer entry add. Found: the A and B matrices are the 16-float column-order t4Matrix constructor, declared A then B in an inner block, then `rotation = b * a` and `Unknown360 = rotation * D_005049C0` as two statements (stack slots match, 89.74% → 91.19%); the cache loops reload Unknown0C and read entry->Patch into a local before the test (91.14%); the texture key is read before the SetTexture calls (93.84%); the defer entry find-or-add returns early when Find hits and fills a new entry through its own local (96.01%); the queued loop reads the program table and Flag into locals before p[4] (96.42%). Tried: Unknown430 after the draw state setters (91.34%) or before Unknown420 (no change); Unknown420 through a pointer (no change); `unknown` read after mViewIndex (94.78%), after the camera position (94.22%) or in the queued block (91.51%); the wrap helper assigning its result to its parameter (no change). |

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
- `STREAM_create` (realcore/file/cmn/stream, 99.88%, equivalent, first written 2026-12-07): only the registers of
  the constants -0x40 and 50 are swapped (a3 / a4). Tried: the order of the priority, free list and buffer end
  stores, and other forms of the 0x40 alignment.
- `SNDI_precalcaztospkrvol__Fv` (snd/cmn/satospkr, 72.86%, equivalent, first written 2026-12-07): 4 bytes longer.
  Same calls and table writes; the rounding's result register, the order the loop's addresses and `az + 1` are
  formed and the registers after them differ. Tried: forms of the inlined `SNDI_ftoiround`, a channel-count local,
  `continue` for the one-channel case, the position of the `angle` assignment, a reassigned `turn` local (needed
  for retail's `subu`).
- `SNDI_midiprocesstick__Fi` (snd/cmn/smidi, 98.65%, equivalent, first written 2026-12-07): same size; registers only
  (retail keeps the status byte in a0 and masks it in place, with the channel in a4; ours differ), plus the order of
  two argument moves. Tried: status / channel / mask variables of different scopes and types, statement order.
  2026-12-10 (agent-1): unsigned char delta/status/data (DevvyDont's types) and delta declared first: 98.65%.
- `SNDI_midiparsenoteon__FiP11SNDMIDICHANii` (snd/cmn/smidi, 92.57%, equivalent, first written 2026-12-07): one
  `addiu` of the partial table address is scheduled later, and the option stores use other registers and load order.
  Tried: option store order, operand order, an `unsigned short` azimuth local and casts, loop forms.
| snd/cmn/sst | `SNDSTRMI_parseheader` | 96.37% | equivalent | Same calls, stores and tests, same size. 2026-12-09: walking `userdatasize` with an `int* size` pointer (retail advances one in s2) and testing `if (current)` first gives 83.29%. Left: retail indexes `puserdata` as base + a running byte offset with no index left, keeps the constant 3 in s8 (so &Unknown018 is reloaded from the stack for memcmp), and does not fold the `current->next` load into a branch-likely. Tried: an `SNDSAMPLEATTR* attr` pointer (82.76%), info and/or `info.type = 3` outside the loop (81.5%), a `void** data` base (78.9%), unsigned or outer `i`, `*size++ = 0`, re-reading `stream->Unknown134` in the branch (84.96% but 16 bytes too long), assigning a `current` local then storing it (82.2%). Before: ternary and if/else for the next request; volatile on the request pointers (volatile next gives 82% but breaks SNDSTRMI_getrequestptr). 2026-12-10 (agent-1): the DevvyDont body's form, `i` and `j` at function scope, a while loop that clears `userdatasize[i++]`, totalframes stored before the continuation flag, and the event struct declared at the top, with our `current` local head kept: 96.37% (8 bytes short). Left: ours folds the `current->next` load into a branch-likely where retail branches with one shared store, and stores the data rate before loading the memcmp arguments. Tried since: DevvyDont's `== 0` head with no local (95.49%), a ternary on `current` either way round (89.97%, 90.07%, right size), the ternary on the member (87.92%, 88.14%), `current` reassigned then stored once (89.24-89.30%). |
| snd/cmn/sst | `SNDSTRMI_parsedata` | 95.33% | equivalent | Same logic. The second inlined byte swap gets its own stack slots (0x38/0x3C) where retail reuses the first one's result slot at 0x30, which shifts the registers around it. Tried: union, array, unsigned and const-reference forms of the swap, shared locals for the two swaps (91%), and a conditional expression. |
| snd/cmn/sst | `SNDSTRMI_service` | 96.87% | equivalent | Same instructions apart from register choice: the frames left to submit and the 'more' flag are in s2/s1 where retail has s1/s2. Tried: declaration order, for/do loop forms, where the counter is decremented. |
| snd/cmn/sst | `SNDSTRMI_create` | 88.13% | equivalent | Same logic and calls. Retail keeps the buffer and the stream in two registers; ours spills one more value, which changes the register assignment. Tried: reusing the loop index, placing the handle copy at several points, advancing the buffer pointer itself. |
| fe/festatemainmenu | `onWidgetEvent__16cFEStateMainMenuP8cUIThingUi` | 98.57% | equivalent | Same code. Only the second half of the popup vtable address load is scheduled two instructions later. Tried: the multi-mode member set in or after the constructor, setters, a constructor argument, a stack local, and store orders. |
| movie/ps2/ps2videodriver | `func_002548D0__25SSX_VD_PS2_SINGLE_BUFFERD` | 97.14% | equivalent | Same calls and stores, one instruction short. Retail keeps the constant 1.0 in f22 (so the column offset and width are f23 and f24), adds `top + height` before advancing the offset, and loads mGraphicsMan for the draw call after the four vertex copies; ours loads it before them. Found: the texture is set after the height and position are computed, through cGraphicsMan::SetTexture. Tried: statement order of height, top, bottom and offset; the position declared outside the loops or built by a constructor; 1.0 in a local; the tile counter in the for or the subscript. |
| render/particle | `setupEmitter__16tParticleEmitterRC8t4MatrixPC13tParticleDataR9tBoundBoxf` | 97.58% | equivalent | The PSP statements in order; only the load order of two colour vectors before setColour differs. See "render/particle: the other tParticleEmitter and cBaseClass_DynamicEmitter partials" |
| wscript/wscriptman | `__11cWScriptMan` | not kept | blocked | `cWScriptMan() { TheWScriptMan = this; World = cWorld::m_pTheWorld; MEM_fill(GlobalTables, 0, sizeof(GlobalTables)); init(); }` matches only when the default `tResourceID()` stores 0xFFFFFFFF (as the PSP build's does: MissionHeightInstId and each pool's InstIds[64] are set to -1) and cCollectPool gets `cCollectPool() { init(); }`. Giving tResourceID that constructor cost 14 other matching functions, so both were reverted. A fix needs the 14 users rewritten so they don't default-construct a tResourceID they then overwrite. |
| dirtysock/rpc-e | `RpcDone` | 99.2% | equivalent | Same loads, calls and stores in the same order; only the registers holding the tail index and the reply pointer differ (retail a3/a2, ours a2/a7), and two address adds have their operands swapped. Tried: locals for every reply field (83% to 98.9%), indexing the sent entry again for the data offset. |
| dirtysock/tags | `TagFieldDelete` | 85.2% | equivalent | Same scans and copy. Ours loads the field's first character once before the back-scan to the line start and keeps it across it; retail reloads it after. Tried: unsigned char pointers (73.8% to 85.2%), for and while forms of the back-scan. 2026-12-08: our build loads *field once before the line-start scan and tests it on both exits; retail reloads it after the scan. No change from: a for loop with break, `field[0]`/`field += 1`, a for scan, `> 0x1F`, an if/break scan, a guarded do-loop (82.9%). |
| dirtysock/tags | `TagFieldSetCrypt` | 88.5% | equivalent | Same mixing, key wrap and hex output. Retail keeps value and the running pointer in s2/s1 and the previous byte in a temporary; ours keeps the previous byte in a saved register, which shifts the allocation. Tried: unsigned key test, setting the previous byte after _TagFieldNametag (86.4%). 2026-12-08: retail keeps value (s2) and a copy for the loop (s1) and holds prev in a temporary (a5, zeroed after _TagFieldNametag). Setting prev = 0 after the call gets the temporary but drops to 83%; a for loop over *src (80.5%) and c = *src++ (77.9%) are worse. |
| dirtysock/tags | `TagFieldSetString` | 96.1% | equivalent | Testing and copying `*src` directly (no `c` local) took it from 93.0%. Left: retail loads 0x25 into two registers (one for the '%' compare, one for the '%' store) where ours shares one, which shifts the constant registers by one. Tried: int, char and unsigned int `c` locals, an explicit unsigned range test, a c = *src copy inside the loop |
| dirtysock/tags | `TagFieldFind` | 19.0% | equivalent | 2026-12-08: comparing through cursor[-1], key + 1 for the length scan and the plain for-with-continue loop give 19% (360 vs 384 bytes, s0 now saved as in retail); our loop still copies the separator test above the loop where retail jumps down to it. Earlier: Same search: for each "=" or ":", compare the name backwards (case-blind through D_004963C0) and return the value after it, skipping one space; a line-start "=" or ":" ends the search. Retail saves s0 to keep the table's high half and lays the scan out as the loop's condition with the compare first, so every offset shifts. Tried: for-loop scan with continue. |
| online/lobbyman | `func_00260F10__8LobbyMan` | 95.1% | equivalent | Same five releases and seven stores; only the order of the seven default stores (and which of v0/v1 holds 1) differs. Tried: seven store orders (best 95.9%, no match). 2026-12-08: a tUnknownNetAccount pointer local for all or only the defaults, and swapping the first two stores, give the same 95.11%; the scheduler emits one order whatever the source order. Retail's store order is exactly the source order (2C, 30, 40, 38, 3C, 28, 34), as if the stores could alias; an inline reset taking the account by reference or pointer, the defaults in a separate inline, and reference-returning accessors or setter inlines per field all give 95.11%. |
| fe/festatenetcreate | `onWidgetPair__17cFEStateLobbyMenuP7cUIPairUi` | 22.7% | equivalent | 2026-12-08: returns 0x101 on every path; for event 0 it walks the four channel pairs and on a match reads the list box's mNumEntries (0x318) without using it. Retail keeps that dead load and walks both arrays with pointers; ours drops the load. Tried: unused local, empty if on the count, break-then-return. |
| inline/setupman_268658 | `clone__C21tUnknownSetupRowEvent` | 94.9% | equivalent | Same allocation, loads and stores; the two copied fields are loaded into a1/a2 the other way round from retail. Tried: the constructor with the fields in order, the implicit copy constructor (worse, 72%). |
| inline/setupman_268658 | `clone__C25tUnknownSetupSettingEvent` | 95.1% | equivalent | As the row event clone: the three copied fields land in other argument registers. Same tries. |
| _Unknown/tUnknownSetupReadyEvent | `_$_23tUnknownSetupReadyEvent`, `_$_25tUnknownSetupUnreadyEvent` | 0% | not written | Retail just calls the out-of-line ~Event with the same arguments; our inline (or implicit) destructor expands ~Event (stores its vtable and deletes). Tried: explicit inline and implicit destructors. |
| _Unknown/cScreenKeyboard | `func_00180840__15cScreenKeyboard` | 95.98% | equivalent | Same tests, stores and event calls. In the letter case retail loads mCurrentKey before choosing the a/A base (movz) and adds them in v0/v1; ours loads it after and lands them in other registers. Tried: the ternary in a local (movn, 95.3%), an if-set base (95.98%), the offset before the base, a char offset local (90.2%), one int expression (92.4%). |
| _Unknown/func_001E1C10 | `func_001E1C10__Fi` | 91.39% | equivalent | Same tests, calls and arguments. Retail builds each category address as the table base plus an offset in each arm (`lui; addiu %lo(D_00441630); addiu a0, v0, 0x230`); ours folds it into `%lo(D_00441630+0x230)`. Tried: a ternary on the address or the index (89.9%), if/else on the pointer (91.39%), if/else around the call (91.05%, passes the constant character in the else arm), a base local for the function (73.9%) or per case (84.5%), base plus `+=` offset (90.9%), an index local (78.1%). |
| _Unknown/func_001E12F0 | `func_001E12F0__Fv` | 97.90% | equivalent | Same stores and the same first-item loop. 2026-12-09: one `int n` reassigned before each run of equal counts (`n = 6; D[1].Count = n; ...`) gives retail's reload of v1 per run (95.5%), and `D[0].FirstItem = 0` just before the loop puts that store last (97.9%). What still differs is the store order inside the runs: ours puts each run's last store first. Tried for that: a block-scoped variable per run (72.2%), chained assignments (72.1%), an unsigned variable, reversed and rotated store orders (97.8-98.1%), and Count[0] = 0 moved to the end (93.2%). Before: literal constants all went into separate registers at the top (72.06%). |
| _Unknown/func_001E1AD0 | `func_001E1AD0__FP23tUnknownMessageCategoryi` | 90.20% | equivalent | Same allocation, loop, calls and pick. Only the category pointer and the write pointer swap saved registers (retail s3 and s2, ours s2 and s3), which also moves when the write pointer is set up. Tried: `Count + FirstItem` for the bound (took it from 90.03%), the allocation before count, count before the store, continue-style tests, i declared outside the loop. |
| _Unknown/cOVStateHUD1P | `handleEvent__13cOVStateHUD1PiPv` | 95.51% | equivalent | Same cases, stores and calls. Left: the order of the zero stores in case 5 (retail 0x194, 0x198, 0x3A4, 0x3A8; ours puts 0x3A8 first), in case 7 (retail clears mMessage[0] last) and case 9, and which register holds 0x50 in case 7. Tried: the case order of the jump-table bodies (0-4, 12-15, then 5-9 took it from 44% to 91%), folding case 5's early return into the if (95.5%), all six orders of case 9, float types for 0x164/0x168. |
| _Unknown/func_002204A0 | `func_002204A0__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefb` | 99.67% | equivalent | The big radio box (no DevvyDont body; the PSP draws it inside onRender2D). Same size, calls, constants, frame and slots. Left: two addiu in the loop setup are swapped (retail sets the widths array base before &mpGenTexElem[20]), plus the trailing alignment nop. Tried: the widths array declared before or after the vertex array (88%), a texture pointer loop (99.40%), the texture fetched after the x1 sum (99.59%), forms of the (1 - frame)^2 factor. Its second .lit4 float (14.00235653, 0x49DDE8) sits in the luno/lunovar lit4 split, so that split starts 4 bytes too early. |
| dirtysock/rpc-e | `RpcElapsed` | 97.24% | equivalent | Same instructions. Left: the discarded read-back of the count after the mfc0 goes to v1 in retail and v0 in ours. Found: the state pointer is volatile and the three snapshots are volatile locals. Tried: a bare read statement, assigning it to uNow or uTotal, a comma expression in the loop condition, a non-volatile or memory-clobbering mfc0, and swapping the compare operands. |
| dirtysock/rpc-e | `RpcStartEE` | 94.89% | equivalent | Same size, calls and stores. Left: the order the uncached area pointers are computed in at the start (retail computes the second area's before the table's), the registers that follow from it, and the order of the stores that fill the IOP setup block. Found: the state block is 0x4E40 bytes; the IOP base is masked and moved to the 0xA0000000 segment before it is stored; both alarm ids are cleared in one chained assignment. Tried: repeating the uncached expression per pointer or swapping the first two, filling the setup block area by area, and keeping the IOP base only in the state. |
| render/tube | `render__11cSimpleTube` | 97.52% | equivalent | 2026-12-09 (was 93.06%): the fourth vertex index as `((m_numSegments + i) << 1) + 5` gives retail's shift and 0x30 multiply (with `* 2` GCC folds it into the 0x60 stride; 97.08%), each loop declares its own `i` and the third index is `(i + m_numSegments) * 2 + 4` (registers). Left: ours loads the second ScaleHeight() and m_numSegments before the first `-=` stores (t4Vector `operator-=` has no memory clobber); retail after it. Tried: the PSP shape (a difference vector reused for the normalised side, the side vector reused for each height offset, 91.23-91.56%), one named height offset (92.99%), `left` before `right`, `a = a - b` for either or both offsets (adds 16-24 bytes), `i <= m_numSegments` (95.98%), `2 * (n + i)`, `n * 2 + i * 2`, `[... + 4][1]` (no change). Earlier: separate declarations of the three vectors, a named difference vector, a named loop temporary, folding the side vector into the width product |
| snd/cmn/stpparse | `SNDI_parsetimbre__FPPvP15SNDIPATCHHEADER` | 97.51% | equivalent | Same code. Retail loads the values for panmult, platformver and samplerep in that order; ours loads samplerep's first, which shifts the registers of the next loads. Tried: every position of those three statements in the unpack block, signed/unsigned platformver. |
| _UnknownLib/func_003BD220 | `func_003BD220` | 98.07% | equivalent | Same tests, calls and arguments. The DMA flag, the line pointer, the width address and the 0x160 constant take the saved registers in a different order (retail leaves the flag in s8), and the DMA wait has one extra nop. Tried: the flag as one && expression (spills), if/else, a default of 0, nested ternaries, an inline for it (98.23%), four forms of the wait loop, an inline for the width switch (84%). |
| _UnknownLib/func_003C7D00 | `func_003C7D00` | 98.77% | equivalent | Same calls, loops and stores. In the last loop retail keeps the pointer for the two bus stores as base + 0x1C*i (storing at 0x14C/0x14E); ours starts it at base + 0x14C. Tried: member stores (96.89%, merged with the bus pointer), an inline for them, byte and row casts, separate loop counters, both assignment forms of the buffer pairs. 2026-12-10 (agent-1): D_00515D24 set before the pool pointer and the allocated pairs as two statements (DevvyDont): 98.77%. |
| fe/festateoptions | `func_00187D38__FPCc` | 99.94% | equivalent | Two saved registers swapped in the first bolt-on loop: retail keeps the profile counter in s7 and the constant 1 in s6, ours the reverse. Everything else is identical. Tried a switch, `||` chains, declaration orders and scopes of the loop counters and locals, and other loop forms. 2026-12-10 (agent-1): DevvyDont's form (one `||` chain on the type, then the ancestor test with the global passed in) 95.95%, 95.96% with a type local. |
| dirtysock/rpc-e | `_RpcCall` | 84.99% | equivalent | Same logic and calls. Retail keeps the state pointer, the flags and the list pointer in s2/s1/s0 (ours s1/s0/s2), gives the three argument checks one shared return block, and repeats the queue-full test before the wait loop. Tried: while/for/guarded do-while loop forms, a goto or nested form of the argument checks. |
| render/beziercache | `func_00374B38__19tUnknownBezierCache` | 94.36% | equivalent | Same loops and stores. Retail copies the entry pointer into a second register, puts the and-mask in the branch delay slot, keeps the -5/-9 masks apart from the two -1 constants and aligns the loop with a nop; ours does not (336 vs 344 bytes). Tried: cached count, int and unsigned flags, `&= mask`, separate table pointer, pointer declared outside the loop, the short cast for the patch store (the cast fixed the -1 constant). |
| visualfx/boardsparkfx | `update__13cBoardSparkFX` | 89.44% | unverified | Same flow and calls; ours is 96 bytes smaller (frame 0xF0 against retail's 0x130). Retail keeps each vector product in its own stack temporary (0x20-0x70) and reloads it, ours folds several away, and the ground-colour copy and register assignment differ. Tried a reference and a value copy of the render-state colour, the order of the colour and intensity locals and the speed test as a bool. |
| realcore/std/cmn/ustrspf | `USTR_vsprintf` | 93.09% | equivalent | Same logic and calls. Remaining differences: the register that holds the digit table for x/X and p/P is set by a movz where retail uses movn, the narrow-string case loads each byte twice with a sign extension, and the first loop's tests are laid out differently. Tried: digit tests as ifs and as switches, several forms of the width/precision arithmetic, a local for the digit table, signed and unsigned narrow strings. |
| visualfx/boardsparkfx | `update__13cBoardSparkFX` | 99.63% | equivalent | Same flow, calls and size (2224 bytes). 2026-12-10, from the DevvyDont body: the board axes are `const t4Vector&` bound to getZAxis()/getXAxis() of a matrix reference taken once per axis (retail keeps their addresses in s3/s4), the zero colours are separate temporaries, the ground colour is scaled in place (`colour *= 2.0f`), the position is computed into the local then stored, the chunk test is one condition and the limit is a `chance < intensity ? chance : intensity` min. Remaining: the frame is 0x10 smaller (0x120 against 0x130), so the velocity temporaries sit one slot lower, and retail keeps the speed in fs2 and the intensity in fs1 (ours swaps them). Tried: velocity declared before base or as one expression (98.95%, 99.31%), a separate wood colour local, the intensity declared before the colour, the min as a bool argument (97.49%). |
| scripter/scriptobjrider | `OnStartObjectUse__15cScriptObjRideri` | 99.37% | equivalent | Same size and instructions; two saved registers swapped (retail keeps mBaseTransform's address in s4 and the local matrix's in s3 and reads every product through s3, ours puts mBaseTransform in s8 and reads the local matrix by sp offsets). Tried the local matrix declared early, late or built with setIdentity, mBaseTransform through a reference, and setOffset against translate (translate matches). 2026-12-10 (agent-1): a `t4Matrix*` base pointer (DevvyDont), the local assigned Identity after default construction, and a reference or pointer to a named local matrix: all 99.37%. DevvyDont multiplies the local with a 3-operand product (`*mat = *mat * rot`) and the base in place; our one inline rotate serves both. |
| scripter/scriptobjcam | `CalculateBaseTransform__16cScriptObjCameraP19cScriptEntityCamera` | 99.30% | equivalent | Same calls and order; 16 bytes shorter. The same saved-register problem as cScriptObjRider::OnStartObjectUse: retail keeps mBaseTransform's address in s6 and the entity in s7 (ours swaps them), reads the local matrix's translate through its address register (ours uses sp offsets) and copies the base pointer into s0 for the rotations. Tried: entity loaded before or after the reset, GetPlayer(), the local matrix through a reference (94.65%), the three anchored cases in one templated inline helper (99.14%). |
| fe/ovstateeventresults | `onGainTransition__24cOVState_FINAL_STANDINGSb` | 99.29% | equivalent | Same size; one spot differs. Retail sets up the "%d" format (the shared .sdata D_004A2138) before the score buffer address for the points sprintf; ours does it the other way round and keeps the uiFinalScores base in a1, not a2. Tried the points as an unsigned or int local, inline, and through a char pointer. The points, winner and option texts share one union buffer, which makes the stack frame match. |
| object/meshanimnode | `cMeshAnimNode::cMeshAnimNode(int, tInstanceRecord*, tMakeMeshAnimData*, const tCollideInfo*, cInstanceNode*)` | 66.79% | partial | Same logic; the retail code is 0x628 bytes against 0x4E0 here. Retail has two inlined copies of the matrix product (one per branch of the parent test: a parent mesh, or the root matrix) with the 0x40-byte pose copies between them, the scale constant is read through gp (-0x2A8C), and the stack frame is 0x30 bytes larger. Tried: row scaling through floats and through a scale vector. |
| object/meshanimnode | `cMeshAnimNode::cMeshAnimNode(int, tInstanceRecord*, tMakeMeshAnimData*, const tCollideInfo*, cInstanceNode*)` | 97.84% | partial | Same logic. 2026-12-09, from the PSP copy: the local mesh matrices are built as in cInstanceNode::makeAnimMats (walking the hierarchy with a mesh pointer, `animscalemult(local[parent], ...)` or `animscalemult(*rootMat, ...)` in an if/else, which gives retail's two inlined products), the spin rate as `deg2rad(data->AngVel)`, the root ID test as `!= tResourceID::Invalid()` (retail's nor/beqz), and the flag masks unsigned (`~2U`, `~0x60U`). 66.79% -> 97.84%. Left: ours uses s8 and a frame 0x10 larger (retail keeps the matrix table pointer and the root matrix in s1/s2 and reuses s1). Tried: the pose stores with Qrot first (no change), the scale vector built from member stores or before the mesh pointer (97.1-97.8%), direct indexing instead of the mesh pointer (94.4%), `(int)m_ID != -1` (95.4%). Before: row scaling through floats and through a scale vector. |
| camera/camera | `avoidGround__7cCamera` | 95.58% | equivalent | Same logic, same size (1896 bytes) and frame. Three logic bugs fixed in the 2026-12-10 rework, all in the DevvyDont body too: the slope ratio divides by the sqrt of the summed squares (retail sqrt.s at 0x144), the side offset flips to -1 when the normal faces the side vector (it was inverted), and the 0.5 split and depth use the terrainIntersect hit fraction, not LastGroundMove. Remaining differences are register allocation in the setup block: retail keeps 1.0 in fs3 and 0.5 in fs4 (ours swaps them), loads LastGroundMove after the ratio division, and adds the raised position before the max.s/div.s. Tried: every order of the distance, ratio, raised-position and scalar statements, literal 0.0f/1.0f in place of the lowest/one locals, a normZ local, += for the move, and both orders of the sum of squares. |
| _UnknownLib/func_003D6318 | `func_003D6318` | 66.61% | equivalent | Same stores, call and arguments. Retail copies the object pointer into v0 (a0 is reused for the target argument), loads the divisor 100 into a register that is checked for zero (break) instead of folding it, and orders the byte stores around the Unknown04 load; ours keeps the pointer in a0, folds the divisor into v0 and stores earlier. Tried: a local divisor variable, a pointer copy, a scaling inline (all 66.61%). |
| _UnknownLib/func_003C4E50 | `SNDPLATFORM_memlimits__Fii` | 60.17% | equivalent | Same behaviour. Retail puts the `low == -1` block first (bne over it, b to the shared store join) and keeps one shared `-8` return after the high test; ours moves the -1 block out of line (beq) and gives each early return its own `jr`. A `tUnknown0050AD00* p = &D_0050AD00;` local at the top gives 60.17% (the plain global gives 45.07%). Tried (13 forms with the earlier 8): if/else and != forms, merged or separate stores, a result local, early returns for the high -1 case (44.60%, 0% with the stores inside else), the pointer local declared before or after the low test (49.27%). |
| _UnknownLib/func_003D6318 | `func_003D6318` | 66.61% | equivalent | Same stores, call and arguments. Retail copies the object pointer into v0 (a0 is reused for the target argument), loads the divisor 100 into a register that is checked for zero (break) instead of folding it, and orders the byte stores around the Unknown04 load; ours keeps the pointer in a0, folds the divisor into v0 and stores earlier. Tried: a local divisor variable, a pointer copy, a scaling inline (all 66.61%). |
| _UnknownLib/func_003B1140 | `ReleaseFrame__23PS2_SONY_CODEC_INTERNALPQ24RCMP5FRAME` | 71.83% | equivalent | Same linked-list work (decrement the reference count, unlink the node and mark both links 0xB, append to the free list at this+0x20). Retail keeps `this` in a0 and adds 0x20 late; ours copies it to a5 early, loads the node links in a different register order and reloads them around the 0xB stores. Tried: inline Remove/AddTail members (71.83%), next/prev locals (65.25%), Remove with local copies, a pre-decrement with the append written out (59.92%). |
| mem/memlink | `MEMCLASS_link` | 91.45% | equivalent | Same calls and arguments (four MEM_initblock calls, the inlined FREE_add). The aligned block address folds its constants differently (retail adds infosize+0x10 and align+0x2F separately), which shifts the saved-register numbering and costs three instructions. Tried: a named overhead temporary and moving the flags declaration (both worse or equal). |
| render/ps2graphicsman | `cPS2GraphicsMan::func_00379860` | 84.50% | partial | Same packets as func_0037A260 in a loop (chunks of 0x48 vertices, the next chunk starting two vertices back, the buffer flushed when it would overflow). 2026-12-09: the source added its own `VifPtr += 2` after AddDMAToWorld, which already does that (retail advances it once, by 0x10); removed. Also: the GIF tag and the MSCAL word written inside the loop (retail's loop-invariant motion puts them after the `numVertices >= 3` guard, the tag in a stack slot), the copy as `while (count--) *dst++ = *vertices++;` then `vertices -= 2`, the 64-bit `q[6] = (long)n * 3` (retail's mult/mflo/mfhi), and `DefaultSize * 16` kept in a local. 74.88% -> 84.50%. Left: retail keeps this in s4, the count in s3 and n in s2 where ours shifts them by one, and it orders the header stores differently. Tried: `q[6] = quads` (74.7%), `q += quads * 2` (82.0%), the copy as an indexed or count-down for loop (82.4%), only one of the two values in the loop (77.9-78.6%). Before: the tag split in two, the copy as 0x30-byte struct assignments. |
| ui/uitext | `render2D__7cUITextff` | 94.44% | unverified | Same logic (string refresh, the width-test string, font colour/shadow/layer setup, the line loop with the ellipsis path); 1364 bytes against 1360, frame 0x110 against 0xF0. Retail keeps the two string constants in s5/s6 and recomputes the stack addresses of the rect and size at each call; ours hoists those addresses into s4/s5, which pushes the string constants to s7/s8 and costs two saved registers. The bitfield tests are andi 0x20/0x8 where retail has sra+andi 1. Tried: bool locals, static_cast<bool>, rect/size declared outside the loop (worse, 87.66%), the cached test in both orders. |
| animation/dcmpmain | `dcmpGetFrame__FPC17tCmpFrameAccessorfiiPf` | 90.65% | unverified | Same logic (frame and half-frame split, the interpolating loop over the ten channel types, and the exact-frame loop); 1176 bytes against 1160. Remaining differences: retail loads the TwoLine split and coefficients before the compare while ours loads them after, and retail's interpolating loop closes with beql/b (exit then jump back) where ours has bnel. Tried: exact loop first and interpolating loop first (the latter is retail's layout), next-frame pointers hoisted or late, declaration orders, multiply orders, break-at-end loop form (same bytes). |
| intersect/worldinttypes | `IsMeshInt__19cWorldIntersectTypeP14tPolyModelMeshbP14tIntersectInfoi` | 99.08% | equivalent | Same size (1040 bytes). 2026-12-09, from the PSP copy: the reject threshold is 0.8f (check_func reads the retail .lit4; 0.01f was a stand-in), `const t4Vector& normal = mesh->Normal[i]` before the test, `t` declared once at function scope, the hit record as `Init()` + Ipos/Inorm/Iparam/Face/Patch, and in the box loop `out = &info[numHits]` per hit instead of a running pointer (89.1% -> 99.08%). Left: retail copies `info` to s0 after the Zero-address lui and swaps s4/s6 for -1 and &Zero; `last` comes out in a0 where retail has s4. Tried since: `last` as a ternary or starting from NumFaces, `out` at function scope (98.0%), `&info[numHits]` in the small-mesh loop too (does not compile as written there; retail uses out++), moving `out = info + numHits` after `last`. Earlier: Init() versus the explicit store order of retail, the triangle call as if/else versus a ternary, indexed versus pointer vertex access, an output pointer versus info[n]. 2026-12-10 (agent-1): a `vertices = mesh->Vertex` local for the corners (DevvyDont), alone and with continue-style tests: 99.08%. |
| intersect/riderspheretree | `IsTriCollision__16cRiderSphereTreeRC8t4VectorN31R8t4VectorT5` | 92.66% | unverified | Same logic (bounding sphere against the plane and triangle, then each masked sphere with the corner and three edge tests, the deepest overlap kept); 2100 bytes against 2152. Retail evaluates the three edge tests with different branch and movz shapes inside the loop, and ours schedules the stack temporaries differently (retail frame 0x150, ours 0x140). The helper split (EdgeHitsSphere, SphereTouchesTriEdges) is mine; the constants 0.0001f and 1.0e10f were not reported as mismatches by check_func. Tried: separate and shared point variables, the radius and distance declaration order. |
| intersect/riderspheretree | `IsTriCollision__16cRiderSphereTreeRC8t4VectorN31R8t4VectorT5` | 92.66% | unverified | Same logic (bounding sphere against the plane and triangle, then each masked sphere with the corner and three edge tests, the deepest overlap kept); 2100 bytes against 2152. Retail evaluates the three edge tests with different branch and movz shapes inside the loop, and ours schedules the stack temporaries differently (retail frame 0x150, ours 0x140). The helper split (EdgeHitsSphere, SphereTouchesTriEdges) is mine; the constants 0.0001f and 1.0e10f were not reported as mismatches by check_func. Tried: separate and shared point variables, the radius and distance declaration order. (Also submitted as its own task; this branch carries it because the helpers are shared.) |
| intersect/riderspheretree | `Is2SidedTriCollision__16cRiderSphereTreeRC8t4VectorN31R8t4VectorT5` | 94.49% | unverified | Same logic as IsTriCollision plus the flipped normal copy (bound sphere behind the triangle) and no abs in the per-sphere test; 2160 bytes against 2192. Remaining differences are register allocation and the stack temporaries (retail copies the flipped normal to two slots; ours one) and the instruction scheduling around the gIsPointInsideTri call. Tried: compound assignment, chained assignment and plain assignment for the flip. |
| ai/ridercollide | `doObjectCollision__6cRiderP15tInstanceRecordRC12tCollideInfoRC14tIntersectInfof` | 90.26% | unverified | Control flow and all constants match (1/0.018, 1/0.0012, 1/0.0036 are exact retail values); 1516 vs 1504 bytes. Differences are float register allocation (retail keeps depth/elasticity in f12/f22 and a leaf-free frame 0xB0, ours 0xC0 with one more saved float) and where the constants are loaded. Guesses: cRiderHandler ControlState read through a raw offset 0x30 (the handler at 0x77C is a different class than riderhandler.h, unconfirmed); call at 0x2B0 is vibrationBump(closing) by vtable slot; anim 0x10C is cast from int. 3 tries: constant exposure, fSqrt vs sqrtf, ordering. |
| ai/motion/airmotion | `cAirMotion::resolve` | 82.02% | partial | Same logic: the landing impulse, the wipeout/land choice from the animation category and the ground normal's axes, the land/wipeout events, then the collision checks. Differences are register allocation (retail keeps this in s0 and the surface data in s1, which the anim id then reuses; mine swaps them), a 0x10 larger frame, and the order of the axis dot products, which retail computes once per use. Tried: the depth test split in two, the flat flag declared in either scope, the patch flags read as a signed short. |
| render/bxps2ds | `func_00363C20__16cPS2DeferManagerPC14cDrawStateListiPPUl` | 95.04% | equivalent | Same stores, tests and calls (blend setup, scissor, depth mask, tests, clamp, alpha, then the state copy and the closing call). Ours is 4 bytes longer: retail loads the list's word 0xC (the blend address) before forming the manager+0x69CA8 address, schedules the blend-mode condition loads as state then last-state with the shift in the branch delay slot, and ours uses bnel there. Tried: cached mode, state local, a last-state pointer hoisted or per section, signed and unsigned shifts, operand orders of every compare, local and inline blend values. |
| intersect/worldinttypes | `IsPatchInt__19cWorldIntersectTypePC12tPatchRecordP10tAIFwdDiffR8t4VectorT3RfR8t2VectorP8tIntHint` | 88.25% | unverified | Same logic (3x3 or 9x9 cell grid by precision, the hint's cell first, lazy cell bounds and normals through VU0 inline asm copied from retail, the two triangle tests with the reject normal, the high-precision sub-patch refinement, the hint update); 2568 bytes against 2584. The difference is register allocation: retail keeps diff in s1 and this in s3 and the cell array in s0, ours swaps them, and ours hoists some of the grid-size products. The u/v scale and offset constants (1/3, 1/6, 1/9, 1/18) and the degenerate-normal marker (1.0e11) are my values; only the reject threshold (0.8) was confirmed by check_func. Tried: three orders of the local declarations and assignments. |
| render/ps2graphicsman | `cPS2GraphicsMan::func_0037C198` | 88.62% | equivalent | Same size and the same sixteen read-modify-write stages and sixteen top-bit clears; only the registers that hold the hoisted 64-bit masks are handed out in a different order. Tried one form (a statement per field). |
| render/ps2graphicsman | `cPS2GraphicsMan::func_00383808` | 84.66% | equivalent | Same size (520 bytes) and the same packet: the pixel size switch, the busy wait on D2_CHCR, the 0x90-byte chunk packets, the chunk size from 0x7FFF0 / row bytes, the final func_00371F98 call. Differences: retail loads the stack argument after the switch and keeps lui 0x7000 in t5 from the start, and holds the constants in a different saved-register order. Tried: locals for the arguments, and the arguments modified in place (worse, 83.42%). |
| render/ps2graphicsman | `cPS2GraphicsMan::RenderSplineFast` | 98.19% | equivalent | Same instruction count; the packet, the colour pack, the matrix copy, the MSCAL and the AddDMAToWorld inline are all as in retail. Only register numbers differ inside the inline (retail keeps the packet base in a different temp) and the %lo() symbol operands print as plain offsets. Tried one form; the inline is shared with matching callers so I left it. |
| render/ps2graphicsman | `cPS2GridMesh::func_00385EB0` | 87.29% | unknown | Eight bytes short of retail (624 vs 632). The chunking loop matches in shape (chunks of at most 0xDB quadwords: 0x1D then 2 header quadwords, strips + 3 per vertex, 3 * stripLen + 1 per strip) and the totalling loop computes qw(strips*2) + qw(vertices*4) + qw(vertices*2) + qw(vertices*6) + 10 per chunk. Retail's rounding sequences are spread differently (it keeps the running total in a3 across the four terms, with the +1s as separate adds) and its pointer-walk register choices differ. Tried a local per field (worse, 81%) and re-reading the array (87%). |
| ai/ridercollide | `checkRailBoardCollisions__6cRider` | 90.42% | unverified | Control flow matches (slide mode choice from the board's x and z axis angle to the rail, land events, press and focus anims); 1840 bytes, the same size as retail. Remaining: our frame is 0x10 larger (retail 0x140), the quaternion axis temporaries (getXAxis, getZAxis, getYAxis) schedule differently and the board-axis locals use different float registers; the .lit4 pool keeps one copy of 1.5708 where retail has four. Guesses: retail's three axis vectors are probably inlined tquat helpers (as in getXAxis); 0.1f velocity z scale and the 1.01f cap are unchecked by check_func (not flagged). The mid-air case reads the anim heading offset through setHeadingOffset(0). Tried: fMin vs explicit compares, ternary vs branch for fakie, applyForce vs updateIntersectInfo. |
| ai/ridercollide | `reactToCollision__6cRiderRC12tCollideInfo12eSurfaceType` | 94.08% | unverified | Same decision tree as retail (rider axes against the collision normal choose the wipeout anim, separate air and ground tables, AIrand picks among variants); 1984 vs 1952 bytes. Remaining: float register order of the three abs comparisons (retail's abs(front) and abs(side) swap registers), the saved-register assignment (retail keeps the collide info in s3 and handler in a temp, ours spills one more), and which side of the two thresholds 0.12f and 0.13f are loaded (not flagged by check_func, so possibly wrong values). Handler fields at 0x30, 0x314 and 0x320 are accessed by raw offset (a cWipeoutControl or cWipeoutMotion member, unnamed). Anim IDs are raw ints cast to tAIAnimID. Tried: handler pointer cached vs re-read, fMax for the closing clamp, constant forms. |
| ai/player | `_$_7cPlayer` | 98.95% | partial | cPlayer::~cPlayer: removeCache, then the g++ destruction of the cRiderHandler bases (inlined through `~cRiderHandler() {}` in riderhandler.h, as retail does; it keeps an out-of-line copy in inline/riderhandler_142A50) and the cRider virtual base. Every call, store and vtable fixup matches; 6216 vs 6200 bytes. The only difference: the assembler adds four short-loop nops to one of the stack vtable copy loops (the cAirMotion 160-byte copy before cGroundMotion) that retail does not have. It has the same registers and length as the unpadded loops next to it. Same issue as `__13cRiderHandleri`. |
| render/bxps2ds | `cPS2DeferManager::func_00362DE8` | 83.65% | partial | Same flow (SyncDCache of the queue, scratchpad ring chunks of Unknown packets, the per-packet body inlined in the chunk loop and again for the remainder: draw state hash, func_00394ED0, tex key, out-of-line Find, new entry with the sort slot, func_00362978 chain, Unknown67CA0 link). Size is within 4 bytes. Differences are the stack layout (retail keeps the ring, per-chunk count and byte size in sp slots 0x8/0xc/0x18 and this in s6; mine puts them at 0x10/0x14/0x20 and this in s5) and the register allocation that follows, plus the key halfwords being stored with sh from lh (retail) vs lhu. Find is called out of line here (the header's inline body is switched off with PS2DEFERMANAGER_FIND_OUT_OF_LINE in this unit only). |
| _Unknown/cBXLoadIndicator | `cBXLoadIndicator::Render` | 83.97% | partial | Same flow (viewport, view and draw state pushed; default draw state with depth test 2, alpha test 0, ref 0x14, blend 5; identity view; window and 640x480 orthographic; font colour 1,1,1,0, scale 0.7, shadow colour and the (3,3)/(2,2) shadow offsets; text right-aligned at x=620-width, y=445-charHeight*0.35; spinner sprite sized by the pulse |anim-1|*18 with effect texture 70; pops). 1240 bytes against 1248. Remaining: retail keeps 1.0, 0 and 445 in saved float registers (fs0-fs3, mine allocates fs0-fs4 and loads 445 late) with a 0xB0 frame (mine 0xC0), and reads mpFont/this one register earlier. The shadow offset statics are a plain float pair (a class with a constructor adds a guard). The EffectTexMap index (70, from gfx+0x1068) and the pulse-size constants 18 and 17 are from the asm. Tried: cached gfx/font pointers, x/y statement order, the viewport window call as one expression (best).
| _UnknownLib/func_003AF258 | `func_003AF258__FP16tUnknownKeyTableUi` | 89.50% | equivalent | Same instructions as retail apart from register allocation: retail keeps the table pointer in a copy (v1) and the upper bound in the first argument register, ours the other way round. Tried: cached count, hoisted records pointer, initialised locals, inverted compare, continue form, min/max as conditionals (19 forms). |
| _UnknownLib/PS2_SONY_CODEC_INTERNAL_CreateFrame | `CreateFrame__23PS2_SONY_CODEC_INTERNALUiUi` | 93.75% | equivalent | Same allocation, constructor call and head insert into the free list. Finding: retail's caller passes only width and height to `__Q24RCMP12PspSonyFrameUiUiPQ24RCMP12PspSonyCodec` (the codec argument is never set; a3 is whatever the allocation call left), which an `__asm__` label on a two-parameter declaration reproduced exactly (MATCH, reverted: no asm labels in game source). Honest three-argument form costs one extra move (a3 = this), 148 vs 144 bytes. Tried: this, 0, an uninitialised local (worse, 68.75%) as the codec argument. |
| _Unknown/func_001E95A0 | `drawTextPictLine` | 97.46% | equivalent | Same code: the font shadow colour saved and its alpha scaled by the colour, the font scale and colour set, the alignment of x and y (centre, or the full size for a positive pivot), the four vertex colours from the colour times 128, then text runs drawn with font->text and pictures as a quad with the picture UVs through UnknownVirtual71, and the font scale and shadow colour restored. 1156 bytes against 1168. Only the order of some float loads and which float temporaries are used differ (retail loads the font scale before the line size in the alignment). Tried: operand orders of the size products (scale first is best), a cached font pointer (worse, 80%), picture size as locals vs a t2Vector (the vector matches the frame).
| _UnknownLib/func_003B09A0 | `_$_23PS2_SONY_CODEC_INTERNAL` | 88.27% | equivalent | Same work: frees the two buffers through rcmp_sys, destroys every frame in the two lists (node unlink, 0xB marks, func_003B08E0(frame, 3)), resets the list ends to 7, then deletes this if the flag is set. Retail has the base RCMP::CODEC destructor inlined (it only sets the CODEC vtable pointer, no call to `_$_Q24RCMP5CODEC`), so the registers and the tail differ; ours calls the out-of-line base destructor because `virtual ~CODEC();` is defined in _UnknownLib/___Q24RCMP5CODEC. Making it an inline in movieplayer.h needs its out-of-line copy (0x42E278) in an inline/ unit, like Update. Tried: unlink with next/prev locals in both orders (87.77% / 88.27%), open-coded unlink (76.36%). |
| _UnknownLib/func_003C8D00 | `MIX_setlowpass` | 90.41% | equivalent | Same logic (create/free the 0x28-byte filter on a voice, cutoff times the output rate rounded half away from zero, shifted by 7, with the 0x100 and rate<<8 values). Retail loads 0.5f once before the sign test and replaces it with -0.5f on the negative path; ours loads the constant on both paths and branches around the second (288 vs 296 bytes). Tried: if/else rounding, a ternary, a round variable declared early or late, ternary on the sum, statement orders (12 forms). |
| main/occlude | `cOcclusionMan::updateView` | 68.69% | partial | Same flow (clear the counts; camera position from the view matrix row 3 negated and run through the view matrix as four dot products, w set to 1; for each curtain whose bounds overlap the box and are not clipped by ClipBoundBox with the net matrix, and with the eye on the front side of the curtain plane, record it with its squared distance; qsort by distance with func_00242978; keep the nearest two, set their mask bits, then func_002429B0 and func_00229F88 for each). 960 bytes against 952. The frame is 0xF0 where retail uses 0xD0: retail overlaps the transformed-eye temporary with the bounds locals (slots 0x50/0x60) and keeps the net matrix at 0, and the four-dot transform is scheduled differently (retail interleaves the loads). The view matrix row access and the transform are written as raw float indexing because no scalar helper with this schedule exists. Tried: tmp in an inner scope, a position copy (worse), cached vs re-read TheGraphicsMan, ClipBoundBox compared with != 1 vs ^ 1.
| _Unknown/tUnknownIopLoader | `func_00319930__17tUnknownIopLoader` | 88.17% | equivalent | Same calls and stores (dev9 lookup, CreateSema, CreateThread with the 0x2000 stack and gp, StartThread, sceCdPOffCallback). Only the temporaries for the ThreadParam fields get different registers: retail keeps the entry, stack, stack size and gp values in a1/a2/v1/a3 after the CreateSema call, ours in a0/v1/a1/a2. Tried all 24 orders of the four field assignments (best 88.17%), a ThreadParam pointer local, and gp as a char array. |
| _Unknown/func_003696C8 | `GetTextureID__12cGraphicsManPc` | 90.84% | equivalent | Same work (copy at most 4 characters of the name, find it in the 0xC byte texture refs, else add a ref and load its texture from the first texture file with a shape of that name, -1 if none). Retail's frame is 0x80 with six saved registers (s0-s5): it keeps the refs base twice (s4 and a copy in s2 for the id writes), 0xC in a register for the mults, and the "charshp" string address in s5; ours uses five and a 0x70 frame. Tried: refs declared before/after the name copy, names through mTexRefs offsets vs the refs pointer, name copy as a do-while vs for. |
| _UnknownLib/func_003C27E0 | `SNDPLATFORM_setfxlevel` | 98.88% | equivalent | Same instructions and flow for all three render modes (SPU voice mask, byte level in the voice table, mixer call); only register numbers differ in the 0x100 branch's index sum (retail forms bus + (voice - voicesspu) * 16 in v0/v1, ours in the other order) and one operand order in the channel address (addu v0, s1, v0). Tried: the index as bus + (...) and as (...) + bus. 2026-12-10 (agent-1): the row-first index `(voice - voicesspu) * 16 + bus` (DevvyDont's v[row][bus] view) 98.85-98.88%. |
| _Unknown/cFECustom | `cFECustom::getPrevState` | 76.92% | partial | Same dispatch (jump table over the state hash, each case allocating the previous screen with its tag and constructor arguments; D_004A1A70 and D_004A19D8 pick the online and lodge variants). Differences: retail loads D_004A19D8 straight into the cFEStateAudioOptions bool argument (ours emits sltu), keeps the lodge tests of cases 13/14/16 and 15/18 as separate branches (ours merges them), and the getGamePath switches compile to a different compare tree than retail (ours uses a range test, retail tests 1 then below 2 then 2). Draft by w7 (task 9400 notes); two more attempts at case order and flag types did not move the score. |
| render/ps2graphicsman | `TakeScreenGrab__15cPS2GraphicsManRC17tScreenGrabHandle` | 83.59% | equivalent | Same reads, packet words and calls (push draw state, clear its texture/context bits, a 19-quadword DMA/GIF packet: FRAME_1 at the grab texture, masked ZBUF, 256x256 scissor, TEX0 at the display buffer, a UV sprite, TEXFLUSH, scissor back; AddDMAToWorld, SkipNextPageFlip, PopDrawState). Only scheduling and registers differ: retail keeps the second SCISSOR_1 register number (0x40) and the XYZ2 corner (0xFFFF00000000) apart from the first uses (ours CSEs them into one register), stores the GIF tag after FRAME_1, and swaps two registers in the AddDMAToWorld tail. Tried: header stores in the order retail writes them (no change), the four GS member reads as locals before the ring call (from 25.88%), the display base as int (the TEX0 word is not zero-extended in retail). |
| _Unknown/func_00316C60 | `func_00316C60` | 98.27% | equivalent | Same logic (find the pool block whose range holds the item, push the item on that block free list). Only register allocation differs: retail holds the block pointer in a2 and the offset in v1, ours the reverse, and it adds the shifted index to the table base (addu a2, a4, v1) where ours adds base then index. Index form variants (i[blocks], int arithmetic) moved it between 98.27 and 98.65 only. |

## `_Unknown/func_002108F8` — `func_002108F8__Fv`

- Best 82.72% (index loop `for (i = 0; i < 6; i++) D_004C8BC8[i]...`); the source keeps the readable pointer loop
  (74%). Retail has no entry test (a do-while shape), copies the base into v1, and stores the final 0 into
  `D_004A2760` from `v0` (the loop's exit test, known 0). Same behaviour.
- Tried: pointer loop with an end local (74%), index loop (82.72%), do-while storing the exit test (76.61%).
| _Unknown/func_0016E560 | `cCTBoundObjEllipse::limitPoint(t4Vector&)` | 99.37% | equivalent | Same logic as the PSP twin and DevvyDont (into the unit sphere by 1/Scale, -Heading/-Roll/-Pitch and -Pos; leave a point inside alone; else normalise and take it back by Pos/Pitch/Roll/Heading/Scale, w = 1). Only the inverse translate and the following matrix * point differ: ours keeps the matrix row addresses sp+0x10/0x20/0x30 in a0/a1/v1 for both inline-asm blocks, retail addresses the rows off sp (3 extra instructions). The matched cCTVolumeEllipse::containsPoint has the same two statements without the CSE. Tried: a second matrix for the way back (98.17%), block-scoped matrices (93.33%), t4Matrix::Identity assignment, explicit negated Pos, an if block instead of the early return, a separately declared local. |
| _Unknown/func_0020EDA0 | `func_0020EDA0__20tUnknownHUDRiderPartP6cRider` | 97.06% | equivalent | cHUDRadar::renderTracker (DevvyDont). Same reads, vertices, calls and stores. Only the loop optimizer differs in the two marker loops: retail keeps the layer mask (-0x3E1) in a saved register and rebuilds the rider-table address each pass; ours hoists the table address instead. |

## `ai/motion/railslidemotion` — `cRailslideMotion::step` (99.65%)

- Ported from DevvyDont. The only difference is scheduling around `SurfacePos = info.Ipos; GroundVelocity = info.Ivel;`.
  Retail loads the `lq` of Ipos before it reloads the rider pointer and stores via `a0`, then `v1`. Ours reloads
  the rider first. The code does the same thing.
- Tried: a plain assignment (99.39%); a scoped `t4Vector contact` copy (99.65%, but it spills to the stack);
  `t4Vector(info.Ipos)` (99.65%, kept); moving the 0.5 / speed locals before or after (99.39%, 97.43%); a const ref;
  a `cRiderState*` local; `t4Vector(info.Ivel)`; `+ t4Vector::Zero` (all worse).
- `tSplineRecord::m_RID` (PSP name) is now declared at 0x00 for `SplineID`.
| _Unknown/func_0016F068 | `cCTBoundObjBox::limitPoint(t4Vector&)` | 96.62% | equivalent | Same logic as the PSP twin and DevvyDont (into the box frame by -Heading/-Roll/-Pitch and -Pos, clamp to the faces at +-Scale along the static X/Y/Z axis table, back out by Pos/Pitch/Roll/Heading, w = 1). Retail keeps one matrix and spills the point argument to the stack (holding the Z-axis address in s5); with one matrix ours keeps the point in s5 instead and CSEs the matrix row addresses (95.35%). A second matrix for the way back gives retail spill but a 0x40-larger frame, so the stack offsets differ (96.62%). Tried: t4Matrix::Identity assignment, block-scoped matrices (94.59%), a result temp, explicit negated components. |
| _Unknown/func_002AE138 | `func_002AE138__FP18tUnknownPathPlayer` | 85.00% | equivalent | Same stores (memset 0x70, then +0x65 = 1, +0x8, +0x0, +0x4, +0x66 and +0x5C = -1). Retail stores +0x5C last, ours schedules it right after the +0x65 store (the statement order only moves the others). Tried: every statement order tried (11 orders), the +0x5C member as unsigned, a pointer, long and float. |
| _UnknownLib/func_003D5330 | `func_003D5330` | 95.74% | equivalent | Counts the non-zero entries of the 24-entry table of each in-use slot of D_00517644[4] selected by a mask bit. Identical instruction sequence; only the registers of the four hoisted loop constants differ (retail: base+0x24 in t1, 0x1000000 in t4, 0x928 in t3 and t2; ours allocates them one register lower in a different order). Tried: slot pointer local, entry pointer local, (1 << (i + 24)), count += 1, declaration order, merged condition. |
| _UnknownLib/func_003DBB68 | `func_003DBB68__FPCcUi` | 90.71% | equivalent | The string for a string table id (devvy LOCALE_getstr): index lookup through func_003DBAE8 when the flags bit 0 is set, then the language chunk and its string offset. Same loads and branches; the little-endian word reads differ in scheduling only: retail computes the field address once (addiu v1,s0,4), reads byte 0 straight off s0 and bytes 3..1 through v1, ours keeps all four through s0. Tried: int and unsigned return types, byte 0 read first into a local, high byte into a local, fields as byte arrays or typed words passed by address, with or without parentheses. The key goes to func_003DBAE8 as an int (the caller zero-extends 16 bits, no sll/sra), so include/localelib.h declares int where the C definition takes a short. |
| animation/animmodel | `cAnimModel::compile(bool)` | 99.60% | partial | Ported from the PSP compile(bool) (no DevvyDont body): trims and qsorts ModelRefs, lays out bone/morph offsets and part masks, allocates the skeleton arrays (tag strings from the asm; PartBoneOffset is the only one with flags 0x100), resolves each level of detail's blended matrices per variant or per LOD, builds InvDefaultMatrices from each bone's rest tPose (local * parent, then transposeInverse) and copies the texture refs. Same instructions and size (3600 bytes); what is left is the stack-slot order of six spilled values (&BoneOffset, &BoneQuaternion, numBones-1, lod+1, &InvDefaultMatrices, numBones*64): retail spills them in that order, mine puts numBones-1 and numBones*64 first. The PSP-only setAxisAngle/rotate block has no PS2 code. Needed: the morph weights as a ?: expression (an if gave 96.6%), header/data locals before the variant address, the mask as 64 - count - numBones, the pose built with the PSP tPose(as4Vector, asQuaternion) constructor (added to vector.h). Tried for the slots: graphics declared first, the mask through a part pointer, a reference variant. |
| _Unknown/func_0015B028 | `func_0015B028` | 76.40% | equivalent | The back end's static initialiser/destroyer. Same objects, calls and order; only the destruction of cBELibrary::profileLib differs: retail destroys it as 3 rows of 10 (nested loops with null checks, the shape of an array of a class holding cBEProfileLib[10]), ours as one flat loop of 30 elements. The rest of the difference is register allocation following from that. |
| _UnknownLib/func_003CAEA0 | `func_003CAEA0` | 86.32% | equivalent | Counts the input frames the time stretcher still needs (devvy stretchframesneeded): simulates func_003CAB28 on a copy of the side-band cursor. Same loop and arithmetic. Differences: register allocation of the step result (retail a2, ours a1), the argument setup order of the call (retail loads a2 then a1, ours a1 then a2), the delay-slot scheduling of `total += block` and the layout of the `wanted = 0 / wanted -= used` branches (ours folds a subu into the delay slot). Tried: declaration orders of the locals, separate data/error locals instead of a cursor struct, `used >= wanted` vs `used < wanted` forms (the latter makes a movz), `wanted -= used; if (wanted < 0)`, swapping total/available updates. |
| _UnknownLib/func_003E4508 | `func_003E4508` | 99.56% | equivalent | Looks a path up in the CD file table (devvy CDVD_findFileNumber): normalises the path into a 256-byte buffer, hashes it, bsearches the table. Byte-identical except that retail keeps the `/` constant for buffer[0] in v0 and the first path character in v1; ours has them swapped (5 instructions: the addiu of 0x2f, lb, sb, xori, movn). DevvyDont gets it with a register pin (`register int slash FM_REG("$2") = 0x2f`, fakematch.h), which is not used here. Tried: buffer[0] before or after the first-character read, `if (*path == 0x2f) pathCursor++`, ternary-free pointer forms, a `slash` int local, first character in a local. |

## render/irradiance: cIrradiance::func_00389CB8 (99.69%)

- Ported from DevvyDont addSunTerm in our names (setIdentity/translate/preRotate/transpose, `frame * axisSwap`,
  the lobe as a local cIrradiance with func_00389840 and func_00389620 as members).
- The only gap is `frame.translate(eye)`: retail reads and writes the matrix rows through s4 (`0x0(s4)`..
  `0x30(s4)`), ours through `0x120(sp)`... because `t4Matrix::translate` passes the rows as "m" operands, which
  cLookAtChaseAlgorithm::calcPose needs. A register-based ("r"(this)) translate would match here.
- Tried: a pointer to the frame (99.13%: only row 0 goes through the register), setIdentity instead of copying
  Identity (same 99.69%).

## `_Unknown/func_0015B028` — `func_0015B028`

- The back end's statics in retail order: cfm_sav.h, kAnimIDInvalid, cBENewRaceInterface::commandLineTrack(""),
  gBoltDB, cBELibrary::profileLib, rewardDB, userAwards, gBERules (PSP name; cBERules() calls reset()),
  worldpainterquery.h, cBEProfileLib::BackupCharProfile (now a cBEProfileLib, not char[]).
- Constructors this needed: tBEProfileSlot() (-1, 0), cBEProfileLib() (Unknown288 = 0), cBERules() { reset(); },
  tAnimID(int, int) (the same hunk as func_00283E60). The be units that use them are unchanged.
- Left: the profileLib destroy loop. Declaring profileLib as `tBEProfileRow profileLib[3]` (a struct holding
  cBEProfileLib[10]) makes this function MATCH, but every user then compiles differently (with `operator[]` or with
  a conversion to cBEProfileLib*: beintreward, beintstat, beintscore, beintplayer, beintsavefile and belibrary drop),
  and the users index it as a plain [3][10] array in retail. How retail gets both isn't known.
## `_Unknown/func_0020EDA0` — `func_0020EDA0__20tUnknownHUDRiderPartP6cRider`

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
## `_UnknownLib/func_003CBEC8` (95.38%)

- Sound effects shutdown (no devvy body). Code, sizes and every instruction match; only the `lui` registers differ:
  retail hoists `%hi` of D_00515D44, D_00515D48, D_005175FC, D_00515D50, D_00515D4C and D_00515D80 into s3, s4, fp,
  s7, s6, s5 before the first call but loads `%hi(D_005175F8)` late into v0; ours hoists D_005175F8 too.
- Tried: all 24 orders of the four clearing stores (best 95.38%, kept), array vs scalar declarations of
  D_005175F8/D_005175FC, `count != 0 && count > 0` (worse: the loop guard folds into blez).
