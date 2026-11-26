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
| util/menu | `render__13cEnumMenuItemRC5tRect` | 78.47% | equivalent | Loop layout: retail enters the loop through a jump to the test and hoists `%hi` of the "-- Invalid --" string above the loop |
| util/menu | `__15cExpandMenuItem` | 69.17% | equivalent | Embedded cExpandMenuItemMenu construction: extra saved register for `&ExpandMenu`; retail stores its vtable relative to `this` |
| util/menu | `__15cExpandMenuItemiP9cMenuItem` | 50.43% | equivalent | Same as above, and retail has no `ItemRect` constructor loop in this constructor while the default constructor does |
| input/inputparse | `lookupButtonName__15cInputMapParserPCc` | 95.09% | equivalent | Register numbering only (the number is in a2 in retail, a0 here) |
| input/inputparse | `lookupConfigName__15cInputMapParserPCc` | 89.99% | equivalent | Same number-parsing pattern as lookupButtonName, used twice |
| input/inputparse | `parseSum__15cInputMapParser` | 97.33% | equivalent | Copy of the new node pointer: retail builds the node in v0 and moves it to s1; the compiled code goes through v1 |
| input/inputparse | `parseProduct__15cInputMapParser` | 97.39% | equivalent | Same new-node copy difference as parseSum |
| input/inputparse | `parseBinaryFunc__15cInputMapParserQ215cInputMapParser9eNodeType` | 95.17% | equivalent | min/max results: retail branches to a shared store, the compiled code stores in each case |
| input/inputparse | `parseTerm__15cInputMapParser` | 97.83% | equivalent | Which register carries node-type constants and the return value at the node-building returns |
| util/menu | `input__14cFloatMenuItem` | 99.03% | equivalent | FPU registers only: the 50.0 and 1.0 constants (fMax operand) are numbered the other way round |
| util/menu | `input__14cAngleMenuItem` | 97.83% | equivalent | FPU register numbering in the step/clamp block; same family as cFloatMenuItem::input |
| util/menu | `preRender__17cRGBTitleMenuItem` | 93.06% | equivalent | `fMax` operand registers swapped (retail puts the constant 29.0 in the lower register); see "fMax register order" below |
| main/memcard | `managerDeviceSelectUpdate__17cMCOverlayManager` | 92.93% | equivalent | The "not initialising" test: retail compares the state with `xori`/`beqz` per value, ours with `li`/`beq` |
| main/memcard | `UpdateLoad__17cMCOverlayManager` | 96.74% | equivalent | Retail reads mCurrDeviceStateLast into v0 then copies it to v1, and tests the Load state with `xori`; ours loads into v1 and uses `li`/`beq` |
| main/memcard | `UpdateCheckCards__17cMCOverlayManager` | 94.48% | equivalent | Same device-state register pattern as UpdateLoad, plus block order in the bit tests |
| main/memcard | `UpdateReadingCard__17cMCOverlayManager` | 95.85% | equivalent | Same device-state register pattern as UpdateLoad |
| main/memcard | `GetTitleString__17cMCOverlayManageriPUs` | 95.62% | equivalent | The settings case: retail keeps the locale object in s0 and its vtable in s1 and loads slot 4 with offset 0x24; ours swaps them and adds 0x20 first. Needed cases in the order Replay, Settings, Profile (two copies of the same body) and a 256-entry format buffer |
| main/memcard | `OnHighlightNextDevice__17cMCOverlayManager` | 97.44% | equivalent | The `mMaxDevices == -1` early return: retail branches to the shared epilogue, ours restores s0 in the delay slot. Tried for(;;)/while(true), operand order of the final compare |
| main/memcard | `OnHighlightPrevDevice__17cMCOverlayManager` | 93.59% | equivalent | Loop entry: retail jumps into the loop with `s2 = 1` set in the branch delay slot; ours sets s2 before. Same attempts as OnHighlightNextDevice |
| be/beintplayer | `getPlayerName__C21cBENewPlayerInterfacei` | 94.05% | equivalent | Same `getFELocale()->getStringByHash()` register pattern as cMCOverlayManager::GetTitleString. Also tried declaring getStringByHash as a cFELocale override (no change) |
| fe/fememcard | `checkNextAvailableDevice__10cFEMemCardP17cMCOverlayManagerib` | 68.07% | equivalent | Retail: step = movn(1, -1, previous), then the -1/1 results in branch delay slots. Tried (6): step as ternary/variable/if, combined or separate range tests, a result variable, a ternary return |
| ui/uidef | `__5cList` | 86.91% | equivalent | Store order and registers: retail stores every field off s0 with both vtable stores late; ours stores the cListNode vptr first and mEnd through its own &mEnd pointer |

<!--
Template for the details section of an entry:

## <unit>: <mangled symbol>

- **Best:** 97.5% (`scripts/check_func.py <unit> <symbol>`)
- **Differs:** what the `!!` rows show, e.g. s0/s1 swapped in the loop, or two stores in the opposite order.
- **Tried:** the variations you tried and what each one changed.
- **Ideas:** anything not yet tried.
-->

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

- **Best:** 69.17% and 50.43%. Parked after 3 attempts (fewer than the usual 10) to keep moving; the C++
  behaves the same as the original.
- **Differs:** the compiled versions keep `this + 0x18` (the embedded `ExpandMenu`) in its own saved
  register and store the `cExpandMenuItemMenu` vtable at `0x12C(s0)`; retail passes `this + 0x18` only
  in `a0` and stores the vtable at `0x144(this)`. Retail's default constructor runs an empty 70-iteration
  loop (the `ItemRect[70]` elements' empty `tRect()` constructor), but the `(int, cMenuItem*)`
  constructor has no loop at all.
- **Tried:** `cExpandMenuItemMenu` with an inline empty constructor and with an implicit one (no change);
  `tRect` without a default constructor (doesn't compile: `tRect rect;` is used elsewhere).
- **Ideas:** `ItemRect` may have been a different element type, or the arrays may differ between builds;
  try `Title` set in the body instead of the initializer list; try `ExpandMenu.Item = this` placed before
  other statements; check the PSP debug versions with `psp_disasm.py "cExpandMenuItem::cExpandMenuItem(int, cMenuItem *)"`.

## input/inputparse: lookupButtonName__15cInputMapParserPCc (and lookupConfigName)

- **Best:** 95.09% (lookupConfigName: 89.99%). Behaves the same.
- **Found:** the PSP debug build shows inline `cInputMapParser::isDigit(char)` and `isAlpha(char)` helpers
  (`isAlpha` sets a local bool), and the button parse nested inside `if (isDigit(*p))` with
  `button = button * 10 - '0' + *p++`. That fixed the instruction shapes; only register numbers differ now.
- **Tried:** open-coded range checks, `(unsigned char)` casts, early returns vs nesting, arithmetic order,
  declaring `button` at function scope, splitting `*p++`.
- **Ideas:** a shared inline helper that parses the number (both functions use the same code); the
  original `isDigit` may take an `int`.

## input/inputparse: parseSum__15cInputMapParser

- **Best:** 97.33%. Behaves the same.
- **Differs:** only the two newParseNode() tails: retail stores through v0 and copies it to s1 (left), the
  compiled code first copies v0 to v1.
- **Tried (5):** if/else vs switch for the operator (switch is right); declaring `op` before `constant`
  (fixed the s3/s4 swap); `constant = right` before the negation; per-branch vs shared tails, and the
  order of `left = node` and `node->Child[1] = right`.
- **Also tried:** assigning straight to `left` through a `prev` copy (worse: 92%, an extra saved register).
- **parseProduct** has the same structure and the same leftover difference (97.39%).

## input/inputparse: parseBinaryFunc__15cInputMapParserQ215cInputMapParser9eNodeType

- **Best:** 95.17%. Behaves the same.
- **Found:** min/max are inline `min.s`/`max.s` asm (ternaries don't produce them); pow goes through an
  inline `EA::Math::fPow(x, y)` (that loads `y` before the `logf` call, as retail does); the x == 0 branch of
  `fATan2` is if/return, not a ternary.
- **Differs:** the Min and Max cases store `a->Value` themselves; retail jumps to the store shared with the
  atan2 tail.
- **Tried:** a `result` local stored once after the switch, with and without a `default` (both worse).

## input/inputparse: parseTerm__15cInputMapParser

- **Best:** 97.83%. Behaves the same.
- **Found:** a `const char* name = TokenText` local, the unexpected-identifier error after an
  `if (identifier) { ... }` block, and one `node` variable for the whole function each moved it closer.
- **Differs:** at the returns that build a node, retail puts the node-type constant in v0 and copies the node
  into v0 separately; the compiled code uses v1 for the constant. One extra `nop` at the loop head.
- **Tried:** a single `return node` after the switch with `break`s (worse, 90.7%).

## util/menu: input__14cFloatMenuItem

- **Best:** 99.03% (`scripts/check_func.py util/menu input__14cFloatMenuItem`)
- **Differs:** only which FPU registers hold the 50.0 constant, the 1/14400 literal and the 1.0 passed to
  `fMax`; every instruction is otherwise the same.
- **Tried:** accel as one expression, split into statements, fMax on a separate line, a named 1.0 variable,
  folding the accel into `step`, `stick * step` vs `step * stick` (fixed one row), and four `fMax`
  definitions in `eamath.h` (`"0"` tie, early clobber, `volatile`, in place); none moved it.
- **Ideas:** the original may have used a different helper than `EA::Math::fMax` (the PSP build computes the
  clamp as a ternary that repeats the expression, like a `MAX` macro).

## util/menu: input__14cAngleMenuItem

- **Best:** 97.83%
- **Differs:** FPU register numbering from the `fMax` to the store of `*Value`.
- **Tried:** step as a statement, folded into the expression, a `range` local, a `value` local; no change.
- **Ideas:** same as cFloatMenuItem::input. cColorMenuItem::input matched once the channel value was loaded into
  a local and then added to (`value = channel; value += stick * step;`).

## fMax register order (cFloatMenuItem::input, cAngleMenuItem::input, cRGBTitleMenuItem::preRender)

All three differ only in FPU register numbering around an `EA::Math::fMax(value, constant)`: retail
gives the constant the lower-numbered register. Things that made no difference for any of them:

- `fMax` defined with a `"0"` tie, early clobber, `volatile`, in-place output, by-reference arguments, or
  with its asm inputs listed in the other order;
- the clamp written as `if`, a ternary or a `MAX` macro (all of these are longer: only `max.s` from the
  inline asm matches the instruction count);
- statement order, temporaries, and naming the constant.

If one of them is solved, the same fix probably applies to the others.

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

## intersect/riderspheretree: __16cRiderSphereTree (0%)

Sets boundBone to -1 and sphMask to 0xFFFFFFFF. Retail starts with `li v0, 0x13; li v1, -1` (the counter of
the sphList[20] constructor loop, whose elements have an empty constructor from t4Vector) and then drops the
loop; this build keeps the whole empty loop (`bnel` back to nops), so it is 72 bytes against 40. Tried: an
empty `tSphereList()` constructor (as now), and a placement `new (sphList) tSphereListInit[20]` of a derived
type with an empty constructor (the DevvyDont structure, same result here). Same behaviour.

## replay/replay: cancelMarkInstantReplay__7cReplay (97.83%)

If InstantReplayFrame is set and SSXApp's game has one player allocated, clears it (the PSP build also calls
the frame's resetInstantReplay(), empty here). Only register numbers differ: retail copies this to a3 and
keeps InstantReplayFrame in a2, ours uses a2 and v0. Tried: one combined condition, nested ifs, an early
return, the frame in a local, the AI in a local, and the PSP shape with empty resetInstantReplay() and
cAI::getNumPlayers() inlines (all 97.83%). DevvyDont matches it only with a FAKEMATCH (three identical
branches on the frame's sign).

## ui/uilistbox: getFont__10cUIListBox (97.00%)

Returns engine->mpFontInterface->mFontEntry[mAttrListBox.mFont].mpFont, or 0 when getEngine() (screen's state's
engine) is null. Same instructions; retail holds the engine in a0 (and reloads a0 with the font interface) and the
font index in v1, ours uses v1/v0 and loads the 0xC stride constant into a0. Tried: early return, if/else,
ternary, a local font index, a local entries pointer, inline getFontInterface()/getFont() helpers on the engine and
the interface, a local result variable. cUIText::getFont (same shape, getEngine inlined) is probably the same issue.

## be/beintnewrace: getThis__19cBENewRaceInterface (93%)

The singleton accessor: `if (instance == 0) instance = new ("BENewRaceInt", 0, 0) cBENewRaceInterface; return instance;`.
Same behaviour and the same instruction count (the 93% is the gp-relative `instance` and vtable operands, which show
as unlinked data, plus one ordering difference). The ctor (bIsActive = 0 at +8, vptr D_0045AE58 at +0xC) is inlined;
retail stores those two first and the gp store of `instance` last, while this build stores `instance` first (it is
hoisted above the ctor stores). Tried: direct assignment, a local `created` pointer assigned afterwards, an explicit
empty ctor in the class, `new T()` with parentheses. The out-of-line-ctor singletons (cMCOverlayManager::getManager,
cBENewPlayerInterface::getThis) match, so this one's ctor may have been shaped differently in the original (a ctor
with a body, or members initialised in the ctor list).

## be/beintmission, be/beintcharacter, be/beintnetwork: getThis (92.5-93%)

`getThis__19cBEMissionInterface`, `getThis__21cBECharacterInterface` and `getThis__19cBENetworkInterface` are the
same singleton accessor as `getThis__19cBENewRaceInterface` above, with the same single difference: retail stores
the inlined cBEInterface constructor's fields (bIsActive, then the vtable pointer) before `instance`, this build
stores `instance` first. Same behaviour. `getThis__16cBEEconInterface` (be/beintecon) is the same again.
cBEOptionInterface::getThis matches because its body sets bIsActive and
calls revert() after storing `instance`; these have nothing after the store, so that trick doesn't apply.

## scripter/ssxscriptengine: GetBankNumberByDataIdentifier__16cSSXScriptEngineii (99.83%)

Returns the first bank from startBankNum on that is in use and holds dataIdentifier, or -1. Same behaviour and
instructions; only the loop's base pointer differs: retail walks a pointer to each bank's dataIdentifier field
(+0x62C, reading asyncHandle at +4 and dataBankHandle at -4), this build walks the bank start (+0x628). Tried
indexing and a pointer to the bank; the IsAvailable() test comes first in both.

## be/beintecon, be/beintplayer: getTotalMoneyEarned__C16cBEEconInterfacei (98.75%), getLastHub__C21cBENewPlayerInterfacei (98.67%)

`return cBELibrary::profileLib[getProfileIndex(rider)][getCharacterID(rider)].mTotalMoneyEarned;` Same behaviour
and instruction count. Retail adds the two scaled indices first and then the table address (`addu v0, v0, v1`
with v1 = profileLib); this build adds them the other way round, so the final load's base register differs.
Tried: the character call inline in the subscript (63%), a pointer to the career (90%), a pointer to the
profile's row (81%), a flattened `[0][character + profile * 10]` index (72%). isMissionCompleted, which indexes
the same table with profile 0 and a mission slot, matches. getLastHub
(`profileLib[profile][playerDB[getPlayerID(rider)].cCharacterID].locLastHub`) has the same single swapped add.
The (int, eBECharacters) overload, getTotalMoneyEarned__C16cBEEconInterfacei13eBECharacters (97.86% while profileLib
has no data symbol, 98.57% with it), is the same: retail adds table to the summed indices as `addu v1, v1, v0`.
reduceMoney__16cBEEconInterfacei13eBECharactersUi (98.12%) is the same swapped add. Tried: a reference accessor
(, 98.12%), the direct subscript or pointer expression (86%), a local reference in an
 (69%), and a nested ten-character row type (88%).

## ui/uistatestack: pop__13cUIStateStacki (85%)

Walks `count` states from the top of `mStack`, setting each one's mode to 6 and mPendingDelete, and returns the
state it stops at (0 if the stack runs out). Same behaviour. Retail loads the two bit-field masks (-0x3F01,
-0x81) before the loop and exits through a `beqzl` that shares the return; this build loads them inside the loop
after the null test and returns through its own path. Tried: `break` on null (69%), the null test in the loop
condition (69%), `if (state) {...} else break;` (31%), the PSP's `if (state) {...}` without a break (70.5%), and
`return 0` / `return state` inside the loop (85%).

## luno/lunotable: constructTable__Q24luno10cLunoTablei (93.21%)

`Data = new cLunoTableData; Data->Entries = new cLunoTableEntry[size]; Data->Modulus = size - 1; Data->RefCount = 1;`
with the inlined cLunoTableData, cLunoVar and cLunoTableEntry constructors. Same behaviour and instruction count.
Retail stores `Data` before the inlined constructor's zero stores and keeps `&Data->Entries` in a saved register
for the later store; this build keeps the new pointer itself and stores `Data` after the constructor. Tried: a
pointer to `Data->Entries` (91.9%), an initialiser-list constructor (93.2%).

## ui/uistatestack: pushCheck__13cUIStateStackP8cUIState (98%)

Closes popups on top of the stack, suspends the state under them when it can be covered, then pushes the new
state in mode 1 (disabled) or 2 (enabled). Same behaviour: the only difference is the second `getMode() < 6`
test, which retail compiles as a signed `slti` and this build as `sltiu` (the mode is a 6-bit field, so both
give the same result). Tried: `(int)getMode()` and the bit-field `mMode` directly; GCC folds all three to the
unsigned compare.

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

## scripter/ssxscriptengine: GetPlayState__8tNISList (96.42%)

Returns the NIS list's play state (0 not playing, 1 playing, 2 holding, 3 paused, 4/5 finishing with or without
a pending next script). Same behaviour and branches. The only difference is the final `pending >= 0 ? 4 : 5`:
retail loads -1 into a register and uses `slt -1, pending`, this build folds it to `slti pending, 0`, which
also shifts the register allocation. Tried: `> -1`, `-1 < pending` with a state variable.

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

## network/gamecomm: calcLatency__9cGameComm (80%)

Behaviour and size match. Retail keeps 0x114 in f0 and 0x118 in f1 and does `max.s f1, f1, f0`; with
EA::Math::fMax the two float registers come out swapped. Tried both argument orders, locals for either value,
const references and a result local (all 80%); a ternary compiles to a branch (39%).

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
