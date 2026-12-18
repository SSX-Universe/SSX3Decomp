# src/inline: out-of-line copies of header inlines

Each `.cpp` here holds only **out-of-line copies of inline functions defined in a header**, such as small
accessors (`getEngine`, `getHashName`), empty virtual defaults and inline destructors. None of these files was a
source file in the original game.

## Why these copies exist

The PS2 demo executable keeps its `.gnu.linkonce.t.<mangled name>` sections (over 2,000 of them), which suggests
the retail game was built the same way. When a source file uses an inline function and GCC can't inline it, for
example a virtual called through the vtable, a function whose address is taken, or one that is too large,
GCC emits a copy in a linkonce section. The linker keeps one copy and places it right after the code of the
first source file that emitted it. So in retail these copies sit at the tail of real source files, interleaved
with real code.

## Why they aren't in the real source files

To compare and build them now we have to emit them on purpose. The header gets `#pragma interface`, and one unit
gets `#pragma implementation "<header>"` (inside `#ifdef SKIP_ASM`, above the includes), which makes GCC 2.95
emit every inline in that header, and its vtables, into that unit. Putting the pragma into a real source file
changes what that file emits, and moving the pragma after the includes stops the copies from being emitted
at all (that cost 52 matches once). So each run of copies gets a unit of its own here instead of `_Unknown/`
(the copies have no source file to be sorted into) or the real source file.

## Naming

`inline/<header>_<address>.cpp`: the header whose inlines it emits, and the retail address where the run
starts. One header's copies can land at several places (one per source file that emitted them first), so the
address keeps the units apart. The comment at the top of each file names the unit the copies follow in retail.

## One unit per run (build time)

Every unit costs a compiler start and an object, so keep the count down: **all copies from one header that sit
next to each other in retail go in one unit**, not one file per function. If the run is broken only by unmatched
or unnamed stubs, or by a function that is really an inline of the same header, fold those into the same unit too
(an `INCLUDE_ASM` without C++ is fine there; make the inline-looking function inline in the header if no caller
`jal`s it). Only start a new unit where a real source file's code, or another header's copies, interrupt the run.
When you find a header's copies already split over several small units, merge them.

## Adding one

1. Define the function inline in its class header, with the PS2 signature (const or not exactly as the mangled
   name says).
2. Make sure the header has `#pragma interface`.
3. Give the stub's unit `#pragma implementation "<header>"` at the top, under `#ifdef SKIP_ASM` and above the
   includes, and name the unit `inline/<header>_<address>`.

A unit that also defines real (non-inline) member functions belongs to a real source file. It stays in `_Unknown/`
until it's placed and doesn't come here.

## Bodies still in their unit

The bodies normally go in the header. Some callers only match when the inline body is out of sight. These units keep the definitions separate:

- `wscriptcache_3ADC50`: `cWorld::getMissionScripts` and its siblings in world/world.cpp call the
  `cWScriptCacheEntry` getters (`jal`). With the bodies in world/wscriptcache.h, which world.cpp includes,
  GCC inlines them and 7 functions stop matching.
- `aifwddiff_340970`: `cAIFwdDiffCache::Init` only matches while the `tAIFwdDiff` constructor is out of
  sight at its `new[]`.
- The early online event copies in `event_267E18`, `event_268790` and `setupman_268658` include
  `online/eventinline.h` so the derived destructors can inline their base destructors. The row and setting
  events need the definitions before `setupman.h`. In `setupman_269008` the implicit ready and unready
  destructors call the copy of `online::Event::~Event` at 0x00267E18. Keeping the definition out of
  this unit reproduces that call. The original header boundary is unknown.
- `setupman_269008`: `cSetupMan`'s message handlers (`selectAcknowledged` .. `unreadyAcknowledged`). Tried in
  online/setupman.h under `#ifdef SKIP_ASM` (2026-12-17): online/setupman.cpp then inlines the handlers into
  `cSetupMan::update`, which drops from matching to 12.6%. (The ready and unready events' clones are in the header.)
- `ps2graphicsman_3950C0`: the `sViewportStack` assignment, the `cPS2GraphicsMan` constructor and
  `updateNetMat`. Retail calls them (`PushViewport`, `cGraphicsMan::construct`, `GetNetMatrix`), and from
  render/ps2graphicsman.h GCC inlines them there. The unit includes eamath.h before the header so that the view
  inlines (`SetView`, `RotateView`) can inline `t4Matrix::rotate`.
- `ps2lightman_394C68`: `cPS2LightMan::Init`. GCC 2.95 writes a string literal of a header inline body into the
  .rodata of every unit that includes the header, even with `#pragma interface`; with Init in render/ps2lightman.h
  the "LightInst" string grew render/ps2lightman's .rodata and the linked executable stopped matching. Watch for
  this whenever a body with a string literal moves into a header outside `#ifdef SKIP_ASM`.
- `ps2defermanager_394D50`: the `cPS2DeferManager` constructor (`cPS2GraphicsMan::Init` calls it) and `Find`.
- `festatenetbase_1DE7B0`: the `cFEStateNet` constructor. In the header it is inlined into the derived net
  screens' constructors (fe/festatenetconfig, festatenetcreate, festatenetmessenger, ...), which changes their code.
- `lobbyman_268890`: the `tNetAccount` constructor and `~BuddyMan` (callers need the call). (`~cChallenger` moved
  into online/lobbyman.h on its own on 2026-12-18 with no change; the 0.1% `LobbyMan::createLobbyApi` loss of the
  2026-12-17 try came from the setupman_269008 handlers.)
- `movieplayer_42E278`: the `RCMP::DECODER` allocation operators, `GetCodecIData`, `HasCodec`, `~RCMP_SYSTEM` and
  `AV_MS_TIMER::Update`, so that rcmpbase and the player don't inline them.
- `dangerman_1441A0`: `DeleteTrackedDangerElemRecord` and `CalcAppliedDangerLevel` (ai/dangerman's callers
  only match while they can't see them).
- `handplantmotion_141320`, `wipeoutcontrol_142228`: the constructors (`cRiderHandler`'s constructor drops from
  97.9% to 68.6% when it can inline them).

Other bodies stay in their units because they aren't the unit header's inlines:

- **Copies of another header's inline.** Retail emitted the copy in this unit's run, but this unit is the
  `#pragma implementation` of a different header, and the copy's own header is implemented elsewhere (moving
  the body there would emit it in the wrong unit): `cOVStateHUD1P`'s and `cOVStateHiScoreList`'s constructors and
  destructors, `cUIIcon::tAttrIcon` and a second copy of `cFont::textf(x, y, format, ...)` (ovstatehud_21CBA0;
  font.h's first copy is `func_001DC990` in font_1DC990), `cOVState_AUTOSAVE` and `cOVStateTrophy`
  (ovstateautosave_222218), `cUIText::tAttrText` and `cUITextScroll::tAttrTextScroll` (uilistbox_3A65A0),
  `cUIIcon::tAttrIcon` again (uiicon_3A4DF0), `cPS2TexMan::ClearActiveTextures` (ps2gridmesh_396108),
  `cTransitionMan::GetViewIndex` (splashfx_2F7F90), `cPadDevice::numActuators`/`setActuator` (padcache_327800,
  paddevice.h is implemented by input/ps2pad), `cGridMesh::SetScale` (flagnode_394B68, flagnode.h is implemented
  by flagnode_2F82E0/361750), `cRiderState`'s implicit constructor (rider_140738).
- **Unknown-owner placeholders**: `func_XXXXXXXX(char* self, ...)` getters and empty `func_XXXXXXXX()` bodies whose
  class isn't known yet (splashfx, uisound, trickboostfx, musicsys, gamestate, game_243838, ps2sonycodec, ps2gridmesh,
  uiengine_1411A8, debugfe_1DC900, festaterewards, rollermodifier, railslidemotion, speechsys, snowfall, plants,
  punchfx, fecustom, wscripttask), lobbyman's `tLobbyWordA`/`tLobbyWordB` getters (placeholder structs for two
  unknown classes), and free helpers standing in for one (uiscreen's `setUpHighlight`/`setDownHighlight`,
  particle's ring readers, radarriderinfo's `isHUDTrackerShown`). They move to their class's header once the class is named.
- **Real code**: `cOVStateHUD1P`'s render helpers (ovstatehud_21CBA0), `cGame::update*` (game_244240, the inline
  definitions of main/game.cpp), `FocusCallback::operator()` (focusbox_144368),
  `nash::CellKey::iscrossingbox` (nash_328360), `cPS2GraphicsMan::InitCharMatrices` and
  `SetBlendMatrices` (ps2graphicsman_396B40, no pragma), menu's `compareItems` (menu_2D39F8).
- **Template instantiations**: the `template class ...;` / `template ... ;` lines of memblockman_3200E8,
  ssxscriptengine_283C20, the debugfe units, bxvector and bxlist emit the copies; the template bodies are in the
  headers.

## Bodies with string literals: `<header>inline.h`

EE GCC 2.95 writes the string literals of every inline body it parses into the unit's `.rodata` (or `.sdata`),
used or not, even under `#pragma interface`. Retail's units have them only where the body is compiled, so a
literal-bearing body in a widely included header gives every includer data retail's unit doesn't have, and the
unit can't link from its C++ (docs/notes/unit_link.md, round 7). Such bodies go in a second header next to the
class header, included (under `SKIP_ASM`) only by the inline unit that emits the copies: online/eventinline.h
(the event clones, "NetEvent"/"ChatEvent"), online/setupmaninline.h, main/loadscreensinline.h,
fe/festateoptionsinline.h. This only works for bodies no other unit inlines (virtuals called through the vtable):
a body other headers' in-class inlines call must be visible before them (cOVState's constructor and its " ",
fe/ovstates.h, stays).

## Later

Once the source file that owns a run of copies is known and decompiled, the copies come from that file on their
own, and the unit here can go. When splat is removed at the end, this folder goes too.

## When the header can't take `#pragma interface`

`#pragma interface` stops every ordinary unit from emitting that header's inline copies. If a real source file
emits one of them in retail (a linkonce copy in the middle of the file, such as `RCMP::VIDEO_DRIVER`'s destructor
in movie/ps2/ps2videodriver), the pragma would lose that match. For such a header, leave the pragma out and make
the inline/ unit emit just the copy it needs by taking its address under `SKIP_ASM`, for example
`void (RCMP::AV_MS_TIMER::*UpdateCopy)() = &RCMP::AV_MS_TIMER::Update;` (inline/movieplayer_42E2F0). This emits
the function plus one small data symbol that retail doesn't have, which objdiff ignores.
