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
| sound/musicsys | `__9cMusicSysiii14eSOUNDDEF_MODE` | 97.94% | equivalent | The cMusicSys constructor (was func_002B28C0). Same operations; only register allocation differs: retail keeps %hi("GLOBAL") (D_004A3570) in s8 from the top of the body, CSE'd for both FindSection and the strcasecmp in the song loop, and rematerializes the constant 1; ours keeps 1 in s7 (shift, ADDTOFE compare, CATEGORY store), so 0x420 moves to s8 and the GLOBAL high part is recomputed. The compiler-generated virtual-base setup and stack vtables match. Tried: a local for the GLOBAL pointer (at the top and before the parser), `section` starting as GLOBAL, a sized extern (goes gp-relative), non-const externs, 1UL / cast / local mask, for/while/break forms of both parser loops, statement order around rewind. `*DisplaySongName[i] = *D_004A35A8` (non-const extern) gives retail's single-pointer init loop; `Songs[i] = song` after the new gives its store order. |
| world/worldview | `isBoxValid__10cWorldViewRC9tBoundBox` | 93.21% | equivalent | The first test: retail keeps mp_Section in a register, indexes the hulls from a scratch register and reloads m_iGlobalHull for the call; ours loads it once into the argument register. Tried: a section pointer or reference, pointer arithmetic, getHull, a hull pointer or reference, flags and a cache local (best) |
| be/bedbprofile | `func_00152460__16cBECharProfileDB13eBELocationID12eBEGameEventUi` | 94.8% | equivalent | Branch layout only: retail ends with `beqz` on the compare result with the return-0 value in its delay slot and a separate set-and-return-1 block, ours is 8 bytes longer (a `bnezl` with the store in its delay slot). Tried: nested ifs, a bool, one big ternary condition (75%), early-return forms, separate type and score returns |
| be/bedbprofile | `func_00152528__16cBECharProfileDB13eBELocationID12eBEGameEventi` | 97.79% | equivalent | Callee-saved register names only: retail has this in s1 and the medal in s2 (ours the other way round). Same instructions otherwise. Tried: nested and early-return forms, count pointer forms, counts as a struct array (best) |
| visualfx/lensfx | `DrawLens__10cLensFxMani` | 93.47% | equivalent | Only address arithmetic: retail forms this + 0x6070 before adding the sun halo offset, and swaps the operands and registers of the two halo loop pointers. Tried: pointer and row forms, inline accessors, and other array shapes |
| visualfx/lensfx | `ProcessLens__10cLensFxMani` | 82.11% | equivalent | Same address arithmetic as DrawLens; ours also keeps one more saved register for the halo count (retail reuses view's), so the frame is 0x10 bigger. Tried: index, row pointer and pointer arithmetic forms |
| visualfx/sunfx | `Process__8cSunHaloR9tViewInfoi` | 99.48% | equivalent | Only stack slots: retail puts the sun position (and the transform result) at sp+0x10 and the getOffset/negation temporaries at 0x20/0x30, ours the other way round. Tried: sunPos declared after camPos, sunPos as the transform result, both declared first, a block for the transform, a by-value or by-reference helper, one expression |
| visualfx/lensfx | `DrawLens__10cLensFxMani` | 97.61% | equivalent | A `cSunHalo* sun = mSunHalo[0]` local gives retail's this + 0x6070 before the view offset (93.47% with `(mSunHalo[0] + view)`). Left: the halo loop forms the object pointer as (this + 0x68) + view*0x3000 and the mbOnScreen pointer as (view*0x3000 + 0x94) + this; ours the other way round. Tried with the sun local: a row pointer (78.33%), a `cLightHalo (*)[256]` local for both or either use (85.62-93.94%), pointer forms for the flag or the Render call (no change); earlier: inline accessors and other array shapes |
| visualfx/lensfx | `ProcessLens__10cLensFxMani` | 89.10% | equivalent | The sun local (as in DrawLens) plus a `cLightHalo (*lights)[256] = mLightHalo[0]` local give retail's address arithmetic (82.11% before). Left: one more saved register: retail schedules the view*0x3000 mult before copying &mNumHalo[view] into s3, so view and that pointer share s3; ours keeps view in s4. Tried: a row pointer (83.36%), `mLightHalo[0][0] + view * 256` (83.36%), the locals declared together (83.24%), a row from the array local (84.08%) |
| sound/ssxAudio | `InGameInit__9cSSXAudio` | 99.86% | equivalent | Only the two argument moves of the func_0028C2D0 call are swapped (retail sets a0 before the jal and a1 in its delay slot). Tried: a radio mode local, long and unsigned long playlist locals, and the store orders after the queries |
| sound/ssxAudio | `ApplyRMSData__9cSSXAudio` | 92.89% | equivalent | Writing the parity test as `tick == tick / 2 * 2` fixed its registers. Left: retail copies func_0029F088's result to v1 (with a dead `li v0, 3` in the delay slot) and loads the threshold constants in another order, and it cross-jumps the two DuckByRMS calls into one jal (this set in each arm); ours keeps two calls. Tried: % 2, a switch with an extra case, a mode local, `2 == call`, `int low = 3`, one call with a level local or a ternary (either order), the accumulate as its own statement (either branch order), and the order of the frame product |
| sound/ssxAudio | `UnAttachAudioBank__9cSSXAudioG11tResourceIDPc` | 82.32% | equivalent | Retail rebuilds -1 and 0.0f in each branch; ours keeps 0.0f in f20 across func_0029D678 (a bigger frame). Tried: inline handle and stop helpers (several shapes), a switch, reversed branches, manager and handle locals |
| sound/ssxAudio | `UpdateMix__9cSSXAudio` | 80.05% | equivalent | Same logic; retail reaches mMixFinalValue through the mMixLevel pointer (+0x5C) and strength-reduces one pointer fewer, so the loop registers differ. Tried a volume-control reference and the reversed comparison |
| object/boostnode | `update__10cBoostNode` | 91.04% | equivalent | Retail keeps the constant 1 in a saved register: it builds the first flag with movz from it and compares Type with it again after boostStart; ours uses sltu and reloads 1. Tried: bool and int flags, !=, if, switch, ternary, a named constant and inline type tests |
| fe/festatecharsetup | `onWidgetMenu__17cFEStateUberTrickP7cUIMenuUiUi` | 73.31% | equivalent | Branch layout of the event tests |
| fe/ovstatereplay | `onWidgetEvent__19cOVState_SAVEREPLAYP8cUIThingUi` | 96.02% | equivalent | Registers for the 1/6 constants, order of the last stores |
| fe/ovstatereplay | `onWidgetEvent__20cOVState_SAVEOPTIONSP8cUIThingUi` | 93.09% | equivalent | As SAVEREPLAY's |
| fe/ferider | `addTextureFile__8cFERiderPvb` | 94.97% | equivalent | Retail walks a pointer at the image table's Offset field (file+0x14); ours points at the entry (file+0x10, load at +4), which shifts the prologue order. Tried: INLINESHAPE_pointer with an index (86.54%), an explicit tShapeFile local with an index (86.54%), declaring the name buffer first (83.43%). The name buffer is `char name[8] = "\0"`: retail copies two bytes of a .sdata literal and clears six |
| fe/ferider | `func_0019FD58__8cFERider` | 93.05% | equivalent | Instruction scheduling only: retail fills the MEM_fill size in the jal delay slot and sets the second loop's pointer and constants in another order. Tried: declaring files before count, an (i, item) comma loop, incrementing item at the end of the body, reusing the first loop's pointer (91.99%) |
| fe/ferider | `func_001A0100__8cFERider` | 95.80% | equivalent | Retail reloads the spilled career pointer for the first loop's slot pointer, and getBolt's index*0x38 + base comes out with the operands the other way round |
| fe/ferider | `loadModels__8cFERiderP13cBEProfileLibP14tBEProfileSlotbi` | 95.81% | equivalent | Retail sets the first loop's slot pointer after the file manager address; ours before, which moves s0's save in the prologue. Tried: the four orders of the count, db and files declarations (90.07% to 92.48%) |
| render/irradiance | `func_00389308__11cIrradianceffffRC8t3Vector` | 54.19% | equivalent | Same arithmetic and constants. The nine SH projections per channel (0.282095, 0.488603, 1.092548, 0.315392, 0.546274) are stored to a stack array, and the cosine-lobe factors (0.858086, 1.023328, 0.886227, 0.247708, 0.429043, 0.743125) fold them into the ten rows. With the source using the constants in retail's literal-pool order, all 11 are hoisted in the same order. What's left is register allocation: retail moves x to $f16, keeps scale and x^2-y^2 in callee-saved registers (11 saved; ours 9), reloads sh[0] from the stack, and addresses rows 0 and 1..6 through two stepped pointers. Tried: the rows through Row(k), a stepped channel pointer, the array outside the loop, the scaled terms as separate locals (38.31%), and the natural sh store order |
| fe/ovstatenewrecord | `onCreateScreen__22cOVState_HEAT_PREEVENT` | 95.85% | equivalent | Register allocation only (same size apart from one hoisted instruction): retail keeps this in s5, the heat in s4 and the character interface in fp, spills the loop limit and spills the score interface; ours swaps this/heat, keeps the loop limit in s7 and spills the character interface. Tried statement order, argument temporaries, array-pointer locals and a format-string local |
| fe/ovstateeventresults | `onWidgetMenu__21cUnknownOVState473E00P7cUIMenuUiUi` | 88.12% | equivalent | v0/v1 swapped around the movz |
| fe/ovstateeventresults | `handleEvent__21cUnknownOVState473E00iPv` | 91.67% | equivalent | Return paths: one instruction longer |
| fe/ovstateeventresults | `onWidgetMenu__21cUnknownOVState473D28P7cUIMenuUiUi` | 88.12% | equivalent | v0/v1 swapped around the movz |
| fe/ovstateeventresults | `handleEvent__21cUnknownOVState473D28iPv` | 91.67% | equivalent | Return paths: one instruction longer |
| fe/ovstateeventresults | `onCreateScreen__21cUnknownOVState473E00` | 84.89% | equivalent | Register allocation: retail keeps human rider in s4 and rewards in s5 (spilling human*4); ours spills the raw index and puts rewards in s6. new_record test is 5 instructions shorter |
| fe/ovstateeventresults | `onCreateScreen__21cUnknownOVState473ED8` | 93.92% | equivalent | Register allocation (retail keeps event-6 late in s7, human in s8) and the 0..3 medal test: retail is a four-compare chain, ours folds to one range test (slti 4) |
| fe/ovstateeventresults | `onCreateScreen__21cUnknownOVState473D28` | 96.57% | equivalent | Register allocation only (same size): retail has human in s0 and medal in s1 (ours swapped), keeps the new_record widget in s2, and the setUnicodeString call args are scheduled in the other order |
| animation/gameanimmap | `func_003150F8` | 97.83% | equivalent | The static initialiser (config/static_inits.txt). Only the region type's layer constant differs: retail loads it as `addiu v0, zero, -1` and reuses the register for the sb and the andi, ours as 0xFF. Layer 0xFFFFFFFF or -1 gives lui/ori (unsigned ctor argument) and 74.62%; (0xFF, 0xFFFFFFFF) is the same 97.83%. A signed tWorldPainterRegionType ctor argument may fix it (shared header, untried) |
| animation/animmodel | `_$_10cAnimModel` | 99.97% | equivalent | Two stack spill slots swapped: retail keeps the in-charge flag at sp+0x4 and the LOD counter at sp+0x8, ours the reverse. Tried: lod declared first, a do-while LOD loop, a tModelPartData& local |
| animation/animmodel | `transform__10cAnimModeliPC5tPose` | 59.82% | equivalent | scale() returns a copy; retail writes the scaled rows in place |
| camera/camera | `updateCamMat__13cSimpleCamera` | 98.96% | equivalent | Written as PSP does it: D_004C53A0 (the racealgorithms axis-swap matrix), the rotation, then translate(t4Vector(-t3Vector(Pose.P), 1.0f)); the stack layout matches. Left: the three position loads/negations come out x, y, z where retail does z, x, y, and retail reuses &CamMat in v1 for translate where we recompute it from a0. Tried: member stores in z, x, y order, a position local, named position/negated locals (98.81%), a t4Matrix& local for CamMat |
| camera/camera | `func_0015E050__16tUnknownFECameraRC8t4VectorT1` | 95.13% | equivalent | updateCamMat inlined (D_004C53A0 and the PSP translate expression, as in cSimpleCamera::updateCamMat): retail keeps &Pose.Q (this+0x30) in a1 and CamMat (this+0x40) in a2, we have them swapped; same position-order difference as updateCamMat. Tried: a const tquat& local for Q, swapping the two w stores |
| camera/camera | `updateCamMat__7cCamera` | 95.15% | equivalent | Same logic, calls and stack layout. Retail keeps sp+0x20 (the getPose/rotation temp slot) in s2 from the prologue and copies the 0.0/1.0 identity constants into the blend loop (mov.s); ours rematerialises the address, and the float and s registers shift from there. The inlined view matrix starts from D_004C53A0, the racealgorithms axis-swap matrix, as in retail. Tried: the PSP translate(t4Vector(-t3Vector(Pose.P), 1.0f)) expression (95.12%; the named locals stay), tPose pose at function scope or per iteration, a block around the inlined updateCamMat, t4Vector(0, 0, 0, 1) for the identity, a 1.0f local, a by-value blend helper (same score as the explicit locals), the two w stores swapped, totalWeight per loop (91.98%) |
| camera/trigger/cameratriggervolumes | `containsPoint__12cCTVolumeBoxRC8t4Vector` | 98.76% | equivalent | Only scheduling at the static axes table: retail stores the `local - Scale` vector before loading the guard, ours after, and the face loop swaps v0/v1 around the -1 scale and the dot product. Tried: the static at the top of the function (83.04%) or before the face vectors (77.60%), unary minus on the axis, `0.0f <` comparisons, an axis reference, one `||` test (97.27%), no w = 1 on the local point (97.51%), a t3Vector round trip (94.01%) |
| camera/race/racealgorithms | `updateCamTargetLate__21cLookAtChaseAlgorithmRC11cChaseSetupfffff` | 97.90% | equivalent | Which float register holds the speed factor |
| camera/race/racealgorithms | `updateDropWithSpeed__21cLookAtChaseAlgorithmRC11cChaseSetupfffff` | 98.20% | equivalent | Float register choice only: the speed-factor block uses ft1/ft2 for fastSpeed and the shared 0.0f where ours uses ft0/ft1 (see the racealgorithms details) |
| camera/race/racealgorithms | `updateHalfPipeCam__21cLookAtChaseAlgorithmRC11cChaseSetupf` | 99.64% | equivalent | Store order of two assigned vector results (HalfPipeFullOut and HalfPipeRotator against their return temporaries); which product register the shared angleInRadians inline uses for (a.a)(b.b) (retail keeps the inbound look's; the (b.b)(a.a) form fixes it but breaks calcPitchHeading); two float registers in the inlined tquat::setAxisAngle. Tried assignment expressions, scoped and named quaternion temporaries, locals in the helper and both argument orders |
| intersect/worldsphere | `IsTriInt__C12cWorldSphereRC8t4VectorN31R8t4VectorT5Rf` | 98.09% | equivalent | The registers holding this and p0 are swapped (s1/s2); Is2SidedTriInt, with the same body, matches. Tried: early returns, a result bool, offset and contact locals, a p0 reference, scalar-first multiply |
| intersect/worldsphere | `isIntersectingPlane__C12cWorldSphereRC8t4VectorT1Rf` | 88.06% | equivalent | Retail stores dist after the abs.s and sets v0=1 early (bc1fl); we store dist first and branch with bc1t. Tried: dist then fabsf(dist), locals for the sum and the abs, a hit bool, if/return true/false |
| fe/fepopup | `getMessageLineWrapSize__12cScreenPopupP7cUITextPCcR8t3Vector` | 95.49% | equivalent | Loop loads: retail reuses the loop-test load of copy[i] as the next character (GCSE across the back edge) and reloads it on entry; ours reloads it at the top each time (v0/v1 swapped). `while ((ch = copy[i]) != 0)` gets the bottom right (95.98%) but loses the entry reload and the copy+i giv for charAdvance. Tried pointer loops (88%), for loops with continue-style i++, int/short/unsigned i, ch typed int, operand orders |
| luno/lunotable | `set__Q24luno10cLunoTableRCQ24luno8cLunoVarT1` | 94.18% | scheduling | retail needs saved registers s0-s4, ours s0-s5 (12 bytes more); code is the same (task 4806) |
| ai/rider | `renderLights__6cRider` | 74.58% | equivalent | Retail returns the loaded mIsRiderOnScreen (0) on the false path with `ld ra` in the delay slot, and sets v0 = 1 after the call; every form tried materialises the 0 or keeps the result in another register |
| ai/control/handplantcontrol | `playHandplantAnim__17cHandplantControl14eHandplantModeQ222cHandplantControlState14eHandplantType` | 96.56% | equivalent | Retail stores the quaternion product to a second, never-read stack slot (0x0) before copying it to Orientation.Q (frame 0x90, ours 0x80); every other instruction matches. Tried a named local (init, assigned, chained, reference), a separate halfTurn local, a t3Vector axis local, a t4Vector or tPose temporary |
| object/crowdman3d | `func_00344E18__22tUnknownCrowd3DSection` | 93.43% | equivalent | Same calls and tests. Retail counts the loop down (31 to 0) with a pointer to the instance ID and a separate i*8 offset for TextureFrame; ours keeps i and shifts it, and the this/instance and graphics/pointer registers swap. Tried: Instances[i] everywhere (93.25%, right loop shape but registers swapped), an explicit pointer increment (90.86%), D_004A5B80 at each call (83.15%), continue-style tests (93.25%), the id copied to a local (89.87%), the NumTextures test inverted (73.99%) |
| object/railmannode | `unloadSection__12cRailManNodeUi` | 99.28% | equivalent | Writing the section test as `(ActiveNode->RailInfo + i)->` gives retail's two separate entry addresses and the beq (95.84% with `RailInfo[i]` in both). Left: the operands of both `addu`s are swapped (retail i*4 + node first, then node + i*4). Tried with it: the pointer form or `i +` in the first test (95.53%), `i[...]`, `&RailInfo[i]`, an unsigned counter (97.41%), `~0`, `&&`, continue, a local node, a tResourceID copy and an entry pointer |
| ai/motion/wipeoutmotion | `func_00137138__14cWipeoutMotion` | 98.85% | equivalent | Same size as retail. The only difference: -fforce-addr keeps the address of the temporary used by the first push (sp+0x3E0) in s0 and reuses it for the applyForce argument of the bounce, so retail's two argument set-ups come out in the other order. `push = ...` as an assignment removes the reuse but adds a temporary; an if block around the rest, other multiply orders, a reference or direct-init for push, a local for the timer rate and an inline board move did not help. |
| ai/motion/wipeoutmotion | `stepGroundMotion__14cWipeoutMotion` | 99.08% | equivalent | Same size as retail. Two spots differ: in the applyForce call on the ground instance, retail keeps the active node in a4 with a plain beqz and sets the info argument in the delay slot, where ours keeps it in a1 behind a beqzl; and the call's argument set-up is scheduled differently around the force temporary. Tried: `info.Inst && info.Inst->m_pActiveNode`, an assignment in the condition, a named force or change vector (all 97.99-99.08%). The patch reset test goes through a short parameter (PSP tIntersectInfo::isPatchResetSurface(short)), which gives retail's lh |
| util/consoleconfig | `numberOfDays__14cConsoleConfigii` | 86.82% | equivalent | Register choice only in the month adjustment (ours copies month to a3 first and uses movn instead of movz) and the 28/29 operand order. Tried leap-first, goto, switch and local-result forms |
| util/menu | `render__5cMenu` | 93.45% | equivalent | Instruction scheduling only: the first height test against the layout, and the order the arrow rectangles load their constants |
| util/menu | `renderUpArrow__5cMenuRC5tRect` | 96.04% | equivalent | FPU register numbering while building the six vertex positions, and where the graphics manager is reloaded before the draw call |
| util/menu | `renderDownArrow__5cMenuRC5tRect` | 91.02% | equivalent | As renderUpArrow, plus the order of the coordinate calculations |
| util/menu | `input__13cTextMenuItem` | 97.74% | equivalent | Only the address of `Text[CursorPos]` before the two shoulder-key loops: retail adds CursorPos to this, then 0x18; ours adds 0x18 to CursorPos first. Tried: a char reference or pointer (several spellings), an index local, an array reference (uses the Text base register instead) |
| intersect/worldline | `__10cWorldLineRC8t4VectorT1f13tIntPrecision` | 96.73% | equivalent | Only where the returned this is copied into v0: retail does it before the volatile vector divide, ours after, so the two quadword copies before it use v0 instead of v1. Tried (3): a named sum local, an explicit operator/ call |
| intersect/overlaplist | `gettyped__12cOverlapListRC9tBoundBox` | 99.98% | equivalent | Same code; only the stack slots of four spilled octant addresses differ (retail 0x18-0x24 in one order, ours two pairs swapped). Tried: either order of the two invalidating stores, deletecount after the callback, a local nash pointer |
| intersect/overlaplist | `getpatchesandinstances__12cOverlapListRC9tBoundBox` | 99.99% | equivalent | Same code; only the stack slots of four spilled octant addresses are rotated (retail 0x28-0x34, ours starts at 0x34) |
| intersect/overlaplist | `staticObjectIntersect__12cOverlapListR19cWorldIntersectTypeP14tIntersectInfoib` | 96.01% | equivalent | Registers of flags, info and max are rotated (retail s7/s6/s5). Tried: a ternary, flags before count, unsigned flags, flags set inside the loop or in the call |
| intersect/overlaplist | `terrainIntersect__12cOverlapListR19cWorldIntersectTypeP14tIntersectInfoiP8tIntHint` | 99.42% | equivalent | Only the registers of info and &t4Vector::Zero are swapped (s7/s8). Tried: a walking output pointer, a per-hit reference and a per-hit pointer |
| main/memcard | `OnHighlightNextDevice__17cMCOverlayManager` | 97.44% | equivalent | The `mMaxDevices == -1` early return: retail branches to the shared epilogue, ours restores s0 in the delay slot. Tried for(;;)/while(true), operand order of the final compare |
| main/memcard | `OnHighlightPrevDevice__17cMCOverlayManager` | 93.59% | equivalent | Loop entry: retail jumps into the loop with `s2 = 1` set in the branch delay slot; ours sets s2 before. Same attempts as OnHighlightNextDevice |
| main/memcard | `SetState__17cMCOverlayManager22tMCOverlayManagerState` | 93.17% | equivalent | Only the kMCOverlay_CreateFile case: in the Settings branch our allocator swaps the registers of format and mFileName (s1/s2), so it keeps mFileName in one more saved register (frame 0x670, not 0x660) and the three sprintf tails are not cross-jumped into one. Every other case matches, in retail's case order (not enum order). Tried: a single sprintf after the if/else with argument locals (91.80%), a switch on mFileType (92.07%), a local mFileName pointer (91.83%), &mFileName[0], buffers at function scope, all six buffer declaration orders |
| main/memcard | `ManagerLoadSaveUpdate__17cMCOverlayManager` | 91.28% | equivalent | Same logic and calls. Retail turns the two failed-state tests (`mState != SaveFailed && ...`, the second also `mLastCheckDevice >= 0`) into a 0/1 value with an xori/beqz chain and tests that; ours branches with beq. A file-local inline bool helper gets 93.88% (xori still differs), but the PSP debug build writes the tests inline in the if, so I kept them inline. Also tried: `!(a \|\| b)` forms, a (bool) cast, a ternary, a switch helper, int/bool return types |
| fe/festatebigradio | `updateButtonsText__19cFEStateRequestLinei` | 97.53% | equivalent | Only the owned-song branch: retail copies the 64-bit playlist into a0 for the later selected test and uses v1 for the mask, ours keeps one register (one instruction fewer). Tried (7): nested ifs, the selected or only test in a local first, a playlist local, the add case first |
| fe/festatebigradio | `onWidgetMenu__19cFEStateRequestLineP7cUIMenuUiUi` | 95.14% | equivalent | Same tests and calls; retail keeps the shared `return 0x10` block inside case 6 and returns 0x101 on some paths with an explicit branch, ours shares the later copy (two fewer instructions) and holds the owned bit in v0 instead of v1. Tried (12): case orders, the case 6 tests as ||, nested ifs, explicit returns, a trailing return 0x10, two forms of case 8 |
| fe/festatebigradio | `updatePlayListCheckMarks__19cFEStateRequestLine` | 88.76% | equivalent | **MATCHES with -g** (flag on hold; see docs/notes/compiler_versions.md). Same size; only the row test block differs: ours schedules `li a1,1` and the loop increment above the branch and keeps the icon in a2 (retail a3). Tried: index local, the sum written twice, reversed compare, swapped operands, continue form, a song getter, unsigned song, setVisible before reading the song (worse) |
| object/flexbridgenode | `applyForce__15cFlexBridgeNodeRC14tIntersectInfoRC8t4Vector` | 95.87% | equivalent | Same instructions and frame; retail computes the node address twice (two `mult` by 0x50, the F one in a3 and the T one in a1) and hoists both, with the 0x50 constant, above the invMult/scale, where ours computes it once. Tried (10): nodes[index] twice through a Nodes local (two mults, but late: 92%), Mesh.Nodes[index] twice, node reference or pointer, separate F/T references or pointers, a ForceScale local, a torque local |
| object/flexbridgenode | `updateIntersectInfo__15cFlexBridgeNodeR14tIntersectInfo` | 95.35% | equivalent | Same VU0 sequence; retail's frame is 0x10 smaller (it reuses the slot of the XAxis * W temporary for the arm vector and the position's slot for the velocity) and keeps the XAxis address in a register. Tried (10): an index and nodes local (needed for the load order), reusing the position or a named arm vector, uninitialised declarations, one declaration statement, const reference bindings, the whole cross term inline |
| object/flexbridgenode | `updateGrid__15cFlexBridgeNode` | 99.03% | equivalent | Only the y and z min tests of the bounds loop differ: retail moves the old minimum into ft0 before the compare and copies the hit coordinate through fv1 (bc1f, no branch-likely), like a value-returning accessor (the PSP calls t4vect::y()/z() four times each); ours computes the result in fv1. The x test matches. Tried (8): if statements, <? , a scalar y local, all three components in locals, reversed compares, the min/max inits after getRootTransform (92%) |
| object/flexbridgenode | `setupGrid__15cFlexBridgeNode` | 99.74% | equivalent | Same code and frame; only the stack slots of four spilled values are rotated (retail: &BoundBox 0xF0, &colours 0xF4, numFaces-1 0xF8, &oldBox 0xFC; ours puts &BoundBox last). Tried (12): a BoundBox pointer taken early, oldBox declared first or assigned later, a lastFace local, the local arrays in other orders or declared later, the pad inline or BoundBox.expand, the node from the instance local, numVerts/numFaces/graphicsMan in other orders, the grid pointers declared apart |
| fe/festatecharequip | `onWidgetMenu__17cFEStateCharEquipP7cUIMenuUiUi` | 97.65% | equivalent | Register choice only in event 6: retail keeps the selected index in a0 and the item in a1, ours the other way round. Tried: no item local, the item declared first, a menu local, a function-scope index, a default label before the case |
| fe/festatecharequip | `func_0019B180__17cFEStateCharEquipi` | 98.98% | equivalent | Callee-saved register names only: retail has the profile in s3 and the mItems address in s4 (ours s4/s3), and the store-mode loop counter and mItems base in s5/s6 (ours s6/s5). Matching loop shape: both loops as index for loops, the store-mode add guarded by `!(flags & 0x20) ? (entry->Unknown2 & 2) : func_0019AFD0(...)`. Tried: MEM_fill(&mItems), split declarations of profile and count, no equipping local, loop 1 as one || condition (fixes the registers but hoists the -1 compare constant into s8: 95.19%), loop 1 as a ternary, nested ifs or goto; earlier: pointer and countdown loops in eight forms |
| fe/festatecharequip | `onWidgetEvent__17cFEStateCharEquipP8cUIThingUi` | 91.88% | equivalent | Callee-saved registers only: retail has this in s0 and the widget in s2 (ours s1 and s0), which also changes three branch-likely delay slots. Tried: a row-width pointer local, a folder-stack local (folds the -1 index), a widget local, an if (widget) block |
| fe/festatecharequip | `__17cFEStateCharEquipP9cUIEnginecbT3` | 85.79% | equivalent | Instruction scheduling only: retail builds each texture-bank element lookup as engine in s0 with +0x58 added after the call (ours folds +0x58 first), keeps the store run of mNumItems/Unknown960/mLoaded and the -1 stores in a different order, and loads the SSXApp pointer later. Tried: mpEngine/getEngine(), an engine local, a hash local, a file-static inline lookup helper, store-run reorderings, the vector stores in three orders, split switch cases (best), a path local before the file-manager call |
| bx/math3d | `fATan__Q22EA4Mathf` | 96.84% | equivalent | Only the x < -1 branch differs, in scheduling: retail loads the first coefficient in the bc1f delay slot, the compiled code the last one. Tried: inline Horner forms, coefficient locals per branch and at the top, all 24 declaration orders, six forms of that return |
| bx/math3d | `fASin__Q22EA4Mathf` | 96.31% | equivalent | The same delay-slot difference as fATan, in the x < -1/sqrt(2) branch: retail loads the first coefficient (D_004A3EE0) in the bc1f delay slot, ours the last. Tried: t first, an x*x local, no coefficient locals, a 1.0f local |
| ai/rider | `rotateOrientation__6cRiderRC8t4Vectorf` | 85.39% | equivalent | Retail builds the rotation quaternion at sp+0x10 and swaps which saved register holds this/axis; the VU0 product and the call match. Tried (2): tquat local, t4Vector local cast to tquat |
| ai/rider | `cleanupAfterPutAt__6cRiderb` | 95.8% | equivalent | Only the first instruction of the reset branch: retail puts `lw a0, SSXApp` in the beqz delay slot, ours the `this + 0x6C0` adjust for the getAIIndex virtual call. Tried: locals for the controller, the game and the app, a cBeing cast |
| ai/rider | `doLegIK__6cRiderRQ26cRider8tLegInfoRC5tPosef` | 99.52% | equivalent | Stack slots only: retail keeps the frame at 0x1B0 and reuses the knee quaternion's slot for the later temporaries; ours is 0x10 bigger with the temporaries one slot up. An inline PSP tPose::xform(const t4Vector&) in vector.h gives 99.57% (not submitted: vector.h queue). Tried: a block-scoped bend, no kneeFoot/calfEnd locals, two unit-vector locals, reusing bend for the turn |
| ai/rider | `RenderShadow__6cRider` | 99.55% | equivalent | Only register naming in the foot-offset sum at the start: retail loads SkelMatrices into v1 and the copied row into a0, ours the other way round (8 instructions). Tried: pointer arithmetic, an assigned t3Vector, index locals, a model local, a graphics local, 0.5f first, a named sum (97%), PSP getSkelMatrices() |
| ai/rider | `updateSkeleton__6cRider` | 99.39% | equivalent | Stack slots and register naming only: the board-align quaternion's field stores (retail stores w first), the child-bone index register, and the leg-IK temporaries sit 0x20 higher (retail frees the child bone pose; a PSP tPose(P, Q) constructor may be why). Tried: setAxisAngle in each branch (needed), branch-local quaternions copied into turn, a tquat(turn) copy, poses[] store order (needed) |
| ai/ai | `InitPlayers__3cAI` | 94.14% | equivalent | Register allocation: retail keeps the player counter in $fp and the human count on the stack; ours is the other way round, which also swaps two saved registers and adds two instructions. Tried: declaration order, const/reference count, no count local, counter increment placement, indexing the arrays by each counter |
| main/sectionman | `activate__11cSectionMan13eBELocationID15eSectionManMode` | 98.23% | equivalent | Only the `sky != 49` test after setSky differs: retail does `xori v0,s6,0x31; beqz`, ours `li v0,0x31; beq` (one instruction shorter). Everything else matches with `int sky = 49; if (...)`, which may help load too. Tried: bool and int locals, inline predicates, `sky ^ 49`, `== false` forms and ternary sky declarations; separate locals get hoisted above the loop |
| main/sectionman | `load__11cSectionMan13eBELocationID15eSectionManMode` | 92.90% | equivalent | Retail keeps the sky default (0x31) and the loop constants in s5-s7 and builds the -1 compare differently; ours shifts the saved registers by one. Tried (3): mode in place or a new variable, the sky default as if or ternary |
| fe/festatenetaccount | `func_001AC408__21cFEUseExistingAccount` | 90.00% | equivalent | Same two checks; retail builds the result with `li v1,1` and `movz v1,zero,v0`, ours with `sltu` |
| fe/festatenetaccount | `func_001ABCD0__11cFEStateNetPCcP8cUIStateUii` | 95.60% | equivalent | Only the order of four instructions around the cBXString temporary: retail stores D_004A4E8C before the constructor call and sets its this in the delay slot; ours the reverse. Tried the store before and after taking the lobby pointer, inline setters and a const reference temporary |
| fe/festatenetchallenge | `func_001B1A08__29cFEStateOnlineCharacterSelectbT1` | 92.50% | equivalent | Same code; the registers differ where the 5-bit draw layer is put back into mAttr |
| fe/festatenetchallenge | `func_001AF098__22cFEStateChallengePopupb` | 94.50% | equivalent | Same code; at the end retail loads the AI count (D_004A4E8C) before the list box pointer, ours after |
| fe/festatenetchallenge | `func_001B3D20__16cFEStateChatRoomib` | 87.79% | equivalent | Same calls and branches; retail sets up the arguments and the colour stores in the clearing loop differently |
| fe/festatenetmessenger | `func_001A4E28__20cFEStateNetMessengerP17tUnknownUserReply` | 98.20% | equivalent | In the 'iper' branch s2/s3 (the message and the constant 1) are swapped, and so are the message's two stores |
| fe/festatenetmessenger | `func_001A5128__20cFEStateNetMessengerii` | 79.50% | equivalent | Same instructions count and calls; the float operations around the position copy are scheduled differently |
| fe/festatenetmessenger | `func_001A6978__20cFEStateNetMessenger` | 98.40% | equivalent | Only the first loop's end: retail puts offset++ in the delay slot of the row < 15 exit |
| sound/ssxSpeech | `func_002A1E68__9cSSXAudioP6cRider` | 92.41% | equivalent | Same size. The jump table's case 5 (a movn on a constant 1 in retail), the register holding D_00536730[0], and one shared movz tail in the ranking branch. Tried (14): if chains, switches, inline helpers, bool and int flags |
| sound/ssxSpeech | `func_002A1028__9cSSXAudioi` | 97.08% | equivalent | Retail sets the early return value 1 in the bltz delay slot; ours moves the call setup there. Tried (12): early returns, nested and combined ifs, result locals |
| object/crowdman3d | `func_00343C60__11cCrowdMan3dG11tResourceID` | 83.14% | equivalent | The inlined add(): retail keeps a byte-offset induction variable for the instance slots next to the slot pointer, so it saves one more register (frame 0x50, ours 0x40). Tried a slot reference, `==` against Invalid(), a direct -1 compare |
| object/crowdman3d | `func_00344898__22tUnknownCrowd3DSectionUi` | 85.22% | equivalent | The inlined remove() loop: retail forms the slot pointer inside the outer loop, ours hoists it and saves one more register (frame 0x80, ours 0x90). Comparing m_ID by hand gives 92.8% but breaks func_00343F38, which shares remove(). Tried a by-reference parameter, continue, a local ID |
| util/bxps2memcard | `func_002C53E0__11cPS2MemCardiPUs` | 91.40% | equivalent | Only the status dispatch: retail branches straight to the first strcpy when the card is not formatted and reloads the row address before reading Result; ours goes through the switch with -2. Tried: an \|\| chain (85.90%), an entry pointer (88.40%), a nested switch (70.07%), a status local (87.32%) |
| wscript/wscriptman | `doOnCollideScript__11cWScriptManPC12tCollideInfoPC14tIntersectInfoP6cBeing` | 99.89% | equivalent | Only the script ID's stack slot: retail has the ID at sp+0x24 and the cLunoVM at sp+0x20, ours the other way round. Tried: other ID declarations and comparisons, and an inline for the local-table branch |
| wscript/wscriptman | `checkGate__11cWScriptManG11tResourceIDN21` | 98.48% | equivalent | The second instance lookup goes through a1 in retail (a bnel/b shape the other two lookups don't have), and the registers for the from/to instances and for the distance and factor floats are swapped. Tried: every declaration order, a temporary for the second lookup, other places for the factor |
| fe/ovstatemap | `setupMenus__15cUITemplate_MAP` | 99.46% | equivalent | Only the ConfirmMenu_Yes/No tail: retail keeps the widget pointer in s1 (the menu-text pointer's register), ours in a2. Writing it with the function's `text` variable gets s1 there but swaps s0/s1 in the first half (98.6-98.8%). Tried: a loop-local text pointer, declaring the goal-loop counter first. The `empty` flag, assigned twice, gives retail's two xori/beqz tests of the 0x17 empty-slot marker |
| fe/ovstatemap | `onWidgetEvent__15cUITemplate_MAPP8cUIThingUi` | 97.22% | equivalent | Block merging (cross-jumping) only: retail keeps its own copies of the peak popup's "no" tail (setupMenuFocus, setupLayout, setupPopup) and of the goal menu's locked sound, which ours merges with the case-6 and location copies. Retail also tests the free-ride game mode (`!= 4`) with xori/beqz where ours loads 4 into a register, sets up the SPG_Peak%dGoals sprintf arguments in the other order, and has one nop in a struct-copy loop. Tried: `return 0` in the unmerged blocks, `!(mode == 4)` |
| fe/ovstatemap | `setupPeakInfo__15cUITemplate_MAP` | 96.48% | equivalent | Same frame (0x3B0) and calls. Nested skip bools (`bool skip = ev == 4; if (!skip) { skip = ev == 6; ... }`) give retail's xori/beqz tests of the excluded game events, and declaring missionsDoneF/missionsTotalF next to collectedF gives retail's six saved float registers. Left: `this` is in s5 (retail s3), shifting the other saved registers; the first race loop hoists the 0x6c element size into s4 where retail reloads it each pass; the last event test is `daddu`/`movz` where retail has `movn counted, 1` (and an extra copy of the event). Tried for the last test: `counted = ev != 8`, `if (ev != 8)`, one combined `||` skip, a separate skip test (93-96%) |
| main/gamemodehandler | `raceFinish__17cGMMPSlopeHandleri` | 99.60% | equivalent | The %hi registers of uiFinalScores and D_005366A8 are swapped (a1/a3) |
| main/gamemodehandler | `init__14cGMRaceHandler` | 99.86% | equivalent | In the second inlined addQualifiers fallback, retail loads iCharacters into v1, ours into v0 |
| ai/ridercollide | `isRailBoardIntersect__6cRiderRC8t4VectorT1` | 98.18% | equivalent | Only vector temporaries on the stack and one instruction position: retail takes the first nearest point one stack slot lower than the result temporary, and does `mov.s fv1, ft2` of the second clamp two instructions earlier. Tried: named or unnamed nearest points, offset and rejection vectors, scoped locals, `along * axis` against `axis * along`, and a distance local |
| ai/ridercollide | `checkHandplantCollisions__6cRiderb` | 97.34% | equivalent | Retail has a 0x10 larger frame (the handplant info at sp+0x10 and the query point at sp+0x90) and loads the climb-speed limit before Velocity.z. Tried: a conditional expression for the direction, one or two point variables, an offset local and the reversed comparison |
| ai/ridercontrol | `isChangeFakieGround__6cRider` | 94.71% | equivalent | Same instructions and flow. The code in place, `t4Vector t; t = Orientation.Q = rotated;`, gets retail's 0x70 frame but stores the dead copy in a different order. Dropping `t` and keeping `Orientation.Q = rotated;` scores 96.47% but leaves a 0x60 frame. Retail's frame is 0x70 against our 0x60: retail also stores the rotated quaternion into a dead 16-byte local at sp+0x0 (a `sq` in the delay slot of updateOrientationImplicit), with the flip quaternion at sp+0x10 and the up copy at sp+0x20. Tried: `t4Vector t; t = Q = tquat(0, getUp()) * Q` (94.9%, right frame, stores reordered), a named flip quaternion, a tquat local, and `t = Q = rotated` |
| ai/ridercollide | `checkOpponentCollisions__6cRider` | 99.96% | equivalent | Identical but for one scratch register: the `toOther / distance` shove direction uses v1 for the float bits where retail uses v0 (two instructions). Tried: `(1 / distance) * toOther`, a separate declaration and assignment, one combined range test, and `theirs` hoisted (worse) |
| ai/ridercollide | `checkRailBodyCollisions__6cRider` | 97.42% | equivalent | Only the stack layout and one saved register differ: retail has a 0x10 larger frame, keeps &info in s3 and sp in s2, and places the collide info at sp+0x150 and push, oldVelocity and delta at sp+0x90..0xB0. It also branches straight out of the `speed > 0.001` test, where we set a flag first. rider.h now declares it as returning bool (retail returns 0/1). Tried: declaring delta, push, oldVelocity, landInfo and collide right after info (96.59%) |
| ai/rider | `updateTerminalVelocity__6cRider` | 98.22% | equivalent | Retail computes the surface step flag into v0, then copies it into v1 in the branch delay slot (ours sets v1 directly), and has one extra nop before the interpolation loop. Tried bool/int locals in several orders, a ternary and inline helpers |
| ai/rider | `initAlways__6cRider` | 97.15% | equivalent | Only the switch that picks the start point: retail sets the arguments per branch (`bnezl` with this in the delay slot) and shares the call's tail. Tried every case order with a call per case and with index/type locals, and if chains |
| online/dnasman | `func_002562D0__16tUnknownDNASAuth` | 97.74% | equivalent | Only the 8-byte key copy: retail loads it with ldl/ldr straight off $gp, ours forms the address in a register first (-fforce-addr). Tried a struct copy, memcpy from an array or struct, const, non-const and unit-defined data, and a packed 64-bit field |
| fe/festatenetconfig | `func_001B4888__17cFEStateNetConfigiii` | 93.19% | equivalent | Same size. Retail keeps the popup id in s8 and the cancel flag on the stack (ours the other way round), and shares one sprintf call between other cases than ours. Tried: int and bool flags, declaration orders, popup->info against an info pointer, a ternary |
| fe/festatenetconfig | `func_001B4CD8__17cFEStateNetConfig` | 94.98% | equivalent | Registers (the loaded count and the loop bound) and the order of the last two stores in the no-settings branch and at the end. Tried: a count local, name pointer placements, store orders |
| fe/festatenetchallenge | `func_001B1B98__29cFEStateOnlineCharacterSelectiib` | 96.27% | equivalent | The char digit adds three shift instructions; with an int digit retail's instructions match less well (92.86%): retail keeps one widget name pointer on the stack, ours in a saved register. Tried: declaration and assignment orders, a shared loop counter, number inside the loop |
| ui/uimenu | `onInput__7cUIMenuPC8cUIInput` | 98.0% | equivalent | Retail tests the inlined cUIThing::isEnabled and isHorizontal as bool values (sra/andi, xori/andi). With both defined in the class in uithing.h the function MATCHES, but _Unknown/cUIThing_isEnabled and cUIThing_isHorizontal define them out of line, so this needs those two stubs folded into the header (a split with #pragma implementation). Tried casts, == 0, ^ 1 and negated forms on the mAttr reads |
| ui/uilistbox | `onInput__10cUIListBoxPC8cUIInput` | 91.0% | equivalent | Same cause as cUIMenu::onInput: retail tests the inlined cUIThing::isHorizontal as a bool (xori/andi) and evaluates the two onWidgetListBox event numbers with branches, but isHorizontal is out of line in uithing.h, so the mAttr reads give an if-converted movn and a different load order. The sound registers also come out swapped (s2/s3) and the two flags-to-sound blocks are laid out the other way round. Statement order, calls and constants are all retail |
| camera/race/racealgorithms | `func_001673F8` | 97.93% | equivalent | The static initialiser (config/static_inits.txt): cfm_sav.h, worldpainterquery.h's region types, D_004C53A0, the camera shake table and persistentPlayerChoiceType. The only real difference is the file-static region type's layer: retail loads `addiu v0, zero, -1`, ours 0xff (the same as animation/gameanimmap func_003150F8; fix the two together). Tried: the region type before or after the persistent-type initialiser, (-1, 0xFFFFFF), and a signed tWorldPainterRegionType constructor (no change, also for gameanimmap). The other rows are retail raw `lui 0x4c` / `0xNNNN(reg)` %lo operands against cfm_sav.h statics (the func_002B8818 checker limitation) |
| camera/race/racealgorithms | `calcPose__21cLookAtChaseAlgorithm` | 99.59% | equivalent | Only t4Matrix::translate's vector operand: retail forms &Position in a register (`addiu v1, s0, 0x40` then `lqc2 vf8, 0(v1)`), ours loads `0x40(s0)` directly. translate's "r"(&v) form would match this but drops cScriptManualAlgorithm::getPose to 98.91%, so the "m" form stays (see "Inline asm in the shared math headers") |
| sound/crowdsys | `func_002A5D08__21tUnknownCrowdInstanceR12cSndPlayOptsi` | 98.69% | equivalent | Only the first entry search (the shared-sound loop): retail keeps the j < 3 counter plus three induction registers, ours strength-reduces it to an end-pointer compare like the second loop. Tried: j outside the loop, a while loop, j <= 2, a 1-based loop (97.41%), an entry pointer local (94.16%), storing the slot first (94.53%), j = 3 instead of break |
| render/bxshadow | `CalculateShadowProjection__13cPlayerShadowRC8t3VectorN21PC8t4MatrixPC8t4Vector` | 97.26% | equivalent | Two things left. (1) mProjPos = pos - t3Vector(0, 0, 0) (PSP: pos - norm * distance, distance a local 0): retail has no sub.s there but keeps both temporaries, ours subtracts; a named zero local drops the subs but costs a 16-byte frame slot (95.39%), mul by a literal 0 keeps the muls. (2) Stack slots of the translation and loop vectors (retail reuses the rotate temporary's slot for the loop's p) and the FLT_MAX loads come earlier. Tried: column 3 cleared before the rotate (88.58%), a named projPos (95.61%), bounds declared at the top or per axis (89-92%), block or helper scopes for the translation (95.95-96.67%) |
| online/lobbyman | `func_00261460__8BuddyMan` | 86.67% | equivalent | Only the final set: retail does `addiu v1, zero, 1; movz v1, zero, v0` for the UnknownE0 test, ours `sltu v1, zero, v0` (one instruction shorter). The value-bool form gives retail's xori/beqz UnknownD8 test. Tried (12): `result = E0 != 0`, `if (E0) result = true`, a ternary, if/else, set-then-clear, an int result, a bool local for E0, early returns, `C8 && !d8 && E0` returns (with and without the bool local), and `result = !d8 && E0` |
| ai/control/handplantcontrol | `update__17cHandplantControlRC13tHandplantCmd` | 98.7% | equivalent | Only the balance-mode tilt rate differs: retail loads 5.5 before 4.0 and keeps the fast term (t*5.5 + s*1.5) in $f1 and the slow term (t*4 + s) in $f0, with abs.s before the Terminus store; ours swaps the two registers. The PSP order (t = min(EnterSec / X, 1); slow; fast; t reused for fAbs(tilt); fast*t + slow*(1-t)) gives 97.7-98.3%. Tried: both declaration orders, constant-first products, a named rate, a separate tilt local, the blend in both operand orders, dt first or last (97.1-98.7%) |
| util/localefile | `getStringByHash__11cLocaleFileUi` | 83.5% | partial | Binary search of the hash table. Retail schedules low=0 before the header test, tests the first midpoint before the loop, keeps three copies of the table pointer, and returns 0 straight from every miss. Ours (an inline search returning an index or -1) adds a -1 test and orders low=0 differently. Tried: one function with while (80%) or do-while (76%), the helper returning the string (77%), the high check in the caller (77%/72%), a nested index helper (64%), != -1 (81%) |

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
- eamath.h: `cSinCosTable::sincos` (PSP name; out of line in the PSP build) is plain C++ over the D_00504FB8 table.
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

## util/menu: render__5cMenu, renderUpArrow, renderDownArrow

- **Best:** 93.45%, 96.04% and 91.02% (check_func.py).
- **Differs:** scheduling and FPU register numbering only.
- **Tried (arrows):** all 120 declaration orders of the five coordinate locals (this took the up arrow from 86% to
  96%), a local for the 3-pixel step, and swapped operand order.
- **Tried (render):** a limit local before the layout, named arrow rectangles and `tRect::set`; no change.
- **Needed for the match:** cGraphicsMan::SetTexture stores through a `short*`, which makes retail's reload of
  TheGraphicsMan; the layout totals are a tRect declared before the rectangle array.

## fMax register order (cAngleMenuItem::input)

The g++ maximum operator (`a >? b`, which compiles to `max.s`) fixed this for cFloatMenuItem::input and
cRGBTitleMenuItem::preRender: `EA::Math::fMax`'s inline asm numbers the operands the other way round.
cAngleMenuItem::input uses `>?` too but still numbers the FPU registers of its step/clamp block differently.

## wscript/wscriptman: init__12cCollectPool (77%)

Sets PoolId to 0xFFFFFFFF, clears Size and NumInstIds, then fills InstIds[64] with tResourceID::Invalid(),
counting down from the last entry. Retail builds the fill value with `lui/ori` (an unsigned 0xFFFFFFFF, like
PoolId) before the loop; ours gets `addiu -1`. Tried: assigning `m_ID = 0xFFFFFFFF` directly or through a
setter (81%), and Invalid() with an initializer (77%).

## ui/uithing: applyPivot__8cUIThingP8t3VectorRC8t3Vector (98%)

Only register numbering differs: retail keeps the pivot bits in a0 (this is dead after the load), ours in v1.
Tried the bits as int/unsigned char/char locals and reading mAttr.mPivot each time (worse); the
(pivot & 1) == 0 form is the closest.
## fe/fepopup: centerOffset__12cScreenPopup (81%)

Returns (640 - mvCurSize.x) / 2 - mvPosTitle.x unless mbCenterText, else 0. Retail branches over the
computation to a shared `return 0`; the closest so far keeps the result in a local initialised to 0. A plain
if/return was 52%.

## scripter/ssxscriptengine: GetBankNumberByDataIdentifier__16cSSXScriptEngineii (99.83%)

Returns the first bank from startBankNum on that is in use and holds dataIdentifier, or -1. Same behaviour and
instructions; only the loop's base pointer differs: retail walks a pointer to each bank's dataIdentifier field
(+0x62C, reading asyncHandle at +4 and dataBankHandle at -4), this build walks the bank start (+0x628). Tried
indexing and a pointer to the bank; the IsAvailable() test comes first in both.

## ui/uistatestack: pop__13cUIStateStacki (85%)

Walks `count` states from the top of `mStack`, setting each one's mode to 6 and mPendingDelete, and returns the
state it stops at (0 if the stack runs out). Same behaviour. Retail loads the two bit-field masks (-0x3F01,
-0x81) before the loop and exits through a `beqzl` that shares the return; this build loads them inside the loop
after the null test and returns through its own path. Tried: `break` on null (69%), the null test in the loop
condition (69%), `if (state) {...} else break;` (31%), the PSP's `if (state) {...}` without a break (70.5%), and
`return 0` / `return state` inside the loop (85%).

## scripter/scriptdbobject: GetAvailableEntities__21cScriptDatabaseObjectiPP13cScriptEntityi (88.39%)

Copies up to maxEntities entities that aren't in use and aren't reserved for another player into the output
array and returns how many. Same behaviour and structure; retail allocates the loop's registers differently
(and keeps both a record pointer and its next value). Tried: indexing `mEntityDatabase[i]` (86%), walking a
record pointer (88.4%).

## fe/ovstates: onWidgetMenu__15cOVState_REPLAYP7cUIMenuUiUi (88.5%)

Returns 0x101 (cUIState::onWidgetMenu's value, inlined) for events 2-5 while the popup menu is up, else 0.
Retail builds the result straight in v0 (`movn v0, zero, v1`); this build keeps it in a0 and copies it to v0
at the end. Tried: a switch on cases 2-5 (compare tree), `event >= 2 && event <= 5` and `event - 2 > 3`
forms as ternaries, early returns, if/else, and with or without a `result` local (best: a local initialised
to 0 and assigned the ternary).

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
| fe/feboltfilemanager | `func_0019D140__23tUnknownBoltFileManageri` | 79.25% | equivalent | Same loops; retail copies the group argument to a second register before the first multiply and hoists the 0x12000 stride out of the outer loop differently. Tried: a bestGroup local, reassigning the parameter, `continue`, direct indexing |
| fe/feboltfilemanager | `func_0019DD10__FPCvT0` | 88.94% | equivalent | Retail loads the manager pointer after both index multiplies and uses other registers. Tried: key locals in either order, pointer arithmetic, a slots pointer, a static inline accessor |
| fe/feboltfilemanager | `func_0019DE18__FPCvT0` | 88.94% | equivalent | As func_0019DD10 (type 0xB) |
| fe/feboltfilemanager | `func_0019DF20__23tUnknownBoltFileManageri` | 99.29% | equivalent | Only the register and scheduling of the entry slot address (a0 in retail, a1 in ours), plus retail's %lo(D_B4008) splat symbol for the constant 0x4008. Tried: a slots pointer outside or inside the loop, index-first addition |
| fe/feboltfilemanager | `func_0019E070__23tUnknownBoltFileManageri` | 99.29% | equivalent | As func_0019DF20 (type 0xB) |
| be/bedbprofile | `func_00151C90__13cBEProfileLibib` | 96.25% | equivalent | Only the last condition's branches (and a return-0 block that follows from them) differ: after the equip/wasEquipped tests retail keeps `bnez equip` to the return 1, ours knows equip is set there and branches unconditionally. Tried both clause orders, nested ifs, early returns, xor and ternary forms, a bool return type and local result flags |
| fe/festateruleselect | `func_00193DE0__22cFEStateBraggingRightsiii` | 95.23% | equivalent | Assembler layout artifact: the source is unchanged and matched on main; ee-as adds a nop before each of the four backward branches once the unit's earlier functions are decompiled (cc1's output has none). An 8-byte dummy function anywhere before it makes it MATCH again |
| be/bedbbolt | `func_0014D368__14cUnknownBoltDBP16tUnknownCharBolt` | 84.36% | equivalent | The pointer-difference prologue's register order and the loop's single exit. Tried: early returns, a single index result, an index loop and a pointer loop |
| be/bedbbolt | `func_0014D068__14cUnknownBoltDB` | 98.60% | equivalent | One nop short: retail keeps each looked-up slot in a0 and the record count in a2; ours uses v0/a1 and a0. Tried (30): pointer and index loops, reused and separate slot locals, inline accessors and helpers |
| be/beintnewrace | `getPlatinumGoal__C19cBENewRaceInterface13eBELocationID12eBEEventGoal` | 74.55% | equivalent | Block layout only: retail emits the shared return -1 inline after the first goal tests (later goals branch back to it) and the plain table-value return right after the location test; ours puts the shared -1 return last and pads. Tried (6): nested/early-return/else-if forms, goto-free reorderings, member-offset and cast forms for the +0xE column |
| world/ps2chunkresolve | `func_003AC508__16cPspChunkResolveP15tInstanceRecordP12tModelRecordP14tUnknownDmaTag` | 99.15% | equivalent | In the branch for a chain that ends after one pair, the block address is built in the other register (retail a0, ours v1), which also swaps the registers of the packed tag stores. Tried: int, unsigned and pointer locals, either operand order, a two-step add, reusing the address pointer |
| network/gamecomm | `func_00258F20__9cGameCommiUi` | 95.89% | equivalent | Same instructions and order; the tail (min of the two ticks, then (x/60)%60) allocates registers differently: retail keeps the tick in a0 and the other tick in v1 and builds the 0x3C constant three times, ours reuses a1/v1 and one constant. Tried: ternary min, `<?` in both operand orders |
| shape/cmn/creates | `SHAPE_createsize__Fiiiiiii` | 94.37% | equivalent | Same instructions; retail aligns the size twice (before and after the palette size) and schedules the palette size division one instruction differently (its sign fix-up is built with the product still in v0, ours precomputes v0+0xE into another register). Tried: separate size/palette locals, either operand order of the final add, sizeof(SHAPE) for the header |
| network/gamecomm | `func_002583A8__9cGameCommUii` | 90.60% | equivalent | Retail loads cCommSystem::mCommSystem after the last stores; ours loads it earlier. Tried: a reference local, an inline getter, either order of the last stores |
| network/gamecomm | `__9cGameCommii` | 97.38% | equivalent | Same instructions; GCC hoists two more constant stores to the front of the member initialisation than retail does: ours stores `mOverlayTimeout` (0x64) and 0x9C first, retail keeps them where the source has them (after 0x2C and after 0x90) and hoists only 0x68, 0xAC, 0x0. Moving those two statements, a separate statement order and a read-queue pointer loop were tried. |
| network/gamecomm | `updateMessageDisplay__9cGameComm` | 97.90% | equivalent | Same instructions and branches; retail keeps this in s3 and the hud state in s2, ours the reverse. Tried: a cUIStateStack* local, declaring the hud/text locals in other places, one chained expression for the hud lookup, !ui |
| network/gamecomm | `syncGame__9cGameComm` | 88.94% | equivalent | Same calls and branches; retail keeps the seed pointer and the version pointer in s0 and the networkOpt address in s3 (frame 0x50), ours needs a fourth saved register (frame 0x60), and the wait loop tests `mState ^ 0xE` at the bottom against our top-tested copy with a constant in s0. Tried: a seed local before or after the branches, `cBE::getBE()` for the player interface, loop forms. |
| render/bxps2tex | `func_00367F18__10cPS2TexManiRC5tARGBRPUl` | 95.77% | equivalent | Same instructions; the packet pointer and the constant 1 swap registers (a1/t0). Tried every head store order, the union and declaration placement, and `packet += 14` |
| render/bxps2tex | `func_00368170__10cPS2TexManiRPUlT2` | 88.19% | equivalent | Retail tests the 256-byte minimum as `0xFF < size` (slt with 0xFF in a register, movn) and builds max(qwc, 1) twice from one compare with 0 in a register; the BITBLTBUF store then lands later. Tried >=, <, `>?`, ternary and helper forms |
| render/bxps2tex | `func_00368970__10cPS2TexManiiRPUl` | 84.51% | equivalent | Same instructions and order; retail keeps `this`/id in t8/t9 and copies `context` to t1 up front, ours needs one more saved register (s5), so every register after it shifts. The texLevelSize(info, level) helper form is the closest (81% with width/height arguments) |
| render/bxps2tex | `AddTexture__10cPS2TexManPCcT1UiUiUi14eGMTexelFormat13eGMClutFormatT114eGMTexLockTypebi` | 89.77% | equivalent | Same logic and switches; retail spills `&info->mTex0` and the TEX0 inputs to a 0xE0 frame (ours 0xF0, saved registers assigned in another order), and its 256-byte minimum is a movz. Tried store orders, the minimum as if/ternary/`>?`, and a pointer for the TEX0 store |
| world/ps2chunkresolve | `func_003AC508__16cPS2ChunkResolveP15tInstanceRecordP12tModelRecordP14tUnknownDmaTag` | 99.15% | equivalent | In the branch for a chain that ends after one pair, the block address is built in the other register (retail a0, ours v1), which also swaps the registers of the packed tag stores. Tried: int, unsigned and pointer locals, either operand order, a two-step add, reusing the address pointer |
| fe/fereal | `load__7cRealFE` | 98.27% | equivalent | Only the store order of the second camera vector (0, 1, 0, 1) differs: retail stores y, w, x, z, ours w, x, y, z (same temp, same copies). Tried: t4Vector ctor forms (floats, t2/t3 helpers), a local for 1.0f, member assignment orders, a tPose local copied into the camera, setters and direct stores |
| fe/messagecenter | `func_001E34D8__Fi` | 81.43% | equivalent | Same instructions; retail forms the two record addresses with the multiplies in item-then-next order and reuses a0 for the first address, ours allocates different registers and sets -1 one instruction earlier. Ternary, if/else, `int result = -1`, and swapped pointer declaration orders were tried. |
| fe/messagecenter | `func_001E3680__Fi` | 95.07% | equivalent | Retail keeps `i + 1` in a scratch register that is copied to the loop variable in the delay slot (two extra instructions, 224 vs 216 bytes); ours keeps it in a saved register. A `next` temp (current form) reached 95%; `i++` with `count - (i + 1)` strength-reduces the index (77%). |
| fe/messagecenter | `onWidgetMenu__22cOVState_MESSAGECENTERP7cUIMenuUiUi` | 86.45% | equivalent | Same case bodies and jump table; in case 4 retail puts `daddu a0, this` before the call and the `mFirstRow` store in the first call's delay slot, ours puts the store first and `daddu a0` in the delay slot (one instruction shorter: 148 vs 152 bytes). Case block order (4, 5, 9, 8, 6/7) and a plain store, `getMiscData`-style forms and calling order were tried. |
| fe/messagecenter | `func_001E48B0__22cOVState_MESSAGECENTER` | 98.04% | equivalent | Same instructions; the message-count sum is kept in a saved register by retail (`s0`, then copied to the count in the first show call's delay slot), ours keeps it in `v0`, and the last two stores (`mScrollItemCurrent`, then `mScrollItemOffset` from `mFirstRow`) load the menu pointer and the byte in the opposite order. Tried: sum local, two-step count, a local menu pointer, int/uchar locals. |
| fe/messagecenter | `func_001E4C78__22cOVState_MESSAGECENTERiiiUc` | 88.44% | equivalent | Same instructions and string order; retail uses nine saved registers (this, item, row, record, variant, entry, info, row*4 and the FAQIcon array base `this + 0xBC`), computing row*4 before the `Folder` test and the base in its branch delay slot, and ours merges the base into the load offsets and orders the saved registers differently. Tried: `category` local or none, entry/info pointers, a `cUIIcon** icons = mFAQIcon` local at either level. |
| visualfx/worldlightman | `func_002F5A70__14cWorldLightMani` | 72.34% | equivalent | Same logic (a free node, else the oldest tick). Retail hoists the -1 constant and both 0x10 offsets above the first test and lays the loop-exit paths differently; ours emits the constants in the loop. Tried: for/do-while loops, pointer and index forms, ~RID == 0 for the first test (best) |

## addSpaceHash__13cFlexRailNode (object/flexrailnode, 0x00348B90), 97%
Only the order of three stores differs. Retail: FlexNode (0xC of the new node), type (0x8), then Node
(0x54 of the rail, in the delay slot of the getNash call). Ours: type, Node, FlexNode. Tried: base-class
versus body assignment of type, either statement order, member initialiser, assigning the fields after
`new`, a local pointer, int/void* member types, a ctor that links itself, setter by reference.

## cQuadTree::func_002C17D0 (worldpainter/quadtree, 92.97%)

`func_002C17D0__9cQuadTree` takes a node off the quad tree's free list. Everything matches except the end of the
growth block: retail forms `nodes + m_numNodes` and the last node's address separately (280 bytes; ours is 272),
loads `m_nodes` before storing the terminator, and stores terminator, `m_freeNodes`, `m_numNodes` in that
order. Tried: every order of the three statements, a local for the old node array, a local for the new block,
`delete[]` through `char*`, and writing the terminator after the count update.

## tParticleEmitter::stepContinous (render/particle, 81.11%)
## cQuadTree::func_002C18E8 (worldpainter/quadtree, 86.54%)

`func_002C18E8__9cQuadTreeUsUsUsUs` puts four nodes back on the free list (same behaviour). Only the operand order
of the node-address `addu`s (retail base first) and where the fourth argument is masked differ. Tried: a local
node pointer, `nodes + i`, `i + nodes`, `i[nodes]`, an int index, char and integer base arithmetic, a const
pointer, the `m_flags` member, an accessor inline and indexing `m_nodes` directly.
## cBoostModifier::applyBoost (object/boostmodifier, 97.31%)

`applyBoost__14cBoostModifierP6cBeing`, same behaviour: only the stack slots of the three vector temporaries
differ. Tried: named locals and const references for each step, `t4Vector(...)` temporaries (which match
applyDrag), one expression, and declaring the result first.

## tParticleEmitter::stepContinous (render/particle, 75.56%)

`stepContinous__16tParticleEmitterf`, same behaviour. Retail tests `NumParticles * TimeStep < EndTime` before
the loop and again at its end, with `EndTime - TimeStep` computed on both edges. Ours jumps from the top to the
single test at the bottom. Tried: `while` and `for (;;)` forms, `if` plus `do`/`while` with the comparison
written three ways in each place (up to 85.65% with different spellings, still reloading the members in the
loop), the operands swapped, an explicit float cast and a local for the new time.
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

## cWorldCache::removeBxStreamData (world/worldcache, 0x003A8E20) - 92.48%

Same logic and instructions; retail keeps the testDecrement result in a0 and copies it to a3 for the second
unresolve call, while our compiler puts it in a3 from the start (so `this` moves to t0 and one move
disappears), and the prologue's first two instructions swap. Tried: the tag as pointer/reference/index
expression, a result variable, void* data, ternary calls, declaring data in the if, a copy of data, and
id.m_Index inline.

## intersect/tree: TransformAbs__10SphereTreeRC8t4Matrixf

- **Best:** 95.95% (`scripts/check_func.py intersect/tree TransformAbs__10SphereTreeRC8t4Matrixf`).
- **Differs:** only the `scale` store. Retail stores it after the last matrix product, just before the
  `transCenter` store; ours is hoisted above the vector setup (the matrix `operator*` has no memory clobber).
- **Tried (about 10):** both statement orders, a result local in several nestings, reading `scale` back,
  a named t3Vector/t4Vector point. Re-check after the manager's sqc2 delay-slot pass.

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

## visualfx/splashfx: render__5tDropR8t2Vector (71.87%; 76.47% before -fforce-addr)

Same behaviour as retail. What differs: the argument set-up for the cGraphicsMan slot 79 quad draw is scheduled
differently (retail loads D_004A5B80 after the position loads and before the stores, and multiplies by the
degrees-to-radians factor in the call delay slot), so registers shift (4 bytes shorter). Tried: fade in its
own variable or reused, rotation in a local or inline in the call, t4Vector built in a local, from a
t2Vector local or from mPosition + offset, graphics manager pointers in locals.
Under -fforce-addr (Opus 2): computing the rotation before the colour fade gives 71.87% (inline it was 64.79%). What is left: retail loads D_004A5B80 late (after the position loads), which leaves a7 free for this, and does the deg2rad multiply in the call delay slot. Ours loads D_004A5B80 early into a7 and keeps this in t4. Tried: a t2Vector or t4Vector position local, deg2rad in a local, offset + mPosition.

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

## cDeadFadeNode::render (object/instancenode, 0x00350CB8) - 85.59%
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

## cFlagSet::render (object/flagnode, render__8cFlagSet) - 94.52%

Same behaviour. The cDeadFadeNode::render pattern again: retail loads the graphics manager's vtable pointer (s1) and
ClipBoundBox's adjusted this (s0) before it stores the box and calls GetNetMatrix; ours does the vtable lookup after
GetNetMatrix. Two separate t4Vector locals for the box give the frame and stack slots (an array gave a constructor
loop and 82%); the draw-state alpha mask also takes its two constants in the other register order (v1/a0 swapped).

Tried: box as t4Vector[2] (loop, 82-87%), a t4Matrix local for the net matrix (copy, 82%), box and texture matrix
in sibling or nested blocks, continue instead of nested if, the mask as `~0xFF000u` and as a shifted constant.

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

## be/beintreward: getThis__18cBERewardInterface (93.00%)

Same calls and stores; retail stores the new object in `instance` after the implicit constructor's two stores
(bIsActive, then the vtable pointer), the C++ stores it first. Tried: `instance = new ... cBERewardInterface;`,
a local for the result (both 93%). The sibling interfaces' getThis set bIsActive after the new and match; this
one doesn't.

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
## cSSXScriptEngine::GetAnchorOrientation (scripter/ssxscriptengine) - 97.27%

`GetAnchorOrientation__16cSSXScriptEngineiP17cScriptPlayerMainR8t4VectorRfN24`. Same behaviour. Only anchor 25
differs: retail keeps the `pos.z -= 1000.0f` store ahead of the SSXApp->Game->BXNash loads, so that case keeps its own
copy of the ground-height setup and only shares the call with the other ground cases. Ours hoists the loads above the
store, and cross-jumping then shares the whole setup (12 bytes shorter). Taking the nash pointer into a local first
keeps the separate copy (968 bytes, 96.85%) but still schedules the loads early. Tried: the subtraction inside or
outside the ground block, `pos.z = pos.z - 1000.0f`, `+= -1000.0f`, the members (`SSXApp->Game->BXNash`) instead of
the accessors, a cGame or cSSXApp local, function-scope hit/normal vectors, an inverted ground test, and t4Vector's
components in an anonymous union (as in the PSP's t4vect). The rest (60-case jump table, the lazily built static
offset table) matches.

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

## camera/trigger/cameratriggervolumes: `get_camspline__FPPcRP9cCTSpline` (95.67%)
Retail's inlined `cCTSpline` constructor stores `_vt$9cCTObject` twice (one address load, reused). With `cCTSpline`
derived from `cCTObject` (the PSP layout) GCC loads its own `_vt$9cCTSpline` for the second store, 8 bytes longer, and
the register numbers shift. Behaviour matches.

## cWorldCache::addBxStreamDataTest (world/worldcache, `addBxStreamDataTest__11cWorldCacheUi17eBxStreamDataTypeG11tResourceIDUi`) - 99.58%

99.58% since testIncrement indexes `m_pCacheTable[type].m_pDataTag[index]` at each use instead of through a tag
pointer (retail's `index*4 + base` add and s0 copy). Left: one add in the inlined testDecrement at the end
(retail `addu a0, s0, v1`, ours `addu a0, v1, s0`). The same direct form in testDecrement is worse (96.5%, and
removeBxStreamData drops to 78.8%); `+ index`, `index +`, a tags local and a reference there change nothing.
Notes from the 97.81% version:

Same behaviour. Only the inlined cWorldCacheTable::testIncrement differs: retail adds the tag offset to the table
base as `index*4 + base` (addu a0, a0, v1) and keeps the scaled index in s0 from the start, and its flag register is
v1 (ours a0). Tried: the "already referenced" test both ways round (!= 0 first gives retail's block order), a bool
result local, a post-increment test, `m_pDataTag + index`.


## main/ssxapp: `init__7cSSXAppiPPc` (MATCH, only with `volatile`)

Matches, but only with the new cPadCache pointer declared `cPadCache* volatile`: retail keeps it in a stack slot
across the `init()` call. The original source probably did something natural that spills it (took its address,
passed it by reference); a later pass should look for that form.

## main/memcard: `__17cMCOverlayManager` (92.60%)

The cMCOverlayManager constructor. Same stores (every field and callback slot, mSaveInProgress) and calls (SetAction,
three MEM_fills); retail keeps &mDevices[0] in s0, a copy in s3 and a separate count in s4 for the one-device fill
loop (stack frame 0x60), ours one register fewer (0x50). Tried: indexing mDevices[i] (87.08%), one shared device
pointer (92.60%), two pointers (87.08%).

## fe/festatenetaccount: `createPopup__11cFEStateNet` (88.75%)

Same instructions apart from scheduling: retail loads ra after restoring s0 in the epilogue, ours moves it into the
gap after the clear__10cPopupInfo call. Tried: swapping the if/else (25.61%).

## online/lobbyman: `func_0025B800__8LobbyMan` (94.22%)

Same calls and stores; retail stores Unknown00 in both branches (a beql delay slot) and then 0x8 and 0xC, ours 0xC
first. Not retried. (`BuddyMan::func_00261460` now has C++ at 86.67%: see its table row. Its xori/beqz test is
solved with the value-bool form that matched managerDeviceSelectUpdate.)

## sound/speechsys: `func_002B1458__10cSpeechSysiiiifib` (97.90%)

Same code apart from register allocation (find a matching or free entry among the ten; refresh or fill it). Written
with a mEntries[i] loop, the !refresh test before the timer reset, and an `entries = mEntries` local used only for the
new entry's mActive store (that gives retail's two base pointers, this+0x18+i*32 and this+i*32). Retail keeps the
base in v1, the index in a2, 180 in t6 and the walking pointer in a1; ours t6/a1/a2/v1. Tried: declaration orders,
a pointer loop (89.84%), entries[] throughout (63.96%), do-while, nested channel/id tests, inactive first (58.30%).
The parameter order is a guess from the entry's field order.
- bx/memblockman: the TMemContainer<TMemBlock<N>, Count>::alloc instances for the 64/128/256/512-byte pools (0x00320368, 0x003203B8, 0x00320408, 0x00320448) do not come out of the header template: with the free list past 0x8000 GCC orders the two branches the other way (the 16 and 32-byte pools match). Left as asm.

## fe/festatenetcreate: `onCreateScreen__17cFEStateLobbyMenu` (98.7%), `func_001BB9B0__19cFEStateCreateStep2ii` (95.2%), `func_001BBAC8__19cFEStateCreateStep2i` (93.6%)
- cFEStateCreateStep2::func_001BBAC8 (the age check): same length, but retail keeps the popup pointer in s0
  (ours in s3), and one store sits on the other side of the branches' shared tail.
- cFEStateLobbyMenu::onCreateScreen: the last virtual call uses v1/v0 the other way round.
- func_001BB9B0 (days in a month): retail's conditional moves have the opposite polarity; the ternary forms are worse.
- Left in asm: `func_001B9558` and `func_001BA110` (chains of conditions). Retail builds each step with `movn` from a
  register holding 1; every form tried here gives `sltu` (best 67%).
- Left in asm: `onWidgetPair__17cFEStateLobbyMenuP7cUIPairUi`. When the pair is found, retail loads that channel list's
  entry count and never uses it; the load disappears from every form tried here.
- `func_001B8860` and `func_001B8890` are methods of the popup with vtable 0x004687D0 (fe/festatenetconfig.h).

## fe/festatenetcreate: `onWidgetCreate__17cFEStateLobbyMenuP8cUIThing` (97.07%)
- Only difference: retail keeps the widget's hash name in s1 and `this` in s2, ours the other way round (the
  trailing nop is alignment). Tried: other TextPlayer loop forms (find-then-store, return, while, pointer), `int`
  hash name, reading mHashName directly, and using the widget in place of Unknown6D0 in the menu block.

## luno/lunovm: cLunoVM::run, both overloads (partials)

- `run__Q24luno7cLunoVMRCQ24luno9cLunoFuncRCQ24luno10cLunoTableRQ24luno8cLunoVar` (98.84%) and `run__Q24luno7cLunoVMRCQ24luno9cLunoFuncRCQ24luno10cLunoTableRCQ24luno8cLunoVarRQ24luno8cLunoVar` (98.82%): same instructions; in the inlined `cLunoVar::remove()` for `Registers[1]`, retail stores `Type` through the element pointer (`sw zero, 0x8(s1)`) where ours uses the array base (`sw zero, 0x14(s0)`), the same address. Tried: a reference to `Registers[1]`, `*(Registers + 1)`, a local copy of `Registers` (81%), and `remove()` with its two stores swapped (98.79%) or through `this->` (no change).
## render/beziercache: `func_00374180` and `func_00374518` (hand-written VU0 asm, left as asm)

- Tasks 967 (`func_00374180`, 70 instructions) and 970 (`func_00374518`, 162 instructions): hand-written VU0 asm loops that keep their vector registers (vf1-vf23 are used) live across the loop, so they stay as INCLUDE_ASM (manager decision, 2026-12-03). No C++ attempted; the tasks were handed back as stuck so the queue stops offering them.

## render/ps2graphicsman: `func_003826E0__15cPS2GraphicsMan` (MATCH, only with `volatile`)

Retail reads the entry at 0x5A90 again for each test. It matches through a `volatile int*` (the interrupt
handlers func_003825F8/func_00382688 drive the same state words); the real declaration isn't known.

## sound/ssxmusic: `func_0028F5B8__9cSSXAudio` (97.4%)
Only the registers for the last `cMusicSys` virtual call differ (retail loads the vtable pointer into v1, ours into
v0), the same difference as `cFEStateLobbyMenu::onCreateScreen`.


## scripter/ssxscriptengine: `SetupNextScript__8tNISListib` (97.4%)

Only the registers differ: retail keeps `this` in s2 and the loop index in s1, our build swaps them. Declaring
the index before or inside the loop didn't change it.
Also tried (opus-2, 2026-11-30): `int i = index;` with an empty for-init (DevvyDont's form, 97.35%), the count after i (94.1%) and
looping on index itself (94.1%).
## render/ps2graphicsman: `SetDisplayMode__15cPS2GraphicsMani` (79%)

Same calls, stack arguments and stores. The two flags that come from the mode's word at 0x9C (on and off) are
`movz`/`movn` from a preloaded 1 in retail. Ours are `sltu`/`sltiu`, so the code is 4 instructions shorter and the
registers differ. Tried: `x != 0` / `!x`, `x ? 1 : 0` / `x ? 0 : 1`, `? true : false`, and bool, int, short and char parameters.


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
## fe/fepopup: `getCurrentlySelected__12cScreenPopup` (94.17%), `getTextBoxSize__12cScreenPopupP7cUITextPCUsR8t3Vector` (90.46%)

- getCurrentlySelected: only the register of the selected index differs. Retail loads it into a1, the menu pointer
  register; ours uses v0. Tried a local (unsigned char or int), a ternary and the opposite branch order.
- getTextBoxSize(wide string): same logic as the char overload, which matches. Retail keeps the write pointer into
  the line in a saved register and loads 0xD each time; ours hoists 0xD instead. An explicit write pointer gets
  91.25% but not a match.
## fe/festatenetaccount: `func_001AC408__21cFEUseExistingAccount` (90.00%)

Returns true when both func_001AC360 and func_001AC2B8 do. Only the last two instructions differ (retail `addiu v1,1; movz v1,zero,v0`, ours `sltu v1,zero,v0`). Tried: `return a && b`, early returns, if/else, ternaries and a local holding 1 (bulletin 51) in int and bool.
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

The register choice for the three halfword stores differs. `index + index * 2` gets retail's shift-add address (`index * 3` gives `mult`).

## camera/trigger/cameratriggervolumes: getBoundaryPointClosestTo__9cCTVolumeRC8t4Vectorf (99.10%)

`cCTVolume::getBoundaryPointClosestTo`. Same size; the only differences are two swapped stack temporaries inside the
first loop (`center + delta * scale`) and the order of the `distance` register copy against the first call's argument
set-up. Tried: the expression as one statement, a named step or next vector, compound operators and both declaration
orders of `scale`. The box slot is only freed early (as retail does) through `tBoundBox::getCenter()`.

Not attempted in this unit: both `containsPoint` overrides and the trigger cameras' getPose/snap/update (they need an
axis-angle matrix helper or long VU0 float code). 0x00176270-0x00176320 and 0x00176438 look like this unit's local
copies of header inlines (the cCameraAlgorithm set matches in slot order).

## render/ps2graphicsman: cPS2GridMesh::Update overloads (partials)

- `Update__12cPS2GridMeshP8t3Vector` (99.73%), `Update__12cPS2GridMeshP8t2Vector` (99.72%), `Update__12cPS2GridMeshP8t3VectorP5tARGB` (98.57%): same instructions; only the walking pointers into the two source rows are bumped in the other order at the end of the inner loop (retail bumps the first row's pointer first). Tried: operand order of both indexes, references taken before the calls, `k++` between the calls, `k = i * 2` in the body (91-95%), `k += 2` in the for header, a separate `i` declaration and a while loop (62-82%). The width is the unsigned short at 0x190, and the second row's start has to be computed once before the inner loop (`nextRow`); with `row + m_iWidth + i` at the use it drops to about 63%.

## render/ps2graphicsman: `func_0038A618__FRC8t3VectorR8t4VectorPC12tLightRecordPfT3` (99.4%)

Only the z difference differs: retail loads pos.z before the light's z (registers swapped), while the
func_0038A530 sibling loads them the other way, as ours does. Tried a t3Vector difference (56%), `-pos.z + light.z` (80%)
and four statement orders for the rest.


## render/irradiance: `func_0038A6A8__11cIrradianceRC8t4VectorPC12tLightRecord` (99.14%)

Same instructions and constants. In the spot branch the cosine and the running intensity sit in each other's float
registers. The point branch matches. Tried: five orders of the locals, the intensity split into two statements
(99.10%), the drop-off test inverted (89%), the products folded into one expression (95.8%), the spot falloff as an
inline helper (92.9%), and the clamp result in a new local or passed directly (97.6-98.2%).

## fe/festatenetaccount: `func_001A89B0__11cFEStateNetP8cUIState` (94.42%)

Same instructions; retail copies the state argument into a2 in the second instruction, ours after the saves. Tried: a result local, nested ifs, a local hash name and returning 0 or clearing the argument.

## wscript/wscriptfunc: script functions (partials)

- `Crowd2dFunc__FiPQ24luno9cLunoCArg` (98.70%): before the command chain retail loads Context, then the instance ID, then Mesh; ours loads the ID before Context. Tried: the orders of the three locals, passing the members directly, a command local and a switch.
- `UpdateDisplayHeightFunc__FiPQ24luno9cLunoCArg` (96.64%): retail reads the script's being through the register that first holds TheWScriptMan and builds the instance lookup in a2; ours uses the saved copy and v0. Tried: locals in both orders, a reference, a const being, inline helpers and the lookup written out.
- `IsGamePathFunc__FiPQ24luno9cLunoCArg`, `IsGameModeFunc__FiPQ24luno9cLunoCArg`, `IsGameEventFunc__FiPQ24luno9cLunoCArg` (99.34% each): only the registers holding `numArgs` and the result pointer are swapped (retail s1 = numArgs, ours s1 = result). Tried: the helper returning bool and int, a result local, a bool local, returning the cLunoVar through a local, and passing the argument through a local.
- `MiniAvalancheFunc__FiPQ24luno9cLunoCArg` (97.24%): only the loop's pointer registers differ. Retail walks the six arrays of tMiniAvalancheData with six separate pointers (InstId in s5 via `ori base, 4`, Type s4, Speed s3, FadeOut s2, FadeIn s1, Life in s0); ours, with one pointer per array, assigns them in another order and builds the InstId pointer with addiu. The indexed loop is worse (85-86%: GCC merges the arrays into one base). Tried: indexed loops on params and on data, about 35 pointer declaration and increment orders, post-increments in the call, and a tResourceID or unsigned local for the ID.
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
## fe/festatenetchallenge: `func_001AEC60__22cFEStateChallengePopupb` (87.36%)

Each "option allowed and ranked" flag passed to setStatic: retail loads the vtable slot first and builds the flag
with branches into a3 (0, then 1 when both are non-zero); ours computes it with `sltu` and no a3. Tried `&&` with
ranked as int and as bool (getIsRankedGame), `? true : false`, `ranked != 0`, and an explicit `bool open` local
with an if (68%).

## fe/festatenetchallenge: `func_001B35B0__16cFEStateChatRoomP8cUIStateUi` (98.77%)

Retail stores the message data before its element type. Tried the orders of setPopupType, setReceivePrevCommand,
setPopupMessage and the miMiscData store.

## fe/festatenetchallenge: `func_001B3D20__16cFEStateChatRoomib` (87.79%)

In the loop that clears the six entries retail builds sprintf's arguments in another order and ends with `bnezl`; the
last lines also differ in where the entry's colour is built.

## fe/festatenetchallenge: `func_001B1A08__29cFEStateOnlineCharacterSelectbT1` (92.50%)

Retail loads mAttr into `a0`, shifts the layer into `v0` and builds the new word in `v1`; ours loads into `v0`, copies
it to `a0` and builds the word in `v0`. Tried: ternary and if/else on the layer, int, unsigned and char locals,
setDrawLayer, compound assignment per branch, a reference to mAttr and two locals. setColour only matches the order
when the colour is set inside the argument (comma expression or a helper returning a reference).
## be/beintbagt: `func_00150558__FiP16tUnknownBAGTData` (86.94%)

Fills the first 15 slots of a career's tUnknownBAGTData with a character's default uber variants (a 9-case
switch plus default, which matches, shared tails included), then sets each slot's two variant masks. In the
slot loop retail indexes each field from the slot address (`i*6 + data`, then +2/+4) and keeps the masks in
registers; this build hoists `data+2`/`data+4` out of the loop. Tried: unsigned short/int/unsigned int mask
locals, for and do-while loops, the count in a local, a slot reference or pointer (85.99%), and four forms
of the final mask (`~((1 << UberVar[1]) | 3)` is best). Best: a `slots` pointer local.

## be/beintbagt: `func_0014FF90__C16cBEBAGTInterfaceiiPi` (79.00%)

Stores the grab's uber variant count and returns its table. Retail loads both fields before the store and forms the
two entry addresses separately; every form tried (locals in either order, a reference or pointer to the entry,
pointer arithmetic) uses other registers or one address.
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
- `AddInstanceToGrid__11cWorldSoundP14tInstanceAudio` (88.06%): `RemoveInstanceFromGrid` matches with the same box expression, but here retail loads the nash pointer and stores `Unknown08 = 5` around the box loads in another order. Local game, nash and box variants were tried.
- `update__17cAudioOverlapListRC8t4Vector` (98.39%): one `lq` of the difference vector is scheduled before the 10.0f constant load instead of after it.
- Not attempted: `CalcAudioVolumeBox` (246 instructions, oriented-box cross products) and `TriggerGridAudioNode` (546).

## sound/ssxmusic: one partial and one operator match
- `func_0028F108__9cSSXAudioP6cRider` (76.79%): retail keeps the level in v1 and returns 1 or the call's own 0; no form tried gives that shape.
- `func_0028F000__9cSSXAudio`: matches only with the g++ `<?` and `>?` operators for the 0 to 1 clamp (fMin and fMax leave other registers).

## render/particle: the other tParticleEmitter and cBaseClass_DynamicEmitter partials

All have retail's behaviour; what differs is the scheduling around the VU0 asm helpers. Worth another look after
the pending vector.h constraint changes.

- `setupEmitter__25cBaseClass_DynamicEmitterPC13tParticleDataf` (97.53%): retail converts `fCeil(life * 60.0f)` to
  an int a second time for the store; GCC reuses the first conversion.
- `setVelocity__16tParticleEmitterRC8t4VectorN31` (94.59%): one `lq` and the reload of Damp are ordered differently
  after the first division.
- `setVelocity__16tParticleEmitterRC8t4Vectorf` (90.33%): retail loads Zero's address and the 1.5 factor after the
  normalise, and stores Vr1 before its stack copy.
- `setMotion__16tParticleEmitterRC8t4Vectorf` (85.00%): retail reads Damp between the `lq` and `sq` that copy the
  scaled vector.
- `init__16tParticleEmitteriiffRC8t4Vectorf` (71.19%, was 63.29%): same statements in the PSP order (Force from
  the damp argument, not setForce, which reads Damp before it is stored). Left: retail schedules the 1.0f load, the
  NumParticles store and the t4Vector::Zero address (in a1) before the two VU0 divides, and the BlurStep store first
  after them; our volatile, memory-clobbering operator/ acts as a barrier, so those land after it (t0 holds Zero).
  Tried every order of the scalar stores before and after the divides, UpperUV/LowerUV/BlurStep orders (UpperUV,
  BlurStep, LowerUV is best), a 1.0f local, a LowerUV local, a force temporary and setForce. Probably needs a
  non-volatile operator/ (vector.h queue).
## fe/ferider: `__8cFERider` (99.56%)

The cFERider constructor. Same instructions; retail loads the -1 for the texture refs (`li a0,-1`) before taking
the address of mTextureRefs[0], ours after. Tried: an indexed loop with and without a tTextureRef::clear()
inline, a do-while, an end-pointer loop and a shared -1 local for the first two members.
## visualfx/boardwakefx: `fillCurrentSeg__12cBoardWakeFXRC8t4VectorT1f` (89.4%)

Same instructions and size; the difference is the stack frame. Retail's frame is 0x20 bigger: the two 16-byte temporaries
of the angle-correction expression (`-mForward * ~Velocity` and `-Velocity`) keep their slots for the rest of the function,
so every later VU0 temporary sits 0x20 higher, and three constant loads (mSpeed, 0.85, 1.0) are scheduled earlier. Tried:
a named correction local, named forward and velocity locals, a length local, a named product local (89.44% at best).
Retry after the pending vector.h operator changes (#3223) land.
## visualfx/boardwakefx: `render__12cBoardWakeFX` (97.8%)

Same instructions and order apart from the two copies of the line count. Retail keeps `mNumWakeLines` in two registers
(a5 for the clamped draw count, a6 for the copy that feeds the newest-line index and the float conversion); ours
propagates the copy and uses one register for both, so the `addu` for the index and the `mtc1` read a5 instead of a6.
Tried: either variable first, one local or two, a second read of the member, computing the overflow before or after the
index, and `over = n + 2; over -= max` (matches retail's `(n + 2) - max` scheduling but not the registers).
## visualfx/speedboostfx: `func_002E66B8__13cSpeedBoostFX` (update, 99.5%)

Same size and instructions apart from registers in the streamer section. Retail keeps the address of the side vector
(`daddu a3, sp, zero`, in the delay slot of the toggle test) for the two dot products, where ours addresses it from sp,
and the three skeleton-matrix loads put the base and index in the other order (`addu a0, a0, v1`). Tried: the side as
a copy or a reference, `Transform.getXAxis()` or the row cast, `getAnimModel()`, pointer and reversed-index forms of
the matrix lookups. The texture chain matches when each branch stores mCurrentTexture itself (PSP shape); the streamer
count matches with the int rateslide (local in speedboostfx.cpp until eamath.h is free).
## visualfx/speedboostfx: `func_002E7A10__13cSpeedBoostFX` (render, 83.3%)

Logic is complete. The two 42-pass loops after the draw state are the (empty) constructor loops of the two local
`tUnknownMenuVertex[42]` streamer arrays, declared there in a block the trail locals don't share. The frame is still 0x10
smaller than retail (0x1080 against 0x1090), so the VU0 temporaries sit 0x10 lower, and registers differ from the second
loop on (the streamer count is kept in a0 by retail, v1 by ours). In the streamer loop retail computes each vertex
position into a temporary first and stores it after the colours; the trail loop keeps D_004A5B80 in s1 rather than s0.
Next tries: a small vertex-filling inline taking the position by value; declaring the hip offset and colour inside the block.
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
## ai/motion/groundmotion: checkWallCollisions__13cGroundMotion (99.09%)

Same behaviour and frame. The only difference is one instruction slot: after `Velocity - info.Ivel` retail
loads the result for its copy into `relVel` after the `-1.0f` constant (`lui`/`mtc1`) of the unary minus; ours
loads it first, so the copy and the qmtc2 use other registers (v1/a0 for v0/v1). Tried: copy-init, direct
init, a const local, a separate assignment (worse), `info.Inorm * -1.0f` and the PSP's unary minus (same).
include/vector.h was on hold (bulletin 103/106), so a clobber on the binary operator- wasn't tried.

## fe/festaterewards: five partials

- `__25cFEStateRewardGalleryBaseP9cUIEnginecbi` (95.24%, equivalent): retail keeps six separate return blocks
  after the store-number jump table (1, 1, 2, 2, 3 and the default 1); ours merges the identical ones.
  Tried: a return per case or one assigned local, and if/else, direct and ternary forms at the call.
- `onInputBegin__25cFEStateRewardGalleryBaseP8cUIInput` (93.55%, equivalent): retail keeps three separate
  playSound(4) return blocks on the buy path (and another for the unchanged selection); ours cross-jumps them.
  The selection arithmetic also uses other registers. Tried: a return per branch, one shared return, reordered
  and inverted branches, and five forms of the index clamp.
- `__20cFEStateMountainRoomP9cUIEnginec` (97.31%, equivalent): retail leaves the first-unlocked-peak loop with
  a branch-likely whose delay slot stores mPeakNum, and sets up four of the clear loops' pointers before their
  counter. Tried: for, while, do/while, an endless loop with two breaks, `continue` and an enum counter.
- `updateMarkers__20cFEStateMountainRoom` (52.86%, equivalent): six marker counters live on the stack with their
  strength-reduced offsets; ours assigns the spill slots and registers differently and copies each marker array's
  base through another register. Tried: a switch or a shared element local (both merge the six branches),
  a loop condition for the table's end test, a wrapped or ranged trophy test and function-scope loop counters.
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

## cPS2PadDevice::setActuator (input/ps2pad, `setActuator__13cPS2PadDeviceif`) - 89.69%

Same behaviour. Retail computes the clamped large-motor strength in v1, then jumps to a `daddu v0, v1` before the
shared store (3 more instructions); ours stores the clamp's register straight away. Tried: if/else, ternary and
`<?` clamps, one and two levels of inline helpers (20 shapes), a reference to the member, and switch.
## cPS2PadDevice::sampleButtons (input/ps2pad, `sampleButtons__13cPS2PadDevicePfi`) - 86.68%

Same behaviour. Retail is 14 instructions longer: each state-machine case keeps its own `b; sw v0, 0x48(s0)`
for the `Unknown48 = N` store, while ours cross-jumps them into one shared store. The five motor stores after the
port opens come out in a different order (retail 0x3C, 0x50, 0x30, 0x34, 0x38), and the four unrolled stick blocks
allocate registers differently. Tried: seven orders of the motor stores, the button tests as `!(x & m) ? 1 : 0`
(this fixed the bnezl form), and the sticks written out per axis instead of a loop.
## visualfx/splashfx: `update__5tDropf` (99.46%) and `update__8tCrystalf` (99.45%)
One instruction each: in the length-zero path of the second `t2Vector::operator!` (the velocity clamp), retail
reloads y through the vector's address; ours still has it in a register. Tried: other else-branch forms (index
off &x, a source pointer, swapped stores, *(&y)), assigning a t2Vector, copying first, spelling out the length,
a named unit vector, vector * float. `component()` stands for the PSP's reference-returning t2vect::x()/y(); it
is what makes retail's reloads of the random state.

## visualfx/splashfx: `render__8tCrystalR8t2Vector` (85.60%)
Same cause as render__5tDropR8t2Vector: ours loads D_004A5B80 early, which shifts the registers; retail also
loads mAge before mDeath. Tried: an inline wrapper around the slot 79 call (worse).

## visualfx/splashfx: `update__14cSplashManager` (96.42%)
What differs: `this` and the loop's byte offset swap s0/s1, the 0.036f load comes after the 59.999996f one at a
different point, and the AddDrop argument set-up is ordered differently (4 bytes shorter). `randomBelow` is
frand(count) with the count read after BXrand(), as retail does.
## ai/motion/airmotion: `step__10cAirMotion` (98.58%)
Only the surface-flag test differs: retail does `andi 8` then `sltu`; ours extracts the bit with shifts. Tried:
bool and int results, `!= 0`, `!!`, `? true : false`, `> 0u`, the flags in a short, an int or read directly.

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
## fe/festatenetconfig: func_001B4470__17cFEStateNetConfig

- **Best:** 86.74% (`scripts/check_func.py fe/festatenetconfig func_001B4470__17cFEStateNetConfig`).
- **Differs:** the two "first try" blocks (`D_004A1B80 = 1; func_001B47C0(2); Unknown708 = 2;`, the second also setting
  `Unknown70C = -200`) are separate in retail, sharing only the final `Unknown708` store with the formatted path; GCC
  cross-jumps them into one block.
- **Tried:** both store orders in the second block, inverted `Unknown70C == 1` tests (fixed the rest of the layout),
  a shared `step` local with one final store (65%).
## online/lobbyman: onroomlistupdate__8LobbyManP12LobbyApiMsgT

- **Best:** 94.09% (`scripts/check_func.py online/lobbyman onroomlistupdate__8LobbyManP12LobbyApiMsgT`).
- **Differs:** the same source as onuserlistupdate and onranklistupdate (both match): retail loads the list's end
  into a0 and sets the size argument before `sd ra`; ours uses a2 and swaps the two.
- **Tried:** push_back of a new online::Event (94.09%), a named local (94.09%), insert(end(), ...) (56%).
## fe/festatenetmainmenu: onWidgetMenu__13cFEStateStatsP7cUIMenuUiUi

- **Best:** 77.06% (`scripts/check_func.py fe/festatenetmainmenu onWidgetMenu__13cFEStateStatsP7cUIMenuUiUi`).
- **Differs:** event 4 stores the item and calls func_001C3310, then returns 0x101; event 6 returns 0x100, others
  0x101. Retail branches `bne event, 6` to a shared 0x101 return with 0x100 in a `b` delay slot; ours lays the
  returns out separately.
- **Tried:** event==4 {store, call, return 0x101} then if (event != 6) return 0x101; return 0x100 (77%, GCC emits xori+movn for the 6 test), switch with returns (73%), if/else-if chain (27%), if + conditional return (27%), switch with a result
  variable (35%).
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
## fe/festatenetmainmenu: func_001A8E40__15cFEStateNetNewsiPv

- **Best:** 93.9% (`scripts/check_func.py fe/festatenetmainmenu func_001A8E40__15cFEStateNetNewsiPv`).
- **Differs:** only block layout: retail ends the base-class call with a branch over a separate `return 0` that the
  null-scroll path takes; ours shares one exit. The text loop and calls are identical.
- **Tried:** if/return base (93.9%), a result variable (93.9%), an early return for a null scroll (90.1%).
## fe/festatenetcreate: func_001B8890__21cFEStateNetAccountMemi, func_001B9558__19cFEStateCreateStep1, func_001BA110__19cFEStateCreateStep1

- **Best:** 95.0%, 59.6% and 67.1%.
- **Differs:** func_001B8890 (popup code to step: 0xD->0xF, 0x15->0x17, 7->9, else 0x1C) only in how case 0x19 joins
  the shared 0x1C return. The other two are `&&` chains of bool tests (four account strings non-empty; three
  member checks); retail keeps a 0/1 result per step built with `movn` and branches on it, ours branches directly.
  func_001AC408 (cFEUseExistingAccount, 90%) has the same shape. The callees return bool and match, so their types
  were not changed.
- **Tried:** case orders and `break` for 0x19; plain `&&` and stepwise `ok = ...; if (ok) ok = ...` for the chains.
## bx/cubicspline: evaluate__15cCSICubicSplinef

- **Best:** 91.1% (`dx = x - X0; dx2 = dx * dx; return dx * A * dx2 + (C * dx + D + B * dx2);`).
- **Differs:** float register allocation only: retail loads D into $f4 before A and B and keeps dx*dx in $f2;
  ours swaps which of $f1/$f4 hold B and dx*dx. Same loads, multiplies and adds in the same order.
- **Tried:** the plain polynomial `A*dx*dx*dx + B*dx*dx + C*dx + D`, `dx2 * B`, reusing `x` for dx.
## be/beintstat: shouldCelebrateTrick__C16cBEStatInterfaceii

- **Best:** 94.1% (level = getStatLevel - 1; `if (level >= 0) { index = level; if (10 < index) index = 10; }
  else index = 0;`, then the 11-entry local score table).
- **Differs:** retail builds the upper clamp as `slt v0, 10, index; movn index, 10, v0`; ours gives
  `slti v0, index, 11; movz`. The table's address is our own .rodata until beintstat owns D_0045A2B0.
- **Tried:** if/else-if clamp (89%), ternary min in the else branch (87%), clamp inside the `>= 0` branch (94%).
## online/lobbyman: onNewsRetrieved__8LobbyManP12LobbyApiMsgT

- **Best:** 79.5% (the onaccountedited shape with the error code read into a local first).
- **Differs:** retail is 0x130 bytes, ours 0x108: retail keeps both list inserts nearly whole (the success branch
  jumps into the error branch's tail one instruction late) and holds the type 0xE8 in $s0; the near-identical
  onaccountedited/onpersonaselected match, so something in this function's source differs (maybe a second local
  or a different event constructor).
- **Tried:** a `type` local (78%), one push_back of an Event* chosen in the branches (44%).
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
the table in a local first.

## ui/uipair: `onInput__7cUIPairPC8cUIInput` (89.53%)
Retail puts the shared playSound tail between the isPrevious branch and the isSelect one; ours puts it after the
last branch. Tried: the tail once at the end, in both branches, in either one; the declaration order of the two
locals; the engine's sound interface read once or twice, with an if or a conditional expression.

## fe/festatecharsetup: `onWidgetEvent__18cFEStateCharSelectP8cUIThingUi` (97.11%)
Same code; ours is 0x10 shorter because GCC cross-jumps case 5's `push(next)` into case 6's identical `push(previous)`
tail, while retail keeps both. Tried: case 6 as `if (!previous) return;` and as `if (previous) { push; break; }
return;`. The cases are in retail's block order (5, 6, 1, 2, 7, 8).


## fe/festatenetcreate: func_001B7E40__21cFEStateNetAccountMemi (94%)

- **Differs:** which saved register holds `this`, the result and the second option, and the order retail loads
  sprintf's destination where the buffer address is also copied into `message`.
- **Tried:** assigning `message` before, after and inside the sprintf call, a local destination pointer, a temporary
  inline buffer accessor, `getString` in place of `getStringByHash(GetHashValue32())`, and a second text pointer in
  the cases (it helps only for case 2).
## main/inputsync: preupdate__10cInputSync (92.6%)

- **Differs:** in the queue test, retail adds 1 to latency and then subtracts numsamples; GCC folds ours to
  latency - (numsamples - 1), which also moves registers around it.
- **Tried:** parentheses, `1 + latency`, reversed and <= forms; an inline returning latency + 1 gives 93.5% but has no
  known source name.

## sound/speechsys: `func_002AFD40__15cSpeechInstanceiPcii` (98.33%)

- **Differs:** only two pairs of argument set-up instructions: around the strlen call retail copies the path into the
  event-file pointer before the call and sets the length before the loop index, and before strncpy it loads a1 before a0.
- **Tried:** the pointer declared before and after the length, a non-const pointer, the length declared in the for
  statement, an unsigned-cast length, while and do forms of the loop, strncpy from the other pointer.

## visualfx/snowfall: update__9cSnowFall (94.44%)

- **Differs:** retail hoists the %hi of cSnowfallToggles::m_SnowFlakeColour/m_SnowFluffColour out of the view loop
  into s7/s6 (two more saved registers, a 0x20-bigger frame); ours rebuilds them inside the toggles branch. Same
  loads, stores and calls in the same order.
- **Tried:** a reference to params[view] (92.0%), indexing params[view] directly (94.4%, kept), references to the two
  colours taken before the loop (92.0%).
## visualfx/snowfall: render__9cSnowFall (95.36%)

- **Differs:** retail's frame is 0xF0 (ours 0x100): it puts the camera direction copy in the slot of the dead
  camera-delta temporary; and it loads cSnowfallToggles::m_TestAdditive after the draw-layer store, ours before.
  Same draw-state settings, calls and box loop.
- **Tried:** the direction copy in its own block scope (no change).
## visualfx/snowfall: render__8cSnowBoxR8t4Matrixfff (80.78%)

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
## main/loadscreens: load__15cGameLoadScreen (98.51%)

- **Differs:** only retail's a1 = 0 before calling loadTexture, which never reads a1. The PSP build's
  loadTexture takes no arguments, so the PS2 one may take an unused argument with a different mangled name.
- **Done:** the world-circuit test is built as a value bool (`false`, then `fromLodge = mode == FREERIDE`, then
  `worldCircuit = mode != TIMECHALLENGE`), which gives retail's xori/beqz and sltu (97.64% -> 98.51%). The old
  unnamed static helper is gone.

## fe/fepopup: `adjustLayer__12cScreenPopupi` (76.72%)

Same behaviour, 12 bytes longer. Each block adds `layer` to the 5-bit `mAttr.mLayer`. Retail loads the clear mask
first (in the `beqz` delay slot, in v0) and does the `andi` of the extracted field after the `and`; ours loads the
word first, and in three blocks takes `beqzl` with a copy of the next block's `lui` in the delay slot. No change
with `+=`, `setDrawLayer(mAttr.mLayer + layer)`, operand order, a reference or pointer to `mAttr`, int or uchar
inline getters and setters, or `unsigned char`/`unsigned short` bitfield types (`int` and `unsigned long` are worse).
## ai/airpredictor: simStep__13cAirPredictor (99.50%)
The only code difference: retail keeps the address of the line's first endpoint (sp+0x40) in s5 and of the
second (sp+0x30) in s6; ours swaps the two registers (the stack slots and all values agree). Tried: other
declaration orders and split declarations for the two endpoints, a reference to the first one, and building the
extension with the compound operators; the others move the stack slots or add copies.


## movie/movieplayer: cMoviePlayer::init(tMoviePlayOptions&)

`init__12cMoviePlayerR17tMoviePlayOptions` (93.36%, equivalent): retail sets both constructor flags to 1 before
copying the options (one register copied into a second) and clears them with `movz`/`movn`; ours builds them with
`sltu`/`sltiu` and saves one register fewer. Tried: int and bool flags initialised first (either order, chained or
copied from each other) and cleared with `if` or a ternary, which reach 91.70%.
## be/belibrary: `writeToData__10cBELibraryPv` (93.24%) and `readFromData__10cBELibraryPv` (89.98%)
Same copies, sizes, order and calls. The differences are in how the registers of the inlined `memcpy` copies are
allocated (retail keeps the buffer pointer in a1 for the first copy; ours uses another register, and in
readFromData ours keeps `data` in a saved register from the start, 16 bytes shorter). Tried: a second pointer
variable for the first copy, `unsigned char*`, advancing the pointer inside the next call, inline and template
pack helpers, a packer struct, and the memcpy return value.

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

## fe/festatecharsetup: `onWidgetMenu__17cFEStateUberTrickP7cUIMenuUiUi` (73.31%)
Returns 0x100 for event 9 on the trick menu and for events 8-9 elsewhere, 0x101 otherwise, as retail. Retail
branches to shared returns where ours selects with movn. Tried: if/else returns (48.5%), switches (48.4%), early
returns with a nested range test (73.31%).

## camera/cameraalgorithms: `update__19cSplineCamAlgorithm` (97.28%)
97.28% with the g++ `<?` operator for both time clamps (93.87% with EA::Math::fMin). Left: the first block's float
registers (retail LastEvaluatedTime fv1, TotalTime ft0, the 1/60 constant ft1), HeightOffset loaded into fs0 before the
getPosition call, and the stack slots below. Also tried with `<?`: a separate time statement, a TotalTime local, a
HeightOffset local (95.53%), the ZAxis product as a local (87.35%). Notes from the fMin version:
Same instructions, but retail's vector temporaries sit at other stack slots (the point at 0x30 and the focus temporaries 0x10 apart from
ours) and its first float loads are ordered LastEvaluatedTime, TotalTime, then Speed after the Position copy. Tried: a `delta` local and a
`result` local (retail seems to have both, but the frame then grows by 0x10: 93.7%), moving the Position copy before the Speed load, a
local for the advanced time (that one helped: 86% to 94%).
## ai/ridercontrol: `undoRailslideModeOrientation__6cRider` (99.29%)
Same instructions; only the branch layout differs. Retail keeps the in-air animation pick (0x11A / 0x115 / 0x10C) as three
`bne`/`b` arms into one private `play` block, separate from the on-ground `play(5)`. GCC cross-jumps our three air
`play` calls and also merges the first two with the on-ground one (the `b` at 0xCC/0xDC lands on the ground block).
Tried: a local anim id (gives `xori`/`movz`), a switch (beq/beq layout), default-then-override (movz), a local
animator pointer, and an `!= MS_Ground` early arm.
## ai/ridercontrol: `doRailslideModeOrientation__6cRider` (93.98%)
Logic is right (mode 2 flips to regular, mode 1 to fakie, others flip then turn +/-pi/2 and set the heading offset; floats
verified). Frame is 0x110 against retail 0xD0 and we are 7 instructions longer: retail keeps the three
`tquat(0, up) * Orientation.Q` flips as separate blocks but reuses stack slots (rotated at 0x40/0x50, one `t` at 0x0),
and merges the Q store / updateOrientationImplicit / doChangeFakie tail of the first two. Nested scopes (shared slots,
85.6%, frame 0xB0), one shared `rotated` + `t` (frame 0xD0 but cross-jumps the first block away, 83.9%) and one `t` with two
`rotated` (0xE0) were tried.

## object/railmodifier: cRailModifier partials (0x0035B708 ctor, 0x0035BA88 replay ctor, 0x0035BD70 dtor, 0x0035C0E8 buildXform)
- `__13cRailModifierRC12tAddRailDataP15tInstanceRecord` (97.52%): same instructions, bigger frame by 0x10. Retail keeps a 16-byte
  temp (a copy of the box maximum) next to the `expand(100)` extent vector, so the extent sits at sp+0x20 and every spill slot
  moves up; a named `tBoundBox box` local made it worse (96.11%).
- `__13cRailModifierP14cBxReplayFrame` (99.38%): only the order of the two leading `lui` (0xFFFFFFFF and the vtable) is swapped.
- `_$_13cRailModifier` (92.78%): the inlined Octant::remnode "cell is empty" test (8 words, then a 3-word loop) is laid out
  differently (retail falls into a shared `daddu v0, zero, zero` block), so every branch target after it shifts, and the
  saved registers differ (retail keeps the delete flag in s6).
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
- func_003B42B0 (99.65%): the 4-bit offset. Same instructions; the only difference is that two independent andi (y & 0x70, y & 2) swap places. Written in the DevvyDont statement order (pairSwap, lo, lx, then y, x reassigned).
- func_003B4338 (57%): the 8-bit offset. Same operations, but GCC schedules the y/x term loads and the register assignment differently (retail also copies both arguments with daddu first). DevvyDont needs a register pin for it; we do not use one.
- func_003B43C0 (58%): the 16-bit offset (retail branches on page x < width / 128 with a delay-slot add). Same arithmetic; scheduling and registers differ.
- func_003B3E40 (80.9%) and func_003B4010 (79.8%): the shape pixel offset and pixel address. Logic checked branch by branch against the asm; retail keeps the shape pointer in s2 with x and y in s4/s5 and the working copies in s6/s7, and keeps a second copy of the type byte; our allocator numbers them differently and one block of the 0x60 (DXT) path is scheduled differently. Tried locals declared before/after the depth call, a ternary or an if for bpp (the ternary matches retail movn/movz).

## shape/cmn/shpsize: shape sizes (partials)
- `SHAPE_size__FiiiUib` (98.99%): same instructions; only `type` and the running `size` swap saved registers (retail type in s1, size in s2; ours the reverse). Tried: `size` declared first, after the type store, after SHAPE_depth (84%) and in the else branch (85%); the 0x60-0x62 block test as a hoisted bool (98.02%) or in the loop (98.99%); an unsigned column; a char or whole-word type store; operand order of the level size; a do/while level loop; if-form and ternary returns.
- `func_003B3CCC` (46.67%): retail is hand-written assembler like shpsubs func_003B3CD8 (the load comes before `jr ra`, with a nop in the delay slot); GCC always fills the delay slot with the load. The logic matches.

## shape/cmn/shpsubs: shape file helpers (partials)
- func_003B3CD8 (45%) and SHAPE_name (40%): retail is hand-written assembler (the assembler bgeu macro, an sltu with at, and the usw macro for the unaligned 4-byte name store, swr before swl, with a nop after the load). GCC emits the bounds check as sltu/bnez and a packed-int store as swl then swr, so the instruction order cannot match from C. The logic matches.
- func_003B3D40 (62%): same length and logic as retail (104 bytes); retail keeps an extra copy of the shape pointer in a1 and uses bnel with the type constant in v0, we put the constant in v1 and add one more addiu. Tried a plain while loop (55%), a do/while with the type test duplicated before the loop (62%).

- `set__Q24luno10cLunoTableRCQ24luno8cLunoVarT1` (94.18%): one more saved register than retail. Retail reuses the register holding `index` for the `&entry->Value` pointer once `index` is dead and fills the head-match delay slot with the hoisted constant 4. Tried: early returns vs a single exit, a prev/entry for-loop vs while, setIndex/setValue inlines, reference locals for the assigned slot, `prev` declared first.
| visualfx/punchfx | `render__8cPunchFX` | 83.31% | equivalent | Same instructions in the draw state setup; the sprite loop differs only in register allocation (retail keeps the three array pointers in s2/s1/s0 and the two UV addresses in s5/s4, reloads TheGraphicsMan into v0 at the end of the loop and fills the bgez delay slot with it; ours allocates the pointers in another order and loads the manager once more in the body). Tried: pointer-walking and indexed loops, up and down counters, do-while, declaration orders of size/uv0/uv1, a gm local. |
| visualfx/trickboostfx | `func_002EADD0__13cTrickBoostFX` | 99.58% | equivalent | Same instructions; in the three board-bone matrix fetches (`AnimModel->SkelMatrices[BoardChildSkelIndex]`, reloaded each time) retail keeps the base pointer in a0/a1 and adds `base + (index << 6)`, ours picks v1/a0 and adds `(index << 6) + base`. Tried: array index, pointer-plus-index, a cached matrix reference (90%), a cached buffer pointer (95%). |
## shape/cmn/unpackf: DXT decoders (partial)
- decodeAlpha__FPUiiPCUci (83.1%): logic checked against the asm (DXT3 nibble expand into the top byte with 64-bit `long` read-modify-writes, DXT5 8-value or 6-value alpha table, 3-bit indices through the jump table). Retail keeps the six interpolated alphas in t-registers and the stride/row counters in a different set than ours (frame 0x20 against our 0x30, one more saved register), and retail schedules the DXT3 second `ld` after the first `sd` with a single 0xFFFFFF mask register. Tried: `*src++` reads, a copied input pointer, `dst += 2` steps in place of an offset.
- decodeRGB__FPUiiPCUc (89.13%): logic checked against the asm (565 endpoints widened in 64-bit lanes, `| 0x40204` rounding bits, 4-colour 5:3/3:5 or 3-colour average palette, alpha 0xFF000000, then each entry swapped to 1555 through an `unsigned short` read of its low half, rows unrolled with dst stepped by stride). Retail keeps the second endpoint in $a1 where ours puts it in $s0, which shifts the channel registers in both palette branches; the 1555 conversion schedules the `& 0x1F` before the shift. Tried: endpoint and palette store orders, declaring the endpoints first, six channel extraction orders, inline casts in the 3-colour sum, three forms of the 0x8000 OR (the `(short)` form gives the retail `addiu -0x8000`).

## render/ps2bezierman: `Init__13cPS2BezierMan` (99.67%)
The code is right. The only differences are `lui v0, 0x50` / `addiu a2, v0, 0x4a00` (and 0x4b80) in retail, against
`%hi/%lo(gBezierUvGrid6x6/8x8)`. Naming 0x504A00/0x504B80 in symbol_addrs.txt breaks the link: a rodata pointer
in asm/data/397A58.rodata.s then refers to `gBezierUvGrid6x6`, which splat leaves out of undefined_syms_auto.txt
(even after `configure.py -c`), so ld reports an undefined reference. The names stay in the C++ only until splat
defines them (or the .bss split gives them a home); then this matches through the raw-%hi/%lo rules.
| visualfx/avalanche | `renderLines__20tActiveAvalancheNode` | 98.48% | equivalent | Same instructions, registers and stack offsets up to 0xD0; retail's frame is 0x40 bigger (0x1D0 vs 0x190), so fSinCos's s/c slots sit at 0x110/0x114 instead of 0xD0/0xD4: one unused t4Matrix-sized slot after preRotate's saved offset. Tried: the copy-constructed rotation (PSP form), position declared first, the axis as a named local or a temporary, a named angle local. Unused locals are dropped, so a dummy can't fill it. |
| visualfx/avalanche | `getFrameData__20tActiveAvalancheNodef` | 96.20% | equivalent | Same control flow, frame size and stack layout; register allocation only. Our inner emitter loop keeps the 30.0f constant in a callee-saved register (an extra fs7 save) where retail reloads it in the loop test, and `this` lands in s0 instead of s1, which renames registers throughout. Tried: do-while with an explicit precheck, while, for(;;) with a break, frameTime assigned in the test or carried between iterations (drops fs7 but CSEs the int frame), the test operands swapped, 30.0f * time, a local rate variable, passing true for the emitter's bool, one history pointer. The time/nextTime split (retail's mov.s fs3, fs0) needs nextTime as its own local. |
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

## sound/ssxAudio: `LoadMixes__9cSSXAudio` (96.68%)
Same instructions, stack slots and constants. Retail spills the hoisted `&mAudioMixes[0].musicLevel` to
`paLevel`-style addresses through a0/v0 in a different order in the prologue, and each `mAudioMixes[mNumAudioMixes].x =
value` store puts the index in v1 and the value in v0 (ours swaps them). Tried: `value` at function or loop scope, the
config-file object declared before `mNumAudioMixes = 0` (94.82%), a per-branch copy of `value`.
## online/sharedloginman: `func_00266578__Fi` (76.69%)

The memory card error mapper: a switch on D_004A33D4 (the request) and, inside, one on the error code (-2 to -8) giving a
result code (3 when unknown). Same switch tables and values as retail, but retail shares its tails (one `return 4`, one
`return 9`, one `return 3`, reached by jumps from several states) and tests with branches, where ours makes separate
returns or movn/movz conditional moves. Tried: nested switches everywhere, `if` chains, `!=` forms for the -2 test, and
`break` vs `return 3` for the default states 1/3/10.

## fe: `onWidgetMenu__21cFEStateBonusMaterialP7cUIMenuUiUi` and `onWidgetMenu__19cFEPopupOptionResetP7cUIMenuUiUi` (63%)
Both return 0x100 for menu events 8-9 (OptionReset: 7-9) and 0x101 otherwise. Retail branches out on
`event >= 10`, then picks 0x100/0x101 with `sltiu`+`movn` on `event < 8`. Tried: one `&&` range test (GCC folds
it into `event - 8 < 2`, 18%), a switch (57%), a ternary inside `if (event < 10)` (51%); two early returns are
closest (63%).

## intersect: `AddToHash__15cAIFwdDiffCacheP10tAIFwdDiff` (89.70%)
A sorted insert into the hash chain. Retail's loop starts with the load at its top; GCC rotates the `while` (an extra
`b`/`lw` in front). Tried: `for (;;)` with a break (53.5%, worse) and the `while` form (89.7%, kept).

## main: `Update__16cBXLoadIndicator` (85.64%)
Same result. Retail keeps 2.0f in one FPU register for the wrap loop (and the `&mAnimFrame` pointer in v0); ours
copies it (`mov.s`). Tried: a plain `while (mAnimFrame > 2)` (82.6%), a local plus pointer with a `do`/`while` (85.6%).

## visualfx/splashfx: `ReportSnowfall__14cSplashManagerf` (81.90%)
Same result (`mNumSplashesToAdd += intensity * (mLastCameraSpeed + 10) * (multiplier * (1/130))`). Retail stores
mLastSnowfallIntensity first and loads the multiplier after the compare; GCC moves the store into the branch delay.
Tried: dividing by 130 (62%, a real div.s), the reciprocal literal (81.9%).

## intersect: `RemoveFromHash__15cAIFwdDiffCacheP10tAIFwdDiff` (78.91%)
Same logic (skip key -1, walk the sorted chain, unlink the matching key, stop once past it). Retail re-reads `*link`
when stepping (`v0 = *link; link = &v0->mHashLink`) and branches into the compare first. Tried:
`link = &(*link)->mHashLink` (73%), a `for` loop with the early exit first (53%); the `while` kept is closest.
| _Unknown/func_002980B0 | `ResetAttachedSounds__9cSSXAudio` | 84.21% | equivalent | Same loop over AttachedSounds[30] (stop the handle and clear `used` when it is 1). Our build reverses the loop into a down-counter with a pointer at 0x5A00; retail steps a byte offset from `this` up to 0x5A0 and loads with the 0x5A00 displacement. Tried int, unsigned and `<= 29` loop bounds. |
| _Unknown/func_00195600 | `onWidgetEvent__21cFEStateBonusMaterialP8cUIThingUi` | 95.04% | equivalent | Every call and store matches; retail's switch tests `event == 5`, then `event < 6` (exit), then `event == 6`, ours drops the `< 6` test. Tried extra empty cases 7 and 7/8 (both worse, 91%). |
| _Unknown/func_00236250 | `gainFocus__18cGFUserSelectStatei` | 93.55% | equivalent | Same calls and stores. Retail stores the startupFlag register into mOverlayDone inside `if (startupFlag == 1)` and rematerialises 1 for the compare; ours keeps a constant 1 in a saved register, which shifts the register allocation (and the frame by 0x10). Tried `= startupFlag`, `= true`, testing mMode instead, and a switch for the mode (the switch fixed the signed range test). |
| _Unknown/func_00296088 | `CollisionSound__9cSSXAudioPC6cRiderP15tInstanceRecordi` | 98.91% | equivalent | Only register allocation: the clamp constant 127 and the instance's sound table swap a2/t1 (a5), and the fallback select comes out as movz instead of movn. Tried the fallback as an if in both directions and as a ternary, and loading the table before the clamp. |
| _Unknown/cUIThing_ctor | `__8cUIThing` (and `__Q28cUIThing10tAttrThing`) | not attempted in source | - | Both match with an inline `tAttrThing()` that sets mOrientation, mActive, mEnabled, mVisible = 1 and mPivot = 9 (the rest 0), as #pragma implementation copies of ui/uithing.h. But adding that constructor makes cUIThing(cUIScreen*, cUIThing*) in ui/uithing stop matching (it would run it too), so it is left out for now. |
| _Unknown/func_00140738 | `__11cRiderState` | 77.89% | equivalent | Same stores. Retail builds IntersectRIDList with an array-constructor loop (pointer up, count down from 63, padding nops) and PatchRID by a constructor that stores -1, as if tResourceID() set m_ID to -1; giving tResourceID() that body makes it 100% but loses 14 matches elsewhere (luno functions, cCollectPool, cCrowdMan2d, cWorld::resetMap), so the PS2 tResourceID() is empty and the member types are unknown. The cSlider() constructor (Terminus, Value, Rate = 0, as in the PSP build) is in. |
| be/beintnetwork | `func_0014EB08__19cBENetworkInterface` | 97.39% | equivalent | Swaps FastRecovery, StartFullBoost, StartingPoints and HeadStartSecs between Bragging[0] and [1] through a saved copy. Only the order of the last four stores (and their registers) differs; tried 14 statement orders. |
| ui/uitextscroll | `__13cUITextScrollP9cUIScreenP8cUIThing` | 67% (not in source) | - | Body is clear: tAttrTextScroll's constructor clears mMode, mShadow, mUnicode and mStaticColour, mList (a cList, PSP name) is built, the pointers, ids and offsets are zeroed and setInputMap(0) is called. Retail clears the four bits with one byte op (`lbu`/`andi 0xC6`/`sb`) while setUIData accesses the same bitfield word-wide; an inline constructor with unsigned int bitfields gives four word-wide masks (67%), so it is left as asm. |
| object/floatingnode | `updateNode__13cFloatingNode` | 98.43% | equivalent | Same arithmetic, clamps (bracket) and stores; OX and OY load into swapped registers, which reorders their two stores, and the three resets come out in another order. Tried all six reset orders with both OX/OY update orders, and computing the Y tilt first (97.7%). |
| object/flexrailnode | `updateNodes__15cSpringRailNode` | 99.17% | equivalent | Only the last loop's vector temporaries sit one slot (0x10) higher than retail, which makes the frame 0x110 against 0x100; a few registers follow. The first three loops match once `accel` is `t4Vector[8]` and one vector holds the angular step and then the summed rotation (retail shares sp+0x80). Tried: inline `~V`, a named direction, a named `V + V % rotation`, `!(...) * length`, `v += v % rotation`, rotation declared at the top |
| object/instancenode | `buildMeshMat__13cInstanceNodePC15tInstanceRecordiR8t4Matrix` | 99.15% | equivalent | Only stack slots in the parent walk differ. Retail multiplies `transform * scaled` (the reverse of vector.h's animscalemult, which puts the parent first) and passes both that product and the final `transform * root` through an extra 0x40 temporary, as an inline returning a matrix would; the explicit scaled-matrix code here has no such temporary. Tried: animscalemult (98.21%, product reversed), named result matrices. The parent index reuses `mesh` (retail keeps both in s0) |
| object/instancenode | `__13cDeadFadeNodeiP15tInstanceRecordP17tMakeDeadFadeDataP13cInstanceNode` | 99.38% | equivalent | Identical but for one instruction position: at the end of the parent-mesh branch of the matrix loop, retail keeps the last `sqc2` of the multiply before the `b` and leaves a nop in the delay slot; ours moves the store into the delay slot. Data is copied as a tMakeDeadData (the first 0xC bytes of the fade data, as retail's ldl/sdl copy shows) |
| fe/ovstatehud | `renderFinishMessage__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPQ213cOVStateHUD1P13tHUDRiderInfoib` | 95.50% | equivalent | Same instructions and constants. Retail multiplies size by elemScale into fv0/fv1 and loads the two pivot bytes (`lb a6`/`lb a5`) after the size stores, next to the calcElemPos jal; ours swaps fv0/fv1 and schedules the `lb`s between the multiplies. Tried y-before-x (93.8%) and an inline `scaleSize(t2Vector&, const t2Vector&)` helper (no change). |
| fe/ovstatehud | `renderUberChar__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPQ213cOVStateHUD1P13tHUDRiderInfoiiR8t2VectorRC8t2Vectorii` | 90.93% | equivalent | Same size and frame. Register allocation differs: retail keeps `mode` in s8 and spills &colour, ours spills mode; in the inlined glow, retail copies the glow colour before the position and size copies. Tried: defs[element] in place of a def pointer (84.9%), a separate `under = layer - 1` (86.9%) and `bkgdElement = element + 1` (90.9%). |
| util/menu | `render__21cUnknownGraphMenuItemRC5tRect` | 97.05% | equivalent | Same instructions, size and frame layout apart from one register: GCC keeps `%hi(D_004D53D0)` (the curve colour) in s7 from early in the function, which costs an extra saved register (frame 0x1F0 vs 0x1E0) and shifts a few registers in the curve block. Tried: setGraphColour for the box colour too (91.5%). Block-scoped uv/position (sharing retail's sp+0x110 slot) and the const tARGB& helper (colour reloaded after the draw-layer store) got it from 81% to 97%. |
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
## ai/riderhandler: `__13cRiderHandleri` (84.98%)

- **Best:** 84.98% (`scripts/check_func.py ai/riderhandler __13cRiderHandleri`).
- **Matches:** frame (0x1270), every base ctor call, the cRailslideMotion inline body, and the hand-written tail
  (RiderHandler = this, MotionState = MS_Num, ControlState = CS_Num).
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


## _Unknown/func_00351660: `getDeriv__10cAnimFramefR8t4VectorT2` (97.60%)

Same instructions and frame; only the registers of the value pointer and the segment-index pointer are swapped
(retail: values in s0, segment indices in s1). Tried the three declaration orders of val/seg/channel (97.60%,
96.20%), an index loop with vals[i] (90.70%), and loading *channel inside the mask test (90.70%).

## _Unknown/func_00351538: `update__10cAnimFramef` (94.45%)

cAnimFrame::update, getDeriv's sibling (Horner getValue instead of getDeriv; inactive channels keep their value).
Same instructions and frame; the saved registers of this, the loop counter and the three pointers are assigned
differently. Tried the declaration orders of seg/val/channel (92.16-94.45%).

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
| render/ps2bezierman | `func_0038D448__13cPS2BezierManiP21tUnknownVifCacheEntryPC18tUnknownPatchEntryiRPUl` | 93.71% | equivalent | Same instructions. Retail loads entry->Flag after the loop's first NumProjTextures test (hoisted out of the body); ours loads it first, which shifts the saved-register order. In the queued packet the address and copy registers differ (v0/v1/a0). Tried: the cached pointer inside the loop or inline in p[13] (not hoisted, 83.8-87.6%), the queue index as a separate statement or local (89.2-89.5%), the uncached OR on the element (90.8%), and the draw-state update with its operands the other way round (91.4%) |
| _Unknown/func_002ADDE0 | `MONITOR_DestroyAll__8cMonitorPM11cControllerFP11cControllerR11cControllerP16cMonitorInstance_i` | 96.19% | equivalent | Only the loop counter: retail counts i up with a signed compare (slti 48); an int counter is reversed into a down-count (92.33%), so the counter is unsigned (sltiu). The callback copy and bool come from the PSP inline cMonitorInstance::Calls(callback), which takes it by value; adding Calls to the locked sound/monitor.h gives 91.52%. Tried: while, <= 47, a sizeof bound, a continue form, a pointer counter, an index or reference local, and static inline helpers |
| _Unknown/FocusCallback___cl | `__cl__C13FocusCallbackRCQ24nash4CellRCQ24nash7CellKey` | 96.58% | equivalent | Same instructions and size. Retail hoists numboxes out of a loop with its test at the top, and adds i*32 to boxes with the other operand order (a0 vs v1); our goto loop reloads numboxes each pass and branches past the hit block. A for or while loop gets rotated (86-94%). Tried: continue and break forms, an IsNear helper, a numboxes local, and the near branch inverted |
| render/ps2graphicsman | `__12cPS2GridMeshiiP15cPS2GraphicsMani` | 80.18% | equivalent | Same stores and calls. Retail stores the members in the order m_iStripLen, m_pGfxMan, Scale, PackScale, m_iWidth, m_iHeight, m_iNumStrip, and stores Unknown1AC[1] and Unknown1B4[0] as soon as it computes them, then reloads Unknown1B4[0] for the first func_00386128 call (4 bytes longer). Ours keeps them in registers and stores them after Unknown1B4[1]/mbOK. Tried: an initializer list (72.70%), several assignment orders (72.55-72.70%), SetScale (58.16%), an else branch instead of the early return, a local mem pointer (best, 80.18%), Unknown1B4[0] from Unknown1AC[1] |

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

## ui/uivector: render2D__9cUIVectorff (98.99%)

- **Best:** 98.99% (`scripts/check_func.py ui/uivector render2D__9cUIVectorff`), 8 bytes short; same behaviour.
- **Differs:** only in the line-strip loop. Retail computes &mpVertices[i].p with a separate addiu 0x20 before each
  of the .x/.y +=; ours folds the 0x20 into the lwc1/swc1 offset. The PSP calls t4vect::x()/y() there, so it is
  an inlined reference-returning accessor our t4Vector lacks.
- **Tried:** direct member access, ->, casts, references and pointer locals (all fold the offset). Adding the
  accessors to t4Vector is a wide-header experiment, left for later.

## mem/memclass: MEMCLASS_create (99.19%)

- **Best:** 99.19% (`scripts/check_func.py mem/memclass MEMCLASS_create`); same behaviour.
- **Differs:** one register. Retail loads the constant 1 into v0 where ours uses v1 (and the knock-on move).
- **Tried:** hasmutex as int and as the PSP's bool (no change).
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

## _Unknown/func_001441B8: CalcAppliedDangerLevel__10cDangerMani (98.30%)

- **Best:** 98.30% (`scripts/check_func.py _Unknown/func_001441B8 CalcAppliedDangerLevel__10cDangerMani`).
- **Differs:** same control flow and calls; in the danger element distance test retail loads the element position
  before the rider position and radius and subtracts element minus rider, which ours only reproduces in load order by
  writing rider minus element (4 bytes short). The gp `.lit4` lines are the usual unlinked literals.
- **Tried:** element minus rider with the radius squared first, last or inline (98.19%), rider minus element (98.30%,
  kept), negated rider minus element (95.52%), squares named per axis (96.14%), a pointer to the element position
  (98.19%), a `t3Vector` difference (79.31%), and re-fetching the position in the loop (75.32%).
| _UnknownLib/filterchunk | `filterchunk__FP15STREAMHEADERtagP14STREAMCHUNKHDR` | 87.44% | equivalent | Same loads, compare and returns. Retail loads stream->filters into v1 and puts the chunk->type load in the blez delay slot; ours loads chunk->type before the blez. Tried: indexing stream->filter[i] (84.28%), a do/while with an explicit filters > 0 guard (81.39%), a filter pointer set inside the loop (84.28%) |
| _UnknownLib/queuerequest | `queuerequest__FP15STREAMHEADERtagP16REQUESTSTRUCTtag` | 96.57% | equivalent | Only the store order in the empty-list branch: retail stores lastreq, firstreq, then curreq in the b delay slot; ours stores curreq first. Tried: separate stores in retail order, a chained assignment, firstreq = curreq = req then lastreq (96.60%) |
| realcore/std/cmn/ustrcore | `func_003DBCD8` | 55.9% | equivalent | Same result. Retail loads *str once for the loop test and again for the compare against ch, and returns the index from the loop body; ours keeps the loaded character in a register and compares with beq. Tried: a separate str++ after the compare, `*str++ == ch`, a for loop over str[0] |
| realcore/std/cmn/ustrcore | `USTR_copycstr` | 81.2% | equivalent | Only the scheduling: retail puts i = 0 in the delay slot of the first beqz and the dest copy after it; ours sets i before the branch. Tried: index and pointer forms, declaring d before i |
| realcore/std/cmn/ustrcore | `USTR_ncopy` | 51.6% | equivalent | Same copy and terminator. Retail loads *src once for the zero test and again for the copy (a bnezl reload), like func_003DBCD8 in the same file; ours loads it once. Tried: a do/while with an explicit guard (47.0%), a for loop with the zero test as a break (48.8%) |
| sharedfileio/sharedfileio | `SFIOGetNumDevices` | 77.9% | equivalent | Same loop. Retail zeroes count, then copies it into device (daddu a1, a2); ours zeroes both separately. Tried: count = 0 at the declaration, device = count = 0 |
| sharedfileio/sharedfileio | `SFIORecoverFlushStart` | 83.9% | equivalent | Same stores and callback call. Retail loads the callback before its argument and puts the argument load in the jalr delay slot; ours loads the argument first. Tried: a direct call, the callback in a local first |
| sharedfileio/sharedfileio | `SFIORecoverCloseStart` | 83.9% | equivalent | Same stores and callback call. Retail loads the callback before its argument and puts the argument load in the jalr delay slot; ours loads the argument first. Tried: a direct call, the callback in a local first |
| sharedfileio/sharedfileio | `SFIORecoverUnMountStart` | 91.6% | equivalent | Same stores and callback call. Retail loads the callback before its argument and puts the argument load in the jalr delay slot; ours loads the argument first. Tried: a direct call, the callback in a local first |
| sharedfileio/sharedfileio | `_SFIOValidateMount` | 73.1% | equivalent | Same checks and results. Retail shares one return path and fills branch delay slots differently. Tried: early returns (this), one result variable (worse except GetFreeSpace, which keeps it) |
| sharedfileio/sharedfileio | `_SFIOValidateFind` | 79.1% | equivalent | Same checks and results. Retail shares one return path and fills branch delay slots differently. Tried: early returns (this), one result variable (worse except GetFreeSpace, which keeps it) |
| sharedfileio/sharedfileio | `_SFIOValidateSeekReadWrite` | 88.9% | equivalent | Same checks and results. Retail shares one return path and fills branch delay slots differently. Tried: early returns (this), one result variable (worse except GetFreeSpace, which keeps it) |
| sharedfileio/sharedfileio | `_SFIOValidateClose` | 84.3% | equivalent | Same checks and results. Retail shares one return path and fills branch delay slots differently. Tried: early returns (this), one result variable (worse except GetFreeSpace, which keeps it) |
| sharedfileio/sharedfileio | `_SFIOValidateUnMount` | 76.5% | equivalent | Same checks and results. Retail shares one return path and fills branch delay slots differently. Tried: early returns (this), one result variable (worse except GetFreeSpace, which keeps it) |
| sharedfileio/sharedfileio | `_SFIOValidateGetFreeSpace` | 84.9% | equivalent | Same checks and results. Retail shares one return path and fills branch delay slots differently. Tried: early returns (this), one result variable (worse except GetFreeSpace, which keeps it) |
| sharedfileio/sharedfileio | `_SFIOValidateGetFreeEntry` | 73.1% | equivalent | Same checks and results. Retail shares one return path and fills branch delay slots differently. Tried: early returns (this), one result variable (worse except GetFreeSpace, which keeps it) |
| sharedfileio/sharedfileio | `_SFIOValidateFlush` | 84.3% | equivalent | Same checks and results. Retail shares one return path (0x10 set in the last compare's delay slot, then falls into the `return error` copy); ours returns 0x10 separately. Tried: early returns (this), one result variable (59.1-86.7%), the action check with early return and a result variable for the error (78.2-84.9%) |
| sharedfileio/sharedfileio | `_SFIOValidateCreate` | 81.2% | equivalent | Same checks and results. Retail shares one return path (0x10 set in the last compare's delay slot, then falls into the `return error` copy); ours returns 0x10 separately. Tried: early returns (this), one result variable (59.1-86.7%), the action check with early return and a result variable for the error (78.2-84.9%) |
| sharedfileio/sharedfileio | `_SFIOValidateOpen` | 85.5% | equivalent | Same checks and results. Retail shares one return path (0x10 set in the last compare's delay slot, then falls into the `return error` copy); ours returns 0x10 separately. Tried: early returns (this), one result variable (59.1-86.7%), the action check with early return and a result variable for the error (78.2-84.9%) |
| sharedfileio/sharedfileio | `_SFIOValidateDelete` | 87.1% | equivalent | Same checks and results. Retail shares one return path (0x10 set in the last compare's delay slot, then falls into the `return error` copy); ours returns 0x10 separately. Tried: early returns (this), one result variable (59.1-86.7%), the action check with early return and a result variable for the error (78.2-84.9%) |
| sharedfileio/sharedfileio | `_SFIOValidateDestroy` | 81.2% | equivalent | Same checks and results. Retail shares one return path (0x10 set in the last compare's delay slot, then falls into the `return error` copy); ours returns 0x10 separately. Tried: early returns (this), one result variable (59.1-86.7%), the action check with early return and a result variable for the error (78.2-84.9%) |
| sharedfileio/sharedfileio | `_SFIOValidateSetAttr` | 79.1% | equivalent | Same checks and results. Retail shares one return path (0x10 set in the last compare's delay slot, then falls into the `return error` copy); ours returns 0x10 separately. Tried: early returns (this), one result variable (59.1-86.7%), the action check with early return and a result variable for the error (78.2-84.9%) |
| tagfile/tagfile | `_TagFileCalculatePaddedBufferSize` | 93.3% | equivalent | Same result. Retail adds the 12 to the padding before adding size (addiu then addu); ours adds size first. Tried: size + (pad + 12), pad + 12 + size, pad + total, sizeof(int) * 3 |
| sharedfileio/llsharedfileio | `llSFIOCalculateSaveSize` | 62.5% | equivalent | Same sizes (icon and data rounded up to 1 KB, plus 0x1400; 3 blocks). Retail branches on x & 0x3FF with the shared x >> 10 in the delay slot and adds 1 on the fall-through; ours (if/else) branches too but shifts separately on each path. Tried: if/else (62.5%, kept; the same with / and %, or with signed results), count++ after the shift (36.1-46.9%, GCC if-converts it with movn), a shared kb local (39.3%), the else case first (48.1%), ternaries (43.9%), a switch on x & 0x3FF (28.9%) |
| sharedfileio/llsharedfileio | `llSFIOProcessCreate` | 62.3% | equivalent | Same mount, find, free space/entry checks, create, the three open/write/flush/close passes (system data, view.ico, icon.sys), unmount, device retry and recover calls. Retail gives every step its own callback call and return; GCC cross-jumps the identical call tails, as in the other _SFIOProcess* steps. Tried: the retry state in its own local (62.3%, kept; 61.4% with `current` reused) |
| sharedfileio/llsharedfileio | `llSFIOProcessDelete` | 69.1% | equivalent | Same mount, find, three removes (icon.sys, view.ico, the system data file), destroy, unmount, device retry and recover calls. Callback call tails are laid out differently, as in llSFIOProcessCreate. Tried: the no-card (error 3) handling inline in each remove (69.1%, kept) and through one shared label (67.0%) |
| sharedfileio/sharedfileio | `SFIOSeekStart` | 79.0% | equivalent | Same checks, state, copy and seek calls. Retail branches with bnez to the `whence != 0` block placed last; ours puts that block first. Tried: early return for `whence == 0`, if/else in both orders (no change) |
| sharedfileio/sharedfileio | `SFIOReadStart` | 98.5% | equivalent | Same stores and call. Retail reloads `_SFIOState` into a0 after the copy, ours into v0. One try |
| sharedfileio/sharedfileio | `SFIOWriteStart` | 98.5% | equivalent | Same as `SFIOReadStart` |
| sharedfileio/sharedfileio | `SFIOOpenStart` | 95.3% | equivalent | Same checks, device choice, state and mount call. Retail reloads `_SFIOState` into a0 for the shared state/device stores where ours copies the device to v1; the mount call's registers differ. Tried: per-branch stores (82.4%), a `found` local and both store orders |
| sharedfileio/sharedfileio | `SFIODeleteStart` | 95.3% | equivalent | Same as `SFIOOpenStart` (states 5 and 2) |
| sharedfileio/sharedfileio | `SFIOCreateStart` | 83.5% | equivalent | Same as `SFIOOpenStart` (states 4 and 1) plus the name length check. Retail stores state and device in each branch and keeps the constant 1 in s0; the length check's return is placed late |
| sharedfileio/sharedfileio | `SFIOGetNextDevice` | 0% (objdiff alignment) | equivalent | Same search up or down from the current device's low half (`lh`), -1 when none, 18 for a bad direction. Retail tests the first device before a rotated loop with the short counter strength-reduced (`device << 16` + 0x10000); ours compiles the loop another way and objdiff can't line the two up. Tried: for loop with break, while loop |
| sharedfileio/sharedfileio | `_SFIOProcessSeekReadWrite` | 61.6% | equivalent | Same state checks, size check and recover call. Retail's action dispatch is a compare chain with the shared `*state = 2` store at the end; ours lays the switch out differently. One try |
| sharedfileio/sharedfileio | `_SFIOProcessClose` | 62.3% | equivalent | Same flush, close and unmount steps and recover calls. Retail compares the action unsigned (sltiu) and duplicates the `*state = 2` tails. Tried: an unsigned action field (63.0%) |
| sharedfileio/sharedfileio | `_SFIOProcessRecover` | 83.7% | equivalent | Same steps. Retail loads `_SFIOCallbacks` after the action store; ours hoists it into a beql delay slot |
| sharedfileio/sharedfileio | `_SFIOProcessOpen` | 61.4% | equivalent | Same mount, find, open and unmount steps, device retry and recover call. Retail's action dispatch is a compare chain with shared `*state = 2` tails; the switch lays out differently, as in the other process steps. One try |
| sharedfileio/sharedfileio | `SFIOInit` | 93.2% | equivalent | Same checks, allocations, device mask, callback copy and table setup. The saved registers for the three parameters and the count are assigned differently. Tried: a separate getFile check (91.9%) |
| sharedfileio/sharedfileio | `SFIOStringToShiftJIS` | 91.5% | equivalent | Same table, ranges and byte swap. Register allocation differs. One try |
| sharedfileio/sharedfileio | `SFIOShiftJISToString` | 94.8% | equivalent | Same table search and ranges. Register allocation differs. One try. Note that retail maps punctuation entries 0x1D-0x20 back with `k + 0x7B`, not the `k + 0x5E` that would invert SFIOStringToShiftJIS; the C keeps retail's constant |
| tagfile/tagfile | `_TagFileLocateTag` | 95.2% | equivalent | Same search (the index-th map entry with the id). Retail keeps the cursor in v1 and the end in a2; ours swaps them, which also flips the sltu operands. Tried: id == entry->id (helped), end computed in the for initialiser |
| tagfile/tagfile | `_TagFileUpdateTag` | 95.2% | equivalent | Same loop and store. Retail keeps the cursor in v1 and the end in a3; ours swaps them. Tried: the same forms as _TagFileLocateTag |
| tagfile/tagfile | `_TagFileAddTagToMap` | 91.3% | equivalent | Same stores and result. Retail copies the entry pointer with a daddu and reloads _TagFileData after storing the value at +0xC; ours keeps it in a register. Tried: a pointer-typed value field (no change) |
| tagfile/tagfile | `_TagFileCalculateFileID` | 93.9% | equivalent | Same checksum call and 4-byte copy. Only the registers of the last load/copy differ (v0/v1 swapped) |
| tagfile/tagfile | `TagFileGetNumber` | 96.8% | equivalent | Same count. Retail loads _TagFileData into v1 and the count into v0; ours swaps them (the same loop shape as _TagFileLocateTag) |
| tagfile/tagfile | `_TagFileSkipData` | 96.8% | equivalent | Same calls and result. Only the operand order of the beq comparing the AddTagToMap result with dataEnd differs. Tried: swapping the comparison (60.3%) |
| tagfile/tagfile | `TagFileProcess` | 97.7% | equivalent | Same state machine, calls and results. Retail loads `*state` again for the `!= 2` test after the `== 0` test; ours keeps the first load. Tried: an if chain for the open step's error (89.5%; the switch fixed the layout), store order of the reset |
| crypt/cryptxor | `_CryptXOR_Encrypt` | 78.7% | equivalent | Same XOR loop, key wrap and state change. Retail computes `KeyCurrent + 1` in the delay slot of the wrap test and has no else branch; the loop counter and pointer registers differ. Tried: a ternary (movz, 18.5%), a `next` local (54.4%), early return on the state (71.3%) |
| crypt/cryptxor | `_CryptXOR_Decrypt` | 78.7% | equivalent | Same as `_CryptXOR_Encrypt` (state 8 instead of 7) |
| dirtysock/dirtyelf | `DirtyElfGetSymbolAddrByIndex` | 91.8% | equivalent | Same checks, strcpy and address. Retail moves `index` into s0 on entry and loads the symbol table into a1; ours keeps `index` in a1 until the shift. Tried: early return (79.3%), pointer arithmetic written out (no change) |
| dirtysock/dirtyelf | `_DirtyElfRelocateSection` | 90.5% | equivalent | Same R_MIPS_32/26/HI16/LO16 handling, import remap and HI16 queue (31 entries). Register allocation and the placement of the loop increments differ. One try |
| _UnknownLib/func_003B5158 | `SNDSYSI_init__FPvii` | 97.4% | equivalent | Same install check, heap set-up, getopts/setopts, chan and banklist allocation, platform init with its failure path and srcchancfg3d table. Only the li 0x7F for Unknown175 is scheduled before the Unknown330 store instead of after it. Tried: every order of the four stores after SNDSYS_leavecritical, unsigned or volatile field types, a void* Unknown330, a local SNDGLOBALSTATE pointer (91.1%) |
| snd/cmn/smidaz | `SNDMIDI_azimuth` | 93.5% | equivalent | Same flow as SNDMIDI_pitchmult: store the azimuth, then SND3dpos on each of the sequence notes at the azimuth plus its channel azimuth10 << 6. Only the sequence index and the 23..0 loop counter swap s3/s4. Tried: declaration orders, early returns, operand order, a separate unsigned short local (87.3%), indexed partials (92.3%), pointer and while loops (92.5%/87.2%) |
| sharedlogin/sharedlogin | `_SLoginStepCurrentStartup` | 97.4% | equivalent | Same step reset, step copy into `previous`, empty three-pass loop and switch. Retail reuses the `result` register (a1) for the loop counter; ours gives the counter its own register. Tried: loop before the copy (80.0%), loop before `step.current = 4` (78.3%), while loop, signed counter (94.9%), declaration order (no change) |
| realcore/codec/cmn/unpack | `unpackz` | 82.4% | equivalent | Same 0xFB check and RefPack (0x10/0x90) decode; the other formats (0x18, 0x1C, 0x46, 0x98, 0x9E) are compiled out. Retail keeps every empty case label in the compare tree; our build drops 0x1C and 0x9E. Tried: each case on its own, other case orders, `default: break` (no change), `default: len = 0` (83.5%, but bigger), `default: return 0` (70.5%) |
| dirtysock/protoaries-e | `ProtoAriesCreate` | 98.5% | equivalent | Same size clamp, allocation, aligned address block and buffer, cache syncs and 'sess'/'crea' call. v0 and v1 are swapped for the stack constant 1 and the handle check (as in `DirtyDnasStart`) |
| dirtysock/protoaries-e | `ProtoAriesListen` | 89.0% | equivalent | Same sockaddr fill (family 2, port and address bytes), cache sync and 'sess'/'conn' call. Retail shifts the address bytes one at a time into a3 just before each store and returns -1 through a likely branch; ours computes the shifts up front. Tried: the body under `if (family == 0)` with the address block volatile (89.0%, kept; 87.4% not volatile), an early return (86.5%), a result variable (87.3%) |
| dirtysock/protoaries-e | `ProtoAriesStatus` | 97.8% | equivalent | Same 'sess'/'stat' call and 'port'/'addr'/'ladr'/'lprt'/'ibuf' reads. Register allocation differs (v0/v1/a2 for the kind constants and the address block) |
| dirtysock/protoaries-e | `ProtoAriesSend` | 92.6% | equivalent | Same header bytes (kind, tag, size big-endian), two-piece send vector and 'sess'/'send' call; the same argument-to-register mapping. The callee-saved registers are saved in a different order and the byte shifts are scheduled differently. One try |
| dirtysock/protoaries-e | `ProtoAriesPeek` | 99.7% | equivalent | Same receive-buffer refill ('sess'/'recv' with `ProtoAriesRecvCB`) and packet header parse. v0 and v1 are swapped for the callback address, and the length is built in v0 rather than t1. Tried: the length check flipped (99.7%, kept; 95.7% with `len > 0` first), the receive fields volatile (kept; 80.9% without) |
| dirtysock/protoaries-e | `ProtoAriesRecv` | 98.6% | equivalent | Same peek, copy, position advance and refill. v0 and v1 are swapped for the callback address, as in `ProtoAriesPeek`. Tried: `recvPos += len + 0xC` (98.6%, kept; 98.4% with `recvPos + 0xC + len`) |
| netgame/netgamelink | `NetGameLinkSend` | 93.5% | equivalent | Same size rounding, free-space check against the acked count, `sendPos` update and gmlk/send rpc call. Retail stores the new `sendPos` in the delay slot of the header call; ours stores it before the tag constants. Tried: `sendPos` read into a local (no change), the call header in a local (no change), the space check inverted (92.6%) |
| dirtysock/netconnps2 | `NetConnStartup` | 99.7% | equivalent | Same started check, rpc start, 'netw'/'crea' call and flag. v0 and v1 are swapped for the constant 1 passed on the stack and the result pointer (as in `DirtyDnasStart`). Tried: a variadic rpc call prototype (no change) |
| dirtysock/netconnps2 | `NetConnQuery` | 93.9% | equivalent | Same 'netw'/'list' call and arguments. The stack-argument stores are scheduled in a different order; v0 and v1 are swapped for the constant 1 passed on the stack and the result pointer (as in `DirtyDnasStart`). Tried: a variadic rpc call prototype (no change) |
| dirtysock/netconnps2 | `NetConnConnect` | 78.5% | equivalent | Same 'netw'/'star' call and arguments. Retail saves ra before moving `config` into s0 and loads the tags after; ours loads the tags first. `param` is unused. Tried: a variadic rpc call prototype (no change) |
| dirtysock/netconnps2 | `NetConnStatus` | 98.7% | equivalent | Same chain of kind checks ('open', 'onln', 'conn', 'host', 'addr', 'macx', 'bbnd'/'type') and 'netw'/'stat' calls. v0 and v1 are swapped for the constant 1 passed on the stack and the result pointer (as in `DirtyDnasStart`). Tried: a variadic rpc call prototype (no change) |
| dirtysock/netconnps2 | `NetConnMAC` | 78.5% | equivalent | Same 'macx' status read and the same 13 hex characters after '$'. The byte loads and nibble lookups are scheduled in a different order. One try |
| dirtysock/netconnps2 | `NetConnDisconnect` | 99.5% | equivalent | Same 'netw'/'shut' call. v0 and v1 are swapped for the constant 1 passed on the stack and the result pointer (as in `DirtyDnasStart`). Tried: a variadic rpc call prototype (no change) |
| dirtysock/netconnps2 | `NetConnShutdown` | 96.5% | equivalent | Same started check, disconnect, 'netw'/'dest' call and flag clear. v0 and v1 are swapped for the constant 1 passed on the stack and the result pointer (as in `DirtyDnasStart`). Tried: a variadic rpc call prototype (no change) |
| dirtysock/dirtydnas | `DirtyDnasStart` | 88.0% | equivalent | Same call. Retail loads `%hi(_DirtyDnasRelInit)` into v0 and the pointer into v1; ours swaps them |
| dirtysock/dirtydnas | `DirtyDnasExecute` | 98.5% | equivalent | Same loop and calls. Same v0/v1 swap as `DirtyDnasStart`, and s1/s2 are swapped for the callback and the constant 1 |
| netgame/netgameutil | `NetGameUtilDestroy` | 99.6% | equivalent | Same 'gmut'/'dest' rpc call and arguments. v0 and v1 are swapped for the constant 1 (as in `DirtyDnasStart`). Tried: a variadic rpc call prototype (no change) |
| netgame/netgameutil | `NetGameUtilReset` | 99.6% | equivalent | The 'gmut'/'rset' rpc call; same v0/v1 swap as `NetGameUtilDestroy`. Tried: a variadic rpc call prototype (no change) |
| netgame/netgameutil | `NetGameUtilConnect` | 94.1% | equivalent | Same 'gmut'/'conn' rpc call, arguments and result. The stores of the constant 1 and the result pointer to the stack args are scheduled differently. Tried: a variadic rpc call prototype (no change) |
| realcore/system/cmn/realexit | `REAL_addexit` | 45.1% | equivalent | Same two searches of the 64-entry exit table. Retail peels the first slot of the free-slot search and indexes `D_00450C78[i]` on each pass; ours walks a pointer. Tried a peeled first slot (54.6%) and a while loop (44.1%) |
| realcore/file/cmn/locatbig | `BIG_locateentryz` | 99.1% | equivalent | Same code; in the index loop retail computes the name address (entry + offsetbytes + sizebytes) before copying entry + offsetbytes to its own register, ours copies first. Tried for/while, i++ placement, compare order, a fields variable and several spellings of the name address |
| _UnknownLib/sn114lib/func_003D6F80 | `func_003D6F80` | 95.52% | equivalent | Same loads, divides and bit loop. Retail computes r*width twice (written as `(r + 1) * width`, which got it from 84%), then forms the bitmap pointer as `(first >> 3) + 1` added to data after the `remaining > 0` test; ours does the +1 before the test and adds in the other operand order (one addiu/addu pair). Tried: the pointer inside the if (80.41%), a byte local (89.43%), `&data[(first >> 3) + 1]`, `data + 1 + (first >> 3)` and `(first >> 3) + 1 + data` (95.41%), `data + (first >> 3) + 1` (best) |
| snd/cmn/sstpmult | `SNDSTRM_pitchmult` | 86.36% | equivalent | Same instructions. Retail puts the `slti pitch, 0x4001` in the null check's delay slot and loads 0x4000 after it; ours loads 0x4000 in the delay slot and does the slti after. Tried an early return, if/else with a result variable, the clamp before the null check, a ternary, `0x4000 < pitch`, `>= 0x4001`, a local copy, and a chained store; also compiled the body as C, and with SN 1.14: all schedule it like ours. |
| snd/cmn/sst3dpos | `SNDSTRM_setazimuth` | 67.27% | equivalent | Same instructions. Retail tests the stream with `beql v0, zero` and `li v0, -8` in its delay slot, so the fall-through ends in `li v0, 0` straight into the epilogue; ours uses a plain `beqz` and puts the -8 in its own block that branches to the epilogue (the same null-check scheduling as SNDSTRM_pitchmult). Tried (12): an early return, if/else, `if (stream)` with the return -8 last (70.00%), goto, a result variable set before the call (43.68%) or in an else (70.00%), a ternary on the return, an assignment inside the test, an int compare of the pointer, and the SND3dpos call before or between the two stores. |
| _UnknownLib/sn114lib/func_003D7C38 | `func_003D7C38` | 99.24% | equivalent | Register names only: retail keeps the D_0044FFF8 base in a5 and slot*4 in a4, ours the other way round. Same instructions otherwise. Needs `int next = -1` (the -1 stores reuse it), `while (next != -1)` with a separate `(unsigned)next >= 16` break (a combined test folds the -1 check away), `active != 0` as the main branch, and `voices[next].active = 0` before `next = voices[next].next`. Tried: slot as unsigned int / unsigned char, declaration order, slot = 0 up front |
| _UnknownLib/sn114lib/func_003D7D58 | `func_003D7D58` | 86.74% | equivalent | Same loop, tests and calls. Two differences: the prologue computes the voices[index] addresses in a different register order, and in the steal branch retail addresses voices[i].sound through `D_00450068` (splat's name for D_0044FFF8+0x70) where ours relocates against `D_0044FFF8+0x70`. Tried: the age/sub of voice i read into locals before the test (81% -> 86.7%) |
| _UnknownLib/sn114lib/func_003DAC20 | `func_003DAC20` | 97.94% | equivalent | Register names only: retail keeps the wrap limit in a2 and the previous-entry pointer in a0, and ours swaps them. Tried: the limit from the entry vs the previous pointer, the add order, declaration orders, the parameter as the moving pointer, an unsigned limit, and a pre-increment test (80-97.9%) |
| _UnknownLib/sn114lib/func_003DA750 | `func_003DA750` | 97.50% | equivalent | Register names only: retail builds the bitmap pointer in a3 (width's register), and ours uses a1 (the slot's). Tried: col += width*row (84% -> 97.5%), the width read at the top, an inline helper shared with func_003D8780's shape, and the order of the n and p statements |
| _UnknownLib/sn114lib/func_003DB838 | `func_003DB838` | 94.28% | equivalent | Same code and size. Retail keeps the slot pointer in t2 and out+0xC in t3 (ours swaps them), stores out->ids[3] before the other initial stores, and adds the row offset as rec + off. Tried: the rec/base split (85% -> 94%), the end and start products split into two statements, the order of the initial stores and declarations, and rec = rec + off vs off + rec |
| _UnknownLib/sn114lib/func_003D9ED0 | `func_003D9ED0` | 95.09% | equivalent | Same code and size. Retail keeps the loop counter in a3 and the middle triple byte in t0, and ours swaps them. Retail also computes the words pointer before the count > 0 guard. Tried: a do-while under count > 0 with the triple stored after the loop (41% -> 85%), the pointer copy inside the guard (95%), declaration orders, and for-loop forms (48%) |
| _UnknownLib/sn114lib/func_003D9AC8 | `func_003D9AC8` | 92.31% | equivalent | Same stores and loops. In the entry-copy loop, retail walks the entries with a pointer biased to the third short (stores at -4/-2/0) and a countdown copy of the count, loads STATE.w8 only after the count test, and has no second guard; ours tests the count twice. Tried: do-while countdowns with index or pointer walks (85-88%), an unsigned count (78-85%), and dropping the if around the loop (62-87%) |
| snd/cmn/sseqres | `SNDseqresume` | 96.50% | equivalent | Epilogue order only: retail restores s0 then s1, ours s1 then s0 (the `daddu v0, s0` just before holds lq s0 back). Same instructions otherwise. Tried: separate index and status locals, a sequence pointer, the call in the if, a handle copy, an if/else (worse); with SN 1.14 the stack layout differs. |
| _UnknownLib/sn114lib/func_003D7418 | `func_003D7418` | 95.23% | equivalent | Same code and size. In the linked branch retail builds the voice-state base in a3 and reads a[slot] into a2 (ours uses a2/a1), and it lays out the level load as one lhu per branch with two jumps where ours joins first. Tried: the bounds check as && (branchy, 91.7%), & and a ternary (87-93%), good = a < 16 then cleared when b >= 16 (95.2%), one call per branch, the level as int/unsigned short/sound pointer, an unsigned slot, declaration orders, and the bank search in pointer vs indexed form (88.9% -> 93.7%) |
| snd/cmn/smidptch | `SNDMIDI_pitchmult` | 95.28% | equivalent | Scheduling only: retail puts the `lui` of D_0050A120 in the index check's delay slot (ours the `li 0x70`), and restores s0 before s1 in the epilogue (ours s1 first, as in SNDseqresume). Same instructions otherwise. Tried: an early return on the status (94.24%), goto to the end, if/else with a return (worse), an early return on the index (91.30%), indexing D_0050A120 directly. |
| _UnknownLib/sn114lib/func_003D85C8 | `func_003D85C8` | 84.66% | equivalent | Same logic, 16 bytes short. Retail keeps the shift constant 1 in s4 for the whole iteration and copies it into ok (daddu s1, s4, then movz/movn), and so runs out of saved registers: vals stays in a2 and is saved around the func_003D83B8 call with n. Ours folds the 1 into immediates and an sltiu, and keeps vals in a saved register. Tried: a do-while with a mask pointer (68% -> 79%), 0xFFFFFFFC vs ~3 and the word-address grouping (83%), one shared bit & m test for the words and vals paths (85%), an int one = 1 local for the shift and the ok stores, unsigned bit and int id, and moving ok = 0 |
| _UnknownLib/sn114lib/func_003D69F0 | `func_003D69F0` | 96.94% | equivalent | Same logic, 4 bytes short. The slot-data check loop holds count and i in swapped registers (retail a1/a0), and retail builds the bitmap byte pointer as ((start >> 3) + 1) + bm where ours adds bm first. Tried: one exit through result (71% -> 89%), bit and byte computed before the count > 0 test and end as (r + 1) * width / n (97%), the pointer as bm + ((start >> 3) + 1), &bm[...], a byte local and (start >> 3) + 1 + bm, p++ before the loop and (p + 1)[i], and a count local |
| _UnknownLib/sn114lib/func_003D93C0 | `func_003D93C0` | 98.25% | equivalent | Same logic and branches, 4 bytes short (only the trailing alignment nop). Registers only: retail keeps done in s8 and limit in s7 (ours the reverse), the inlined func_003DA910 sum and buf pointer in s3/s2 (ours s2/s3), and loads count before start for the entry end (ours start first). Tried: indexed and pointer entry access, end held before the increment (what gave retail loop shape), for/break and while forms, swapped stop/wrapped/done/total declarations, limit compare forms, a local for the percent, count + start order. |
| _UnknownLib/sn114lib/func_003D8E58 | `func_003D8E58` | 89.79% | equivalent | Same logic and branches, 12 bytes short. Retail runs out of saved registers: it holds the pattern offsets pointer (rec + 8) in s8 and keeps q and ok in t4/t5, saving them around the func_003DB838 call (sq/lq); ours keeps q in s8, needs no spill and has a 0x10 smaller frame. Tried: a separate index for the word-clear loop (kept), block-scoped loop variables, an `unsigned char* hdr` local (outside and inside the retry loop, which gives the frame size but spills hdr to the stack), byte-pointer and pointer-arithmetic forms for the offset read, an entry pointer for q->entries[i]. |
| _UnknownLib/sn114lib/func_003D9830 | `func_003D9830` | 95.00% | equivalent | Same logic, 4 bytes long. Retail sets v0 = 0 before the callback check and branches straight to the shared epilogue; ours branches around a `b` with the 0 in its delay slot. Otherwise registers and store order only: the bitmap byte address is added in the other operand order, and the callback info stores (id/length, and the key/value loads before the call) use different temporaries. Tried: one result variable for both returns (it moves to s8), a goto to a shared end, early and late `return 0` forms, a ternary, a counted for loop (kept, it gives retail loop counter), a do/while with a pointer, a separate byte index (kept) and the bitmap address written without SLOT_DATA, several store orders. |
| _Unknown/func_00187580 | `onPopupEvent__15cFEStateMemCardP8cUIStateUi` | 99.84% | equivalent | Same code and size; registers only. The constant 1 for mIsRetryPressed, loaded in the beqz delay slot after the xori, is in v1 in retail and v0 in ours. Tried: an if/else on event == 0x10 (94%), a switch on event (83-87%), early returns (87-94%), a bool retry local stored or tested (91-95%), the cancelled bool form used here (99.84% once the callees carry their member names), int and xor forms of it, !cancelled and a retry = true local as the stored value, declaring it at the top, a >= / <= range and a nested type check. |
| sound/speechsys | `func_002B04D8__15cSpeechInstancei` | 99.12% | equivalent | Same code and size; registers and load order only. Before the three unknownSlot1 calls retail holds the cSpeechSys pointer in t0 (ours a3) and loads request->mOffset before mStream and Unknown8CC. Tried: a non-const request, a reference, request[0] and int-array indexing for the offset, an offset local (92%), int/unsigned/pointer/enum types for mOffset, C-style casts, &path[0], a lang local, declaring bank first, a shared MONITOR_Create after the branches (86%) or one unknownSlot1 call (83%); a return in each branch (kept) gives retail tail layout. |
| snd/cmn/spktplay | `SNDPKTPLAY_create` | 88.03% | equivalent | Same logic and stores, 20 bytes short. For the final D_005157B8.ppc[i] = pc, retail keeps %hi(D_005157B8) in s8 and a separate i*4 offset in s3 across the platform calls, then adds them (so it saves s8 and has a 0xA0 frame); ours reuses the search loop's &ppc[i] pointer in one saved register. Tried: the create code inside the loop (62%; it reloads the channel count), goto out of the search loop (88%, used; 88.03% with sso.set.maxstreams, as the D_0050A92E relocation name differs), while and do-while forms (87-88%), break with a count local or a reloaded count (71-74%), a pointer induction variable (77%), an SNDPACKETSTATE* local at the top, after entercritical or in the loop (83-88%), *(ppc + i) for the store, and unsigned/short/char indexes (82-87%). |
