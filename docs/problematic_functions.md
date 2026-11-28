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
| ai/rider | `renderLights__6cRider` | 74.58% | equivalent | Retail returns the loaded mIsRiderOnScreen (0) on the false path with `ld ra` in the delay slot, and sets v0 = 1 after the call; every form tried materialises the 0 or keeps the result in another register |
| replay/replay | `allocReplayFrame__7cReplay` | 90.50% | equivalent | Scheduling only: retail loads FreeFrameList.NumFrames from 0x3C4(a0) and computes &FreeFrameList in the branch delay slot; the compiled code computes &FreeFrameList first (tried the inline getter, the field, `< 1`, a negated test, a separate declaration) |
| ai/control/handplantcontrol | `playHandplantAnim__17cHandplantControl14eHandplantModeQ222cHandplantControlState14eHandplantType` | 96.56% | equivalent | Retail stores the quaternion product to a second, never-read stack slot (0x0) before copying it to Orientation.Q (frame 0x90, ours 0x80); every other instruction matches. Tried a named local (init, assigned, chained, reference), a separate halfTurn local, a t3Vector axis local, a t4Vector or tPose temporary |
| object/texflipmodifier | `setupTexFlip__16cTexFlipModifier` | 99.75% | equivalent | The three-short clear of the first material record: retail walks up from record+2, ours down from record+6 (same three stores of -1). An explicit *p++ pointer walks up but starts from a base at record+2 instead of record+0 (97.35%). Tried indexed and pointer forms, a down-counting k, an unsigned k, a record pointer or reference, an inline clear() |
| bx/dlmall | `dlfree__14cDynamicMemManPv` | 95.03% | equivalent | dlmalloc 2.7's free. Retail reads the chunk header and writes the fast chunk's fd through ptr (-4(ptr), 0(ptr)) while keeping the chunk pointer in a3; ours goes through the chunk pointer (one extra instruction). Reading ((unsigned*)ptr)[-1] and storing through ptr reaches 98.31% (an odd -0x8000 address split, 4 bytes long); a volatile header pointer reaches 97.96% with only a lui/lw swap (rejected as unnatural). Also tried dlmalloc's unlink/insert order and several declaration orders |
| replay/frame | `applyBucket__7cReplayi` | 90.31% | equivalent | Same loop as cBucketMan::applyBucket over TheBucketMan; retail computes &TheBucketMan into a0 and copies it to s2 in the call's delay slot, the compiled code builds it in s2 and copies to a0 (also 16 bytes less stack). Tried a pointer, a reference and a while loop |
| replay/frame | `saveBucket__7cReplayP15cReplayFramePtri` | 94.02% | equivalent | Same &TheBucketMan difference as applyBucket: retail computes it into a0 and copies it to s3; the compiled code builds a0 and s3 separately (4 bytes shorter), with the prologue saves ordered differently. Tried a pointer or reference declared before/after num.clear(), the first call made directly on TheBucketMan, no local, a const pointer, while and for loops, a two-int array header |
| object/railmannode | `unloadSection__12cRailManNodeUi` | 95.84% | equivalent | Retail computes the rail entry's address twice (i*4 + node, then node + i*4) and uses beq with the second addu in the delay slot; the compiled code shares one address and uses beql. Tried nesting, continue, a local node, a tResourceID copy and an entry pointer |
| ai/motion/wipeoutmotion | `stepAirMotion__14cWipeoutMotion` | 94.43% | equivalent | The blend rate clamped to one tick: retail shares the TimeWarp load, divides in one arm and multiplies by 59.999996 (1/(1/60)) in the other. `TimeWarp / (cond ? left : 1/60)` reaches 97.60% but divides in that arm (may differ by rounding). Tried: if/else, ternaries with and without a timeLeft local, a reciprocal form, >?, fMax, the expression inside the call |
| object/movenode | `onCollide__9cMoveNodePC12tCollideInfoPC14tIntersectInfoP6cBeing` | 97.55% | equivalent | At the runCollide virtual call retail keeps the vtable pointer in s1 across getAIIndex and loads slot 9 from 0x48/0x4C of it; ours keeps vtable+0x48 (one extra addiu) and swaps s0/s1. Tried: a local pointer or reference, the RootTransform field, a bool result, == false, != true, unsigned getAIIndex, int runCollide, nested ifs |
| util/menu | `render__13cEnumMenuItemRC5tRect` | 78.47% | equivalent | Loop layout: retail enters the loop through a jump to the test and hoists `%hi` of the "-- Invalid --" string above the loop |
| util/menu | `__15cExpandMenuItem` | 81.17% | equivalent | Embedded cExpandMenuItemMenu construction: extra saved register for `&ExpandMenu`; retail stores its vtable relative to `this` |
| util/menu | `__15cExpandMenuItemiP9cMenuItem` | 80.43% | equivalent | Same as above |
| input/inputparse | `parseSum__15cInputMapParser` | 97.33% | equivalent | Copy of the new node pointer: retail builds the node in v0 and moves it to s1; the compiled code goes through v1 |
| input/inputparse | `parseProduct__15cInputMapParser` | 97.39% | equivalent | Same new-node copy difference as parseSum |
| input/inputparse | `parseTerm__15cInputMapParser` | 97.83% | equivalent | Which register carries node-type constants and the return value at the node-building returns |
| util/menu | `input__14cAngleMenuItem` | 97.83% | equivalent | FPU register numbering in the step/clamp block; same family as cFloatMenuItem::input |
| main/memcard | `managerDeviceSelectUpdate__17cMCOverlayManager` | 92.93% | equivalent | The "not initialising" test: retail compares the state with `xori`/`beqz` per value, ours with `li`/`beq` |
| main/memcard | `UpdateLoad__17cMCOverlayManager` | 96.74% | equivalent | Retail reads mCurrDeviceStateLast into v0 then copies it to v1, and tests the Load state with `xori`; ours loads into v1 and uses `li`/`beq` |
| main/memcard | `UpdateCheckCards__17cMCOverlayManager` | 94.48% | equivalent | Same device-state register pattern as UpdateLoad, plus block order in the bit tests |
| main/memcard | `UpdateReadingCard__17cMCOverlayManager` | 95.85% | equivalent | Same device-state register pattern as UpdateLoad |
| main/memcard | `GetTitleString__17cMCOverlayManageriPUs` | 95.62% | equivalent | The settings case: retail keeps the locale object in s0 and its vtable in s1 and loads slot 4 with offset 0x24; ours swaps them and adds 0x20 first. Needed cases in the order Replay, Settings, Profile (two copies of the same body) and a 256-entry format buffer |
| main/memcard | `setTitleString__17cMCOverlayManageri` | 96.80% | equivalent | Same `getFELocale()->getStringByHash()` register pattern as GetTitleString, at both lookups; everything else matches. Tried cFELocale and cUILocaleInterface locals, a cast, and a local for the hash (much worse) |
| main/memcard | `OnHighlightNextDevice__17cMCOverlayManager` | 97.44% | equivalent | The `mMaxDevices == -1` early return: retail branches to the shared epilogue, ours restores s0 in the delay slot. Tried for(;;)/while(true), operand order of the final compare |
| main/memcard | `OnHighlightPrevDevice__17cMCOverlayManager` | 93.59% | equivalent | Loop entry: retail jumps into the loop with `s2 = 1` set in the branch delay slot; ours sets s2 before. Same attempts as OnHighlightNextDevice |
| fe/ovstatenewrecord | `func_001FD190__Fi` | 95.98% | equivalent | Same `getFELocale()->getStringByHash()` register pattern as cMCOverlayManager::GetTitleString. Tried a shared name variable, the inline getString, a local and a base-class pointer, and a result variable |
| be/beintplayer | `getPlayerName__C21cBENewPlayerInterfacei` | 94.05% | equivalent | Same `getFELocale()->getStringByHash()` register pattern as cMCOverlayManager::GetTitleString. Also tried declaring getStringByHash as a cFELocale override (no change) |
| be/belibrary | `newProfile__10cBELibraryc` | 97.18% | equivalent | The same `FELocale->getStringByHash()` register pattern as getPlayerName. Also tried: direct getStringByHash, a locale local, reference or base pointer, a name local, no player pointer, the buffer declared first |
| fe/festatebigradio | `updatePlayListCounter__19cFEStateRequestLine` | 93.32% | equivalent | Same `getFELocale()->getStringByHash()` register pattern as cMCOverlayManager::GetTitleString (the extra instruction also moves a loop nop). Tried the inline getString, a member access, cFELocale and base pointer/reference locals, non-const result, a length local |
| fe/festatebigradio | `updatePlayListCheckMarks__19cFEStateRequestLine` | 88.76% | equivalent | Same size; only the row test block differs: ours schedules `li a1,1` and the loop increment above the branch and keeps the icon in a2 (retail a3). Tried: index local, the sum written twice, reversed compare, swapped operands, continue form, a song getter, unsigned song, setVisible before reading the song (worse) |
| visualfx/transitionman | `StartTransition__14cTransitionMan20eTransitionInitiatorP14cTransitionObjT2fffbPf` | 97.34% | equivalent | The two `mScreenGrabHandle.initialized()` tests: retail loads the id from 0x6C off `this` and builds the handle's address in the first branch's delay slot; ours keeps the address in s1. Testing `~mTextureId == 0` directly reaches 98.45-98.57%, with only that delay slot still different (predicted-taken fill). Tried (about 20): both forms in all pairs, `== -1`, a handle reference, a member accessor, a bool local, an empty-then branch |
| fe/fememcard | `callbackSaveFileCorrupt__10cFEMemCard` | 95.77% | equivalent | Same `getFELocale()->getStringByHash()` register pattern as cMCOverlayManager::GetTitleString (it also shifts the sprintf argument moves). Not retried beyond the inline getString: see that entry and getPlayerName for what was tried |
| fe/festaterewards | `func_001D0BC8__25cFEStateRewardGalleryBase` | 97.32% | equivalent | Same `getStringByHash(GetHashValue32())` register pattern as cMCOverlayManager::GetTitleString, here through the engine's cUILocaleInterface: ours adds 0x20 to the vtable pointer first. Everything else matches; not retried (see that entry) |
| object/flexbridgenode | `updateIntersectInfo__15cFlexBridgeNodeR14tIntersectInfo` | 95.35% | equivalent | Same VU0 sequence; retail's frame is 0x10 smaller (it reuses the slot of the XAxis * W temporary for the arm vector and the position's slot for the velocity) and keeps the XAxis address in a register. Tried (10): an index and nodes local (needed for the load order), reusing the position or a named arm vector, uninitialised declarations, one declaration statement, const reference bindings, the whole cross term inline |
| bx/math3d | `fATan__Q22EA4Mathf` | 96.84% | equivalent | Only the x < -1 branch differs, in scheduling: retail loads the first coefficient in the bc1f delay slot, the compiled code the last one. Tried: inline Horner forms, coefficient locals per branch and at the top, all 24 declaration orders, six forms of that return |
| bx/math3d | `fASin__Q22EA4Mathf` | 96.31% | equivalent | The same delay-slot difference as fATan, in the x < -1/sqrt(2) branch: retail loads the first coefficient (D_004A3EE0) in the bc1f delay slot, ours the last. Tried: t first, an x*x local, no coefficient locals, a 1.0f local |
| render/font | `purge__5cFont` | 87.46% | equivalent | Retail tests Glyphs with a beql that loads TextureID in its delay slot and again after the delete, then stores 0x4 and 0x0 back to back; ours loads it once and puts the 0x0 store in the bltz delay slot. Tried (7): explicit null test or plain delete[], both store orders, TextureID in a local before or after the stores, getTextureID(), an early return, a graphics manager local |
| ai/rider | `EulerToQuat__6cRiderR11tQuaternionfff` | 90.07% | equivalent | Same products and sums; only the float register assignment differs. Tried (1): the PS2 grouping (cy*cx and sy*sx shared) |
| ai/rider | `rotateOrientation__6cRiderRC8t4Vectorf` | 85.39% | equivalent | Retail builds the rotation quaternion at sp+0x10 and swaps which saved register holds this/axis; the VU0 product and the call match. Tried (2): tquat local, t4Vector local cast to tquat |
| ai/rider | `putAtStartpoint__6cRideri14tPathStartType` | 84.54% | equivalent | Retail rebuilds the direction vector's address (sp+0x10) at the putAt call; ours keeps it in a saved register, which grows the frame by 0x10. Tried (2): constructor form, assignment form |
| main/sectionman | `activate__11cSectionMan13eBELocationID15eSectionManMode` | 98.23% | equivalent | Only the `sky != 49` test after setSky differs: retail does `xori v0,s6,0x31; beqz`, ours `li v0,0x31; beq` (one instruction shorter). Everything else matches with `int sky = 49; if (...)`, which may help load too. Tried: bool and int locals, inline predicates, `sky ^ 49`, `== false` forms and ternary sky declarations; separate locals get hoisted above the loop |
| main/sectionman | `load__11cSectionMan13eBELocationID15eSectionManMode` | 92.90% | equivalent | Retail keeps the sky default (0x31) and the loop constants in s5-s7 and builds the -1 compare differently; ours shifts the saved registers by one. Tried (3): mode in place or a new variable, the sky default as if or ternary |
| fe/fememcard | `checkNextAvailableDevice__10cFEMemCardP17cMCOverlayManagerib` | 68.07% | equivalent | Retail: step = movn(1, -1, previous), then the -1/1 results in branch delay slots. Tried (6): step as ternary/variable/if, combined or separate range tests, a result variable, a ternary return |
| fe/fememcard | `displayFileOK__10cFEMemCard` | 96.78% | equivalent | Only the last store differs: retail does li v1,1 and movn s2,v1,v0; GCC emits sltu s2,zero,v0. Tried (12): nested and combined ifs, bool locals for the two state tests (needed for the xori), a ternary, == true, int result, int slot return, declaration order. Another decomp matches it only by assigning from a local holding 1 |
| fe/fememcard | `callbackSaveSuccess__10cFEMemCard` | 95.60% | equivalent | Same `getFELocale()->getStringByHash()` register pattern as cMCOverlayManager::GetTitleString (both lookups). Tried: the inline getString, direct getStringByHash, a base-class pointer local and cast, locals for both strings |
| fe/fememcard | `callbackDisplayNoCards__10cFEMemCard` | 96.09% | equivalent | Same `getFELocale()->getStringByHash()` register pattern as cMCOverlayManager::GetTitleString. Tried the inline getString, a cFELocale or base-class pointer local, a base-class cast, a result local and a hash local |
| fe/festateoptions | `onWidgetEvent__23cFEStateOptionsSaveLoadP8cUIThingUi` | 98.33% | equivalent | Same `getFELocale()->getStringByHash()` register pattern as cMCOverlayManager::GetTitleString; the rest matches. Tried: the inline getString, direct getStringByHash, a locale local |
| ui/uidef | `__5cList` | 86.91% | equivalent | Store order and registers: retail stores every field off s0 with both vtable stores late; ours stores the cListNode vptr first and mEnd through its own &mEnd pointer |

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
- vector.h: operator+ now has a "memory" clobber too (cAnimModel::applyOffset reloads its matrix pointer after
  the add; all dependent units were rechecked with no lost matches).
- vector.h: the t4Vector dot product `operator*(const t4Vector&, const t4Vector&)`, added for
  cInstanceNode::getBoundBoxInfo.
- vector.h: `operator*(const t4Matrix&, const t4Vector&)` (VU0 vmulax/vmadday/vmaddaz/vmaddw into vf12), added for
  SphereTree::TransformRel.
- vector.h: `t4Vector::normalizeInPlace()` (PSP name; `operator~`, then vdiv/vmulq in place), added for
  cLookAtChaseAlgorithm::setupHalfPipeCam.
- vector.h: the cross product `operator%` (VU0 vopmula/vopmsub, w cleared with vsub.w; PSP t4vect::operator%),
  added for cRailslideMotion::setCrookedAngle (also used by cFlexBridgeNode::updateIntersectInfo). Its "memory" clobber is needed for retail's registers there.
  added for cRailslideMotion::setCrookedAngle. Its "memory" clobber is needed for retail's registers there.
- vector.h: `tquat::xform` (PSP name; rotates a vector by a quaternion, VU0 vopmula/vmaddaw), added for
  cLookAtChaseAlgorithm::updateRotation.
- vector.h: `operator!(const t4Vector&)` (PSP t4vect::operator!; VU0 vrsqrt/vmulq normalise), added for
  cRailslideMotion::getRailUpNorm.
- The constraint details (register temps, volatile or not, hard-coded $vf registers) are reconstructions
  tuned to match; the instruction sequences themselves are retail's.

## util/menu: render__13cEnumMenuItemRC5tRect

- **Best:** 78.47%, from a `while (i != NumTags)` loop that takes `&Tags[i++]` (`scripts/check_func.py util/menu render__13cEnumMenuItemRC5tRect`).
- **Differs:** retail starts with `b <test>` and a `lui` of the "-- Invalid --" string in its delay slot, so the
  loop test isn't duplicated before the loop and the string's `%hi` is hoisted out of it. The compiled
  versions copy the test to the top (`lw NumTags; beqz`) and load the string after the loop. Register
  choice inside the loop also differs (v1/a4 vs a0/a1).
- **Tried (14):** `for` with `<` and `!=`; `while`; `continue` forms; `Tags[i++]` through a pointer and a
  reference; the PSP debug shape (endless loop with `if (i == NumTags)` first, using `return` and `break`);
  a separate `invalid` string variable; break then render once.
- **Ideas:** the string may have been a file-static `const char*` or array (the PSP build loads it through a
  global pointer); try a static array, or a different `NumTags`/`Tags` access such as a local copy before
  the loop.

## util/menu: __15cExpandMenuItem and __15cExpandMenuItemiP9cMenuItem

- **Best:** 81.17% and 80.43% (69.17% and 50.43% before the vec_mark compiler patch fixed the
  `ItemRect` constructor loops). Parked after 3 attempts (fewer than the usual 10) to keep moving; the C++
  behaves the same as the original.
- **Differs:** the compiled versions keep `this + 0x18` (the embedded `ExpandMenu`) in its own saved
  register and store the `cExpandMenuItemMenu` vtable at `0x12C(s0)`; retail passes `this + 0x18` only
  in `a0` and stores the vtable at `0x144(this)`.
- **Tried:** `cExpandMenuItemMenu` with an inline empty constructor and with an implicit one (no change);
  `tRect` without a default constructor (doesn't compile: `tRect rect;` is used elsewhere).
- **Ideas:** `ItemRect` may have been a different element type, or the arrays may differ between builds;
  try `Title` set in the body instead of the initializer list; try `ExpandMenu.Item = this` placed before
  other statements; check the PSP debug versions with `psp_disasm.py "cExpandMenuItem::cExpandMenuItem(int, cMenuItem *)"`.

## input/inputparse: parseSum__15cInputMapParser

- **Best:** 97.33%. Behaves the same.
- **Differs:** only the two newParseNode() tails: retail stores through v0 and copies it to s1 (left), the
  compiled code first copies v0 to v1.
- **Tried (5):** if/else vs switch for the operator (switch is right); declaring `op` before `constant`
  (fixed the s3/s4 swap); `constant = right` before the negation; per-branch vs shared tails, and the
  order of `left = node` and `node->Child[1] = right`.
- **Also tried:** assigning straight to `left` through a `prev` copy (worse: 92%, an extra saved register).
- **parseProduct** has the same structure and the same leftover difference (97.39%).

## input/inputparse: parseTerm__15cInputMapParser

- **Best:** 97.83%. Behaves the same.
- **Found:** a `const char* name = TokenText` local, the unexpected-identifier error after an
  `if (identifier) { ... }` block, and one `node` variable for the whole function each moved it closer.
- **Differs:** at the returns that build a node, retail puts the node-type constant in v0 and copies the node
  into v0 separately; the compiled code uses v1 for the constant. One extra `nop` at the loop head.
- **Tried:** a single `return node` after the switch with `break`s (worse, 90.7%).

## util/menu: input__14cAngleMenuItem

- **Best:** 97.83%
- **Differs:** FPU register numbering from the `fMax` to the store of `*Value`.
- **Tried:** step as a statement, folded into the expression, a `range` local, a `value` local; no change.
- **Ideas:** same as cFloatMenuItem::input. cColorMenuItem::input matched once the channel value was loaded into
  a local and then added to (`value = channel; value += stick * step;`).

## fMax register order (cAngleMenuItem::input)

The g++ maximum operator (`a >? b`, which compiles to `max.s`) fixed this for cFloatMenuItem::input and
cRGBTitleMenuItem::preRender: `EA::Math::fMax`'s inline asm numbers the operands the other way round.
cAngleMenuItem::input uses `>?` too but still numbers the FPU registers of its step/clamp block differently.

## main/memcard: managerDeviceSelectUpdate__17cMCOverlayManager (92.93%)

Behaves the same. The only difference is how the five "initialising" states (0x31-0x34, 0x36) are tested:
retail does `xori v0, state, N; beqz v0` per value, ours `li v0, N; beq state, v0`.
- **Tried (6):** `==`/`||` and `!=`/`&&` chains, in a local bool and directly in the `if`; reading mState
  directly (GCC folds the four consecutive values into one range check: 72-89%); an `int` copy of the state.
  Going through the inline `GetState()` (a real PSP method) stops the range fold: 92.93%.
- **Ideas:** a different inline predicate around the chain; the states compared through another enum type.

## main/memcard: UpdateLoad__17cMCOverlayManager (96.74%)

Behaves the same (all branches, calls and states checked against the asm). Remaining differences: the two
reads of mCurrDeviceStateLast (retail `lw v0; daddu v1, v0`), which register holds callbackLoadReady, and
the `mState == Load` test (`xori`/`bnezl` in retail). Same family as managerDeviceSelectUpdate.
UpdateCheckCards (94.48%) has the same mCurrDeviceStateLast pattern; its final IsFormatted/... block
matched best with the save branch written as `if (bad)` and the load branch as `if (ok)`.
UpdateReadingCard (95.85%) too: hoisting the in-operation bool and testing `!(state & 8)` first helped.
- **Tried (3):** GetState() in the Load test (no change); the test through a local bool and unsigned state
  copies (both much worse).

## util/menu: drawBox__5cMenuRC5tRectb (99.89%)

`drawBox(rect, focused ? D_004D5380 : D_004D5390)` calls the virtual `drawBox(const tRect&, const tARGB&)`.
The only difference: retail keeps the address of the vtable slot's function pointer (`vtbl + 0x44`) across
the branch and loads it with offset 0, while ours keeps the slot start (`+ 0x40`) and loads with offset 4.
Tried: the colour in a local reference (much worse), non-const colour globals (no change).

## wscript/wscriptman: init__12cCollectPool (77%)

Sets PoolId to 0xFFFFFFFF, clears Size and NumInstIds, then fills InstIds[64] with tResourceID::Invalid(),
counting down from the last entry. Retail builds the fill value with `lui/ori` (an unsigned 0xFFFFFFFF, like
PoolId) before the loop; ours gets `addiu -1`. Tried: assigning `m_ID = 0xFFFFFFFF` directly or through a
setter (81%), and Invalid() with an initializer (77%).

## world/worldview: loadSection__10cWorldViewUif (50%)

Behaviour and instruction count match (a jump-table switch on the section state). Retail moves this into a2
and reuses a0 for section * 8, keeping &mp_SectionState and the offset in separate registers; ours keeps this
in a0. Tried an early return instead of the enclosing if (worse).

## ui/uithing: applyPivot__8cUIThingP8t3VectorRC8t3Vector (98%)

Only register numbering differs: retail keeps the pivot bits in a0 (this is dead after the load), ours in v1.
Tried the bits as int/unsigned char/char locals and reading mAttr.mPivot each time (worse); the
(pivot & 1) == 0 form is the closest.

## fe/fepopup: centerOffset__12cScreenPopup (81%)

Returns (640 - mvCurSize.x) / 2 - mvPosTitle.x unless mbCenterText, else 0. Retail branches over the
computation to a shared `return 0`; the closest so far keeps the result in a local initialised to 0. A plain
if/return was 52%.

## replay/replay: cancelMarkInstantReplay__7cReplay (97.83%)

If InstantReplayFrame is set and SSXApp's game has one player allocated, clears it (the PSP build also calls
the frame's resetInstantReplay(), empty here). Only register numbers differ: retail copies this to a3 and
keeps InstantReplayFrame in a2, ours uses a2 and v0. Tried: one combined condition, nested ifs, an early
return, the frame in a local, the AI in a local, and the PSP shape with empty resetInstantReplay() and
cAI::getNumPlayers() inlines (all 97.83%). DevvyDont matches it only with a FAKEMATCH (three identical
branches on the frame's sign).

## scripter/ssxscriptengine: GetBankNumberByDataIdentifier__16cSSXScriptEngineii (99.83%)

Returns the first bank from startBankNum on that is in use and holds dataIdentifier, or -1. Same behaviour and
instructions; only the loop's base pointer differs: retail walks a pointer to each bank's dataIdentifier field
(+0x62C, reading asyncHandle at +4 and dataBankHandle at -4), this build walks the bank start (+0x628). Tried
indexing and a pointer to the bank; the IsAvailable() test comes first in both.

## be/beintecon: getTotalMoneyEarned__C16cBEEconInterfacei13eBECharacters (98.21%), reduceMoney__16cBEEconInterfacei13eBECharactersUi (98.12%), getMoney__C16cBEEconInterfacei13eBECharacters (98.21%)

The three `profile < 2 ? profileLib[profile][character]... : 0` functions (getMoney's (int, eBECharacters) overload
was tried by a worker at 98.21% and handed back; it is still asm). Same behaviour and instruction count;
only the order and registers of the final adds differ. Declaring `profileLib[3][10]` with its size (instead of
`[][10]`) fixed the same difference in getMoney, getTotalMoneyEarned(int), getLastHub and setLastHub, but not
these two. Tried: the direct subscript (95.71% / 98.12%), `getCareer()` (98.21% / 98.12%), an if/return instead
of the ternary (67% / 71%), `mMoney -= amount` on the subscript (96.25%), and before the size was declared: a
local reference or pointer to the career (69-90%), a nested ten-character row type (88%).

## ui/uistatestack: pop__13cUIStateStacki (85%)

Walks `count` states from the top of `mStack`, setting each one's mode to 6 and mPendingDelete, and returns the
state it stops at (0 if the stack runs out). Same behaviour. Retail loads the two bit-field masks (-0x3F01,
-0x81) before the loop and exits through a `beqzl` that shares the return; this build loads them inside the loop
after the null test and returns through its own path. Tried: `break` on null (69%), the null test in the loop
condition (69%), `if (state) {...} else break;` (31%), the PSP's `if (state) {...}` without a break (70.5%), and
`return 0` / `return state` inside the loop (85%).

## ui/uistatestack: setVisibleToChain__13cUIStateStackP8cUIStatebT2 (99.71%)

Same behaviour and instruction count. The only difference: retail keeps the loop's `~8` mask for the mVisible
bit field in `$t1`, this build in `$v1` (3 rows). Tried: `while`, `for`, `do`/`while`, an early return,
`&&` on the last test, `<= 5`, an inline parent getter, `setVisible` taking `int` or `unsigned int`, and direct
bit-field stores (all 99.71%); a ternary store or a local copy of `visible` (96.2%); an `isDeleting()` getter
(87%).

## luno/lunotable: constructTable__Q24luno10cLunoTablei (93.21%)

`Data = new cLunoTableData; Data->Entries = new cLunoTableEntry[size]; Data->Modulus = size - 1; Data->RefCount = 1;`
with the inlined cLunoTableData, cLunoVar and cLunoTableEntry constructors. Same behaviour and instruction count.
Retail stores `Data` before the inlined constructor's zero stores and keeps `&Data->Entries` in a saved register
for the later store; this build keeps the new pointer itself and stores `Data` after the constructor. Tried: a
pointer to `Data->Entries` (91.9%), an initialiser-list constructor (93.2%).

## world/worldview: init__10cWorldViewP17tStreamDataHeaderP11cWorldCache (94.41%)

Sets the section, BSP node (16-byte aligned) and hull pointers after the stream data header, turns the file's
node and hull indices into pointers (-1 becomes null) and copies the root node's box into m_WorldBoundBox.
Same behaviour. Retail builds the alignment mask with lui/ori (an unsigned 0xFFFFFFF0) and allocates
registers differently throughout; with an unsigned mask (`~15u`) the mask matches but the rest drops to 91%.
Tried: `pHeader + 1` for the section start, swapping the first stores.

## scripter/scriptdbobject: AddEntity__21cScriptDatabaseObjectiP13cScriptEntity (87.25%)

Puts the entity in the first free entity record (objID, pEntity, then the entity's mDBID) and returns the
index (30 when full). Same behaviour. GCC peels the first loop iteration in both builds; retail stores
record 0's fields at fixed offsets from `this` (0x54, 0x50), this build goes through a pointer to the record.
Tried: indexing `mEntityDatabase[i]` throughout (70.8%), the record pointer taken inside the `if` (71.6%).

## scripter/scriptdbobject: GetAvailableEntities__21cScriptDatabaseObjectiPP13cScriptEntityi (88.39%)

Copies up to maxEntities entities that aren't in use and aren't reserved for another player into the output
array and returns how many. Same behaviour and structure; retail allocates the loop's registers differently
(and keeps both a record pointer and its next value). Tried: indexing `mEntityDatabase[i]` (86%), walking a
record pointer (88.4%).

## scripter/ssxscriptengine: DoSkip__8tNISList (98.43%)

Skips the playing NIS script when its entry allows it and drops the pending request or video for the next
one. Same behaviour; the only difference is the register holding the -1 written to `entry->scriptHandle`
(v1 in retail, v0 here). Tried: inverting the IsVideo branch (81.7%).

## ui/uidef: __5cList (86.91%)

Behaves the same and has the same size. cList::cList constructs mStart and mEnd (inline cListNode
constructors), stores the cList vtable (0x494C98) and calls clear(). Only the order of the stores and the
registers differ.
- **Tried (9, task 5948):** forms of the inline cListNode constructor (assignment order, chained
  assignment, initializer list, setNext/setPrev, setting the fields in the cList constructor). Rechecked
  with the current main's inline cListNode constructor: still 86.91%.

## fe/ovstates: onWidgetMenu__15cOVState_REPLAYP7cUIMenuUiUi (88.5%)

Returns 0x101 (cUIState::onWidgetMenu's value, inlined) for events 2-5 while the popup menu is up, else 0.
Retail builds the result straight in v0 (`movn v0, zero, v1`); this build keeps it in a0 and copies it to v0
at the end. Tried: a switch on cases 2-5 (compare tree), `event >= 2 && event <= 5` and `event - 2 > 3`
forms as ternaries, early returns, if/else, and with or without a `result` local (best: a local initialised
to 0 and assigned the ternary).

## visualfx/lensfx: AddHalo__10cLensFxManP11tHaloRecordi (75%)

Same behaviour. Retail forms the halo address once, then stores through two extra copies of it (`daddu a2, v1`
and `daddu a0, v1`) in the order 0x96, 0x94, 0x90 after the record pointer; this build uses one base register,
so it is 4 bytes shorter and the zero stores are ordered differently. Tried: all store orders through a pointer
or reference local (best 75%), an inline init (81%, not kept: no real name), the subscript repeated on each
line (42%), and init split into nested
clearTest/reset/setAngle inlines in several orders (36-75%).


## cLookAtChaseAlgorithm::snapCurrent (camera/race/racealgorithms, 0x00166F28)

90.08%, same behaviour. `snap(Target->getRider()->getAIIndex());`: retail keeps the vtable pointer in s1
and `this + delta` in s0, loading the function pointer with `lw 0x1C(s1)` after the rider's virtual call.
Ours adds 0x18 to the vtable pointer first (keeping the entry's address) and swaps s0/s1.
Tried: a local `cRider*`/`cBeing*`, calling through `cChaseAlgorithm*`, a pointer or reference to
`cCameraAlgorithm`, a copy of `this`, an inline accessor on cRiderCameraTarget, a static inline helper,
and a local for the index (worse, 64%: the vtable is then loaded after the call).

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

## ai/ai: purgeComputerRiders__3cAI, purgeComputerActors__3cAI, purgeMissionRiders__3cAI (87.74%)

Each loops over an array (`Computers` 0x48, `Actors` 0x5C, `MissionRiders` 0x70) and, for a non-null entry,
runs the virtual deleting destructor (flags 3) of the cRider at entry+0x18. Retail tests only the entry; the
compiler's `delete` always adds its own null check on the rider, which is the only difference (8 bytes).
Tried on purgeComputerRiders: `delete p` (87.74%), through a pointer local (87.74%), through a cBeing* local
(84%), `delete &*p` (92%, longer), an inline `delete this` member (87.74%), `p->~cRider(); operator delete(p)`
(92% on current main, longer; through a local 83%). An explicit destructor call through a reference
(`cRider& r = *p; r.~cRider();`) reaches 99.97% but passes flags 2, so it would not free the rider. The PSP
build deletes the array entry itself (cComputer has a vtable there), so the PS2 class relationship may differ.

## fe/ovstatemap: getMedalStr__15cUITemplate_MAPi (93.21%)

Same behaviour and size. Only the shared tail differs: retail keeps the locale in s0 and its vtable pointer in
s1 across GetHashValue32 and loads the slot afterwards (`lw v1, 0x24(s1)`); this build keeps &vtable[4] in a
register. Tried: the call inline in each case, through getFELocale(), a dereferenced pointer, a base-class cast,
cFELocale::getString as an inline (PSP name; const, local result, qualified, virtual), and a switch that only
picks the string or hash (worse). The switch needs `case 0: default:` first to get retail's branch tree.
## addSpaceHash__13cFlexRailNode (object/flexrailnode, 0x00348B90), 97%
Only the order of three stores differs. Retail: FlexNode (0xC of the new node), type (0x8), then Node
(0x54 of the rail, in the delay slot of the getNash call). Ours: type, Node, FlexNode. Tried: base-class
versus body assignment of type, either statement order, member initialiser, assigning the fields after
`new`, a local pointer, int/void* member types, a ctor that links itself, setter by reference.

## cInputMapParser::cInputMapParser (input/inputparse, 0x00321428)

check_func reports 98.06%, but the code is byte-identical to retail. The one difference is false symbolization: splat reads the offset 0x108EC (lui 1, then addiu 0x8EC; word 0x24A608EC) as the address D_108EC (config/undefined_syms_auto.txt), so objdiff compares a relocation with an immediate.
## InitLocale__11cLocaleFilePCcc (util/localefile)

97.5%, same behaviour. Retail loads the first chunk offset into a0 (we get v1), and then loads mNumEntries into v1 and
the second offset into a0 (we get the reverse). Tried: the offset sum in either order, array indexing, an int-typed
address, a chunk header struct, locals for the table pointer, offset or header, unsigned offsets, a while loop, a signed
loop counter and `+=` on the member.

## cQuadTree::func_002C17D0 (worldpainter/quadtree, 92.97%)

`func_002C17D0__9cQuadTree` takes a node off the quad tree's free list. Everything matches except the end of the
growth block: retail forms `nodes + m_numNodes` and the last node's address separately (280 bytes; ours is 272),
loads `m_nodes` before storing the terminator, and stores terminator, `m_freeNodes`, `m_numNodes` in that
order. Tried: every order of the three statements, a local for the old node array, a local for the new block,
`delete[]` through `char*`, and writing the terminator after the count update.

## tParticleEmitter::stepContinous (render/particle, 75.56%)

`stepContinous__16tParticleEmitterf`, same behaviour. Retail tests `NumParticles * TimeStep < EndTime` before
the loop and again at its end, with `EndTime - TimeStep` computed on both edges. Ours jumps from the top to the
single test at the bottom. Tried: `while` and `for (;;)` forms, `if` plus `do`/`while` with the comparison
written three ways in each place (up to 85.65% with different spellings, still reloading the members in the
loop), the operands swapped, an explicit float cast and a local for the new time.
## cBXString::concatInPlace (bx/bxstring, 97.77%)

`concatInPlace__9cBXStringiPCc`, same behaviour (228 bytes, retail 224). Retail reads DataLength and AllocLength
at -8 and -4 from `Str` in the test, keeps the header address for the copy branch and loads DataLength through
it there. Ours does the reverse. Tried about 55 combinations of `getData()`, a header local, `length()`,
`getAllocLength()` and `Str`-indexed header access in the test, the copy and the length update.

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

## ai/motion/handplantmotion: loseFocus__16cHandplantMotion12eMotionState (98.33%)

Same behaviour: calcExitVel(), then Velocity = ExitVel through the cRider pointer. Retail loads ExitVel into v1
and the cRider pointer into v0; ours swaps them. Tried: direct assignment, a local cRider*, a t4Vector local,
a const reference, and the PSP's inline cRider::setVelocity (kept, as the PSP writes it).

## ai/control/spincontrol: getInvertScale__C12cSpinControl (93.92%), getOffAxisScale__C12cSpinControl (98.08%)

Same behaviour: `fAbs(minradian(angle))` scaled, clamped with max.s. Only the float registers differ: retail puts
the fFloor temp of the inlined minradian in fv1 (getInvertScale) and reuses the 2/pi constant's register for the
scaled value (getOffAxisScale). Tried: kStart constants, `/ kPi` and `/ 0.5f` forms, an angle local, a CurSpin
local, a separate `scale -= 0.25f`, `1.0f < scale`. minradian (include/eamath.h) may be written differently in
retail; check again once another minradian user matches.

## cGameComm::setCommError (network/gamecomm, `setCommError__9cGameComm`): 93.98%

Same behaviour. Only the `mState < kGameComm_GameOver` part differs: retail clears the result and sets it with
`slti state, 0xF` + `movn`; GCC emits `li 1` + `slt 0xE, state` + `movn zero`. Taking a `bool&` to
`mCommErrorWasSignificant` gives the rest (retail forms the member's address before the branch). Tried: the
plain expression, `!(a && b)`, `!(state >= GameOver)`, `state <= GameActive`, `? true : false`, `!= false`,
ternaries over the whole condition, if/else forms, a local `bool` flag and an inline helper (all 79-90%, or
no better than 93.98%).
## cSectionMan::activateSection (main/sectionman, `activateSection__11cSectionMan12eBESectionID`): 98.56%

check_func reports four rows (apart from the trailing nop), but the instruction words are the same: where a
case reuses the `lui` of `mSectionMap` from a register, splat leaves the low half as the number 0x2168, while
ours is `%lo(_11cSectionMan$mSectionMap)` (0x00442168), so objdiff compares an immediate with a relocation.

## ui/uianimation: updateThing__12cUIAnimationP8cUIThingUcUs (98.71%)

Same behaviour. At the `pThing->setChannelData(...)` call retail keeps the vtable pointer in s1 across
`getAnimChanType()` and loads the function at 0x64(s1); this build adds 0x60 to s1 first and loads 0x4(s1) (one
extra instruction). Tried: a value local (98.71%), a thing reference, a cast on the type, pointer arithmetic for
the channel, an int loop counter (all 98.71%), assigning the type inside the argument (97.94%), a channel
reference or pointer (94.71%), a static inline helper (94.77%), both calls as arguments (82.77%).
## ai/control/naturalaircontrol: gainFocus__18cNaturalAirControl13eControlState (96.34%)

Same behaviour. Retail stores each prewind slider's Rate and Terminus at 0x2A8/0x2AC and 0x2B4/0x2B8 off the
cRider pointer; with the inline `cSlider::RateSlide` calls this build adds the slider offset to the pointer first
(two extra instructions). Tried: RateSlide with the rate in a local or through slider references, and the stores
in other flag orders (96.34%), RateSlide through a `cRider*` local (88.90%), direct field stores through that local
(84.5%), direct field stores on the members or through a cast (74-81%).
## cFEMemCard::callbackFileExists (fe/fememcard, `callbackFileExists__10cFEMemCard`): 89.00%

Same behaviour. At both virtual calls with `getString` in their arguments, retail keeps the vtable pointer across
the inner call (`lw vt,8(obj)` ... `lw fn,0x124(vt)`); ours keeps the slot's address (`addiu vt,0x120`; `lw fn,4(vt)`),
as in cMoveNode::onCollide. The saved registers are then assigned differently. Tried: the plain nested calls,
getStringByHash written out, SSXApp->FELocale, a card pointer or reference, a popup local, locale locals
(89.36%), message locals and hash-first locals (both much worse).
## intersect/tree: TransformRel__10SphereTreeRC8t4Matrixf

- **Best:** 99.32% (`scripts/check_func.py intersect/tree TransformRel__10SphereTreeRC8t4Matrixf`).
- **Differs:** only f0/f1 swapped after the loop: retail loads the 1.0f of the scale vector into f1 and center.x
  into f0.
- **Tried (about 20):** t4Vector constructor and a component-wise `t4Vector::scale` member (stack grows or the
  vector is read back from memory), nested blocks and local order (these fixed the stack slots), store order of
  the factor's components, `scale *= s` before and after.

## main/ssxapp: initLocale__7cSSXApp (99.85%)

Same behaviour. At the `FELocale->setLanguage(...)` call retail adds 0x1C to the vtable pointer before the options
copy and later loads 0(a4); this build adds 0x18 and loads 4(a4). Same quirk (in the other direction) as
cUIAnimation::updateThing. Tried: a base-class cast, a char cast, a reference or pointer local for the locale,
getFELocale(), a getLanguage() accessor returning char or unsigned int (all 99.85%), the interface without a
local (60.55%), copying the options into a local first (0%).

## visualfx/splashfx: render__5tDropR8t2Vector (76.47%)

Same behaviour as retail. What differs: the argument set-up for the cGraphicsMan slot 79 quad draw is scheduled
differently (retail loads D_004A5B80 after the position loads and before the stores, and multiplies by the
degrees-to-radians factor in the call delay slot), so registers shift (4 bytes shorter). Tried: fade in its
own variable or reused, rotation in a local or inline in the call, t4Vector built in a local, from a
t2Vector local or from mPosition + offset, graphics manager pointers in locals.

## cDynamicColourEmitter::update (render/particle, 0x003717C0) - 97.43%

`update__21cDynamicColourEmitterPC8t4VectorN21bf`. Same behaviour; the only difference is that retail loads
255.0f into $f1 and 0.0f into $f2, and our build uses them the other way round in all four colour clamps.

Tried: a ternary and an if-statement for the clamp, with and without a local for the scaled value (the
ternary with a local is best), `value >= 0.0f` and `0.0f <= value`, `255.0f * x` operand order, an integer
0 for the false arm, and a static inline clamp helper (worse, 80.7%).
## cChunkResolve::cChunkResolve (world/chunkresolve, 0x003AA2F0) - 87.14%

`__13cChunkResolve`. Same behaviour. Retail stores 0xFFFFFFFF to `dummy.Collide.InstanceScriptId` through the
absolute symbol (lui/ori in $v0), then -1 to `CollideModel` through $s0 with a second register, and keeps a
third -1 for `SurfaceType`. Our build stores both through $s0 in the other order or merges the constants.

Tried (about 37 variants): `tResourceID::Invalid()`, `m_ID` with a literal, an unsigned local, and tResourceID
locals (the trick from #1952 does not help here), each combined with a direct store, a store through
`m_pDummyCollideRecord`, local record pointers and an int reference for `CollideModel`. The best variant reaches
87.22% with a local record pointer, which reads worse.
## cRailslideMotion::setCrookedAngle (ai/motion/railslidemotion, 0x0013ADC0) - 98.11%

`setCrookedAngle__16cRailslideMotionRC8t4Vector`. Same behaviour. Retail builds the result of the inlined
`EA::Math::fATan2` in $f12 and clamps it from there; our build uses $f0 and copies it once.

Tried: the shared `bracket` helper (95.94%, an extra branch), a ternary, a local for the angle, a chained
assignment, the assignment inside the bracket call, a local for the first dot product. The best form writes
the clamp out by hand.

## cMultiSplineModifier::setupOverlapSystem (object/splinemodifier, 0x0035A5F8) - 97.96%

`setupOverlapSystem__20cMultiSplineModifier`. Same behaviour and size; the only difference is that retail's
`i++` is scheduled one instruction earlier in the loop.

Tried: `i++` and `++i`, the counter declared outside the loop, the bound read through the state pointer, the
extent vector built by its constructor and member by member. The node pointer local before `getNash()` and the
`const cMultiSplineModifierState*` local (retail keeps `this + 4` in a register) are both needed.

## cWipeoutControl::updateRecover (ai/control/wipeoutcontrol, 0x0012D848) - 98.99%

`updateRecover__15cWipeoutControl`. Same behaviour. For the second cRider virtual call (slot 18), whose
argument is itself a call, retail keeps the vtable pointer across `getCurrentAnimFramePercent` and loads
`0x94` from it; our build keeps the entry's address (an extra `addiu s1, s1, 0x90`). The same difference
as the racealgorithms partial.

Tried: a `cRider*` local (with and without reading RiderAnim through it), the argument in a local (much
worse, 81.6%), and `2.0f * (...)` operand order.
## cBlockMan::func_00316A48 (bx/blockman, 0x00316A48), 96.42%
`func_00316A48__9cBlockManiPC21tUnknownBlockPoolDesci`: only the free-list loop differs. Retail keeps the block
size in $t0 and copies it to $a1 as the loop's stride; ours uses $a1 directly, so it is one instruction shorter
and the following registers shift. Tried: index, pointer-stepping and inline-helper loop forms, a separate
stride local, a cached loop bound, and the order of the statements before the loop.
## intersect/bxtree: Load__12bxSphereTreePUci

- **Best:** 98.04% (`scripts/check_func.py intersect/bxtree Load__12bxSphereTreePUci`).
- **Differs:** register allocation only: retail keeps the levels/compressed-tree pointer in a1 and the 0xC stride
  in a0; ours swaps them (and v0/v1 around the final additions).
- **Tried (about 15):** levels and count locals, byte-offset and tLevel-pointer arithmetic, one running byte cursor
  (from data+0x70, or advanced through every MEM_copy).

## cLookAtChaseAlgorithm::updateRotation (camera/race/racealgorithms, 0x00165540) - 98.48%

- **Differs:** only registers in the 128-bit copies of the offset and of t4Vector::XAxis: retail holds the XAxis
  address in v1 and copies through a0 (offset) and v0 (XAxis); the compiled code uses a1, v0 and v1.
- **Tried:** XAxis as a reference, pointer or value local, declared before or after the subtraction; copy
  construction and assignment; inline helpers for the two copies (much worse); height read before the copy.
  The XAxis reference must be declared before the subtraction (otherwise its address isn't loaded early: 82%).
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
## cDeadFadeNode::render (object/instancenode, 0x00350CB8) - 85.59%

`render__13cDeadFadeNode`. Same behaviour. The same pattern as cMultiSplineModifier::render: across the inner
GetNetMatrix call retail keeps the graphics manager's vtable pointer in s1 and loads ClipBoundBox's slot from
it; ours keeps vtable+0x2E8. The load of TheGraphicsMan and the box setup are also ordered differently around
that. The box vectors must be assigned member by member (their stores then match).

Tried: constructed box locals, the vectors inline in the call, a tBoundBox local, the manager as a reference,
const pointer, early local or the global at each use, and a local for the clip result.
## cFXLoader::cFXLoader (visualfx/fxloader, __9cFXLoaderb)

99.72%. In the 81-effect loop, retail keeps effect * 4 in s2 and effect + 1 in s3; ours has them the other way
round. Same instructions otherwise. Tried: ternary or if/else for the texture ID, a reference to the table entry,
other loop counter types and increment forms, a map pointer local, a second graphics manager local, and the
global in place of the local.
## cFont::downloadTexture (render/font, 0x00391A48) - 98.90%

`downloadTexture__5cFontPC5SHAPE`. Same behaviour. The only difference: before the second MEM_fill retail
sets a0 (palette) before a1 (zero); ours sets a1 first.

Tried (about 10): the palette as char, unsigned char, unsigned int or byte-quad array, a local clear inline,
casts on both arguments, &palette[0], a palette size local, an image size local (much worse). UVScale needs
a t2Vector local assigned member by member (matches).

## cRailslideMotion::getRailUpNorm (ai/motion/railslidemotion, 0x0013BD80), 97.34%
`getRailUpNorm__16cRailslideMotionRC8t4Vector`. Same behaviour. Retail loads the address of t4Vector::ZAxis into a
register (lui/addiu, then `lqc2 0(v0)`; ours folds `%lo` into the lqc2) and loads the 0.0f of the later compare
above the vector subtract. It MATCHES when `operator-` in include/vector.h is non-volatile asm with an
offsettable first operand (`"o"(a)`), but then cWorldSphTree::IsInBoxTransformed (intersect/worldsphtree) drops to
97.74%: the non-volatile part causes that. `"o"` with volatile keeps IsInBoxTransformed matching and gets this
function to 98.47% (only the 0.0f load position and one register differ). Also tried: -fforce-addr alone, a
reference local for ZAxis, locals for the scaled vector, the difference, the dot product and the 0.0f.

## luno::cLunoTable::writeToReplayFrame (luno/lunotable, 0x002257E0) - 98.86%

- **Differs:** two callee-saved registers are swapped in the second loop: retail keeps the counter i in s5 and the
  next entry pointer in s4; the compiled code has them the other way round. Everything else matches.
- **Tried:** value as a reference or pointer local (needed to get from 88% to 98.86%), index and value locals in
  either order, for and while forms, either increment order, one shared counter, indexing Entries by i.
## object/splinemodifier: `updateOverlapSystem__20cMultiSplineModifier` (94.55%)

Behaves like retail, same size. Only the order of three instructions at the top of the loop differs (the NodeInst
load, the `i++` and the second oldBox store). Tried: Radius read before or after the oldBox copy, no radius local,
chained assignment, t4Vector constructor, a box or matrix reference, an instance local, member-wise oldBox copy,
copy assignment, ++i. The tail needed t3Vector::operator=(const t4Vector&) (the PSP calls
t3Vector::operator=(const t3vect&) there).

