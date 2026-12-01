# Split review, 2026-12-01

How it was checked: (1) every July 17 `.cpp` path (assert strings) against our units; (2) each unit's first and last
functions against the classes of the units next to it; (3) jump tables and private rodata against the assigned
rodata ranges. Text order matches rodata order everywhere (jump tables rise monotonically), so the errors are in
where units start and end, not in function order.

## Fixed

| Change | Evidence |
|---|---|
| New ai/ridercollide (0x104E70-0x108C80): cRider::objectIntersect ... doBump, isRailLandSuccess | July 17 file; the run of collision methods after ai/rideranim was unplaced |
| New ai/riderevent (0x10E028): cRider::flagEvent*, cut from ai/computer; its jump table gets rodata 0x357AF0 | July 17 file; cRider methods inside cComputer's unit |
| New ai/aigroup (0x10F398): cAI::InitGroupAI, Refresh/UpdateGroupAI, UpdateAggression, ridersOnPath ..., cut from ai/computer | July 17 file |
| ai/rider's first nine functions (cRiderMetrix::ev*, earnName, buildTrickName ...) moved to ai/ridermetrix | they continue ridermetrix's own ev* run |
| New camera/trigger/triggeralgorithms (0x173208-0x176A68): cTriggerAlgorithm, cBoundedAlgorithm, the camera collision query and the header inline copies, cut from cameratriggervolumes; the header-only "cameratriggeractions" unit and the template instances after it absorbed | July 17 file (triggeralgorithms.cpp follows cameratriggervolumes.cpp); July 17 has cameratriggeractions only as a .h |
| ui/uipair is the cUIPair run at 0x39BAB0 (before uiscreen); the old one-function ui/uipair at 0x3A5508 (inline tAttrPair ctor) is back in _Unknown | cUIPair's vtable points into the run |
| New ui/uiprogress: cUIProgress's five functions that began ui/uiscreen | July 17 file; order uipair, uiprogress, uiscreen |
| fe/ferider's first two functions (tUnknownBoltFileManager) to fe/feboltfilemanager; fe/festaterewards' first (cKeyboardPopup::handleQuickKeyPress) to fe/fefullkeyboard; world/worldview's first (cWorldCache::activateSectionPatches) to world/worldcache | each belongs to the unit just before |
| cPositionModifier's two functions prepended to object/parentmodifier | the base class; July 17 has no positionmodifier.cpp |

## Still wrong or unsettled (worker split proposals welcome)

- **Online screens:** see online_screen_files.md (festatenetmessenger, festatenetchallenge, festatenetlobby).
- **util/bxmemcard** holds cPS2MemCard's constructor, destructor and Init, just before util/bxps2memcard. July 17
  has both files, so bxmemcard.cpp is real, but which functions it holds needs its July 17 assert traced.
- **Trigger actions:** 0x16E560-0x171D58 (cCTBoundObj* methods, then get_camaction ... get_cCTBoundObjPoint) sits
  between cameratriggerman and cameratriggervolumes, unplaced. The get_* parsers for volumes are in
  cameratriggervolumes (PSP source info), so these probably are too, or belong to cameratriggerman.
- **Rodata ranges assigned too widely: fixed 2026-12-01.** split_data.py had stretched six units' pieces from
  their first string to a vtable they reference further on, swallowing the next units' strings. Each unit's
  strings are in .text order; after the last string of a run of units comes a block of vtables (and the strings
  some of them use) in roughly *reverse* .text order (e.g. object/: cAnimDeltaNode, cAnimComboNode, cRailManNode,
  cParticleNode, cSkyBox, ... cPositionModifier). Those blocks are left unnamed (`rodata`) until we know which
  object emits them. Cuts made: crowdsys | controller | ps2soundman | - | streamsys | bankmonitor | - | speechsys
  | musicsys | worldtriggermanager | worldsound | vtables; gamemode | memcard | streampause | vtables; lobbyman |
  sharedloginman | usbkeyboard | voipman | event/channel vtables; menu | cPS2MemCard vtable onward; movenode |
  particlenode | animcombo | splinemodifier | railmodifier | vtables; lightman | - | font | vtables. util/menu
  still has single strings of ssxstatsman, consoleconfig and get_string/get_data at 0x486758-0x486798 inside its
  piece (not in .text order; unexplained).
- **July 17 files with no unit yet:** ai/cmpturn, ai/riderpath, ai/topspeed (probably inside ai/computer or
  ai/rider); be/bestate; bx/dynamicmem (our bx/dlmall holds the dlmalloc code it likely is); fe/feridermanager,
  fe/festateload, fe/festatestore, fe/hudradar, fe/ovstateeventresults, fe/ovstatepreevent (the pre-event overlays
  are in fe/ovstatenewrecord today), main/debugmenu (cDebugMenuScreen is in fe/debugfe); mem/memstd;
  object/fencenode (MakeFenceFunc is unplaced); online/commchannel, online/dsockchannel, online/setupman, and
  online/gamecomm + online/commsystem (ours are network/gamecomm, network/commsystem: July 17 had them under
  online/); path/aipath, path/trackpath (cAIPath/cTrackPath code is in path/pathsys and cRider's track-path
  functions are unplaced); render/bxps2ds, render/bxps2intc, render/ps2dmabuffer, render/ps2glow;
  sound/icepick/worldtrigger (July 17 asserts put cWorldTriggerInstance in worldtriggermanager, so maybe merged);
  sound/midisys; util/gamelink_real; util/statemachine; visualfx/ps2lensfx (cPS2LensFxMan is unplaced);
  worldpainter/worldpainterlayer. Some were probably dropped or merged before retail.

## Data sections split by unit (2026-12-01)

`.data`, `.lit4` and `.sdata` were each one asm blob. `scripts/split_data.py data|lit4|sdata --apply` now cuts
them the way `.rodata` was cut: each unit's piece runs from its lowest referenced object to the first label after
its highest one, keeping only units whose ranges are in .text order. Result: `.data` 92 pieces (76 named),
`.lit4` 309 (241 named), `.sdata` 285 (188 named); the unnamed pieces hold data that no unit references alone
(shared, or used only by asm). `.sdata` got its own segment at 0x3A1E80 (it and the tail after it used to be
inside the lit4 segment).

Unlike `.rodata`, splat has no migration for these sections, so the pieces are plain asm segments named after
their unit (`[off, data, unit]`, not `.data`): same bytes and labels in the same place, so the build stays
byte-identical. Cuts are made only at 8-byte-aligned labels: the pieces use `.align 3`, and a cut at 0x43D607
(the first attempt) lost the previous piece's last three bytes and shifted everything after it.

The "Data" bar in docs/progress.svg counts data compiled from C++ (`.data`/`.lit4`/`.sdata` subsegments of a
cpp unit), so this split doesn't move it. A unit's data moves into C++ when its piece is written as definitions
(globals, tables) and the yaml line becomes `.data`/`.sdata`; floats in `.lit4` come out of the compiled code
once every function that uses them matches.

## shape/cmn (EA shape library, 0x3B2528-0x3B4740)

Carved out of the `[0x2b21f0, asm]` segment into the known shape/cmn files. Evidence: the PSP map
(`librealshapea.a`) lists the functions of each object (creates, shpdestroy, unpackf, cluttype, locatshp,
shpdepth, shplongname, shpsize, shpsubs, shptype, shpgetoffset, shpclone, shpisclut), and the retail names
line up with them. The PS2 order is not the PSP's alphabetical one.

- `func_003B2B68` = SHAPE_destroy, `func_003B3900` = SHAPE_locatez (SHAPE_locate wraps it, as on the PSP),
  `func_003B39F8` = SHAPE_depth(int), `func_003B3D00` = SHAPE_name (PSP cAnimModel::compile calls SHAPE_name).
- `func_003B3CCC` starts on a 4-byte boundary, so it can't begin an object: it stays at the end of shpsize.
- The PSP's separate getoffset.cpp isn't in the PS2 file list, so its PS2 code (0x3B4218-0x3B4458) stays in
  shpgetoffset. `func_003B4458` (sets the allocator hooks) is shpmemalloc, whose PSP object has only data.
- shpclut and shpistexture have no PS2 code identified; they stay empty. The code before 0x3B2528 and the
  refpack code from 0x3B4740 (unpackz, REF_decode, ...) stay asm.

## camera: racealgorithms tail, the chase-algorithm files, idlechasealgo

- `func_00168298` (0x168298) calls `func_001673F8(1, 0xFFFF)`, racealgorithms' static initialisation: it is that
  unit's `_GLOBAL_$I`, which GCC emits at the very end of a unit. So racealgorithms runs to 0x1682B8, and the
  out-of-line inline copies before it (0x167DE8-0x168298: cBasicCameraAlgorithm, cSimpleCamera, cCamera and
  cRiderCameraTarget accessors, `#pragma implementation` of cameracontroller.h, camera.h and cameratarget.h)
  are racealgorithms' deferred inlines. They moved from scriptcontroller to racealgorithms.
- cLazyChaseAlgorithm (0x1682B8), cLookBackChaseAlgorithm (0x168650) and cMidRight/cMidLeftChaseAlgorithm
  (0x1689C8) are whole classes between racealgorithms and cScriptCameraController (0x168FE8). July 17 has the
  same order (ctors at 0x1709C0, 0x170E30, 0x171248, 0x1715F0, then scriptcontroller's assert at 0x1720A0).
  They became camera/race/lazychasealgo, lookbackchasealgo and midslightsidechasealgo (MidRight and MidLeft
  together: "mid slight side").
- cSplineCamAlgorithm's remaining functions (0x1613D8-0x1616A8) joined camera/cameraalgorithms, which already
  has its ctor and dtor. The whole cIdleChaseAlgorithm class (0x1616A8-0x161950, July 17 ctor at 0x162A98 just
  before racecontroller's asserts) is camera/race/idlechasealgo.

## path/aipath, path/trackpath, worldpainter/worldpainterlayer, fe/festatenetmessenger

July 17's assert paths give the file order; the retail code lines up with July 17's functions.

- path: July 17 has aipath (0x235B24) < trackpath (0x235D10) < pathsys (0x236B70). Retail `func_00269EA0` is the
  previous unit's static initialiser (end of unit), so aipath runs 0x269EC0-0x26A070: populateDataWithDefaults
  (sets 0x38/0x3C), populateData (two pathREAD_tInt32 calls; July 17's has the two asserts), getResetPos, two
  unnamed ones. trackpath runs 0x26A070-0x26A180 (basepath): populateData, getEventsInRange, isForkInPath,
  getFinishLineParam. PSP names for all but `func_0026A000`/`func_0026A068`.
- worldpainterlayer (July 17 asserts 0x28AA18-0x28AB38) comes before worldpainterman (0x28ADB0): resolve,
  getQuadTreeContents, `func_002BAFB0` and `func_002BB0E0` (0x2BAF08-0x2BB100). `operator!=(tWPNameField)` at
  0x2BB100, right before cWorldPainterMan's ctor, stays in worldpainterman: nothing decides its file.
- festatenetmessenger (July 17 assert 0x1D5444) comes before festatenetaccount (0x1D9DD0). The retail
  festatenetaccount unit started with 43 cFEStateNetMessenger functions, then cFEStateReadMessagePopup and the
  text-scroll helper `func_001A83D8`, then cFEStateNet (0x1A8500). July 17's linkonce copies of
  cFEStateReadMessagePopup's inlines sit next to cFEStateNetMessenger's (0x433DE8-0x433E48), so the popup is in
  the messenger file: festatenetmessenger is 0x1A3DC8-0x1A8500.

## ui/uiscrollbar, ui/uislider

The uiscreen unit ended with cUIScrollBar's five functions (0x39D8C0) and cUISlider's dtor (0x39DF28); the
slider's setUIData and onInput and `func_0039E130` followed as _Unknown stubs up to uisound (0x39E288). Both
files are in the known list and empty, each block is one whole class, and the order uiscreen, uiscrollbar,
uislider, uisound is the directory order. `func_0039E130` (86 instructions, float work, no calls) is placed with
the slider on position only.

## fe/ovstate* and messagecenter (2026-12-02)

July 17's assert paths and the strings each retail range shares with July 17 (scratchpad strmap/rev tools: a
retail range's unique strings are looked up in July 17 and the hits fall in one file's assert range):
- cOVState_MESSAGECENTER and cOVState_ViewPopup (0x1E3AC8-0x1E5B80) -> July 17 0x19DE80-0x19EA60, just before
  ovstateeventresults: appended to fe/messagecenter.
- cOVState_HEAT_STANDINGS, cOVState_FINAL_STANDINGS and cUnknownOVState473E00/473D28/473ED8/473C50
  (0x1E5B80-0x1E8FF0) -> July 17 ovstateeventresults (0x19EF14-0x1A4920): new unit fe/ovstateeventresults.
- cOVStateHiScoreList::onWidgetEvent and five helpers (0x1E9130-0x1E92A8): appended to ovstatehiscorelist.
- cFEStateLodge (ctor `func_001F3700`, its vtable 0x473AA8 has onCreateScreen 0x1F3790 in slot 9),
  cFEStateLodgeRiderDetail, cFEStateBuyAttrib and cFEStateCareerStats (0x1F3700-0x1F7198): July 17's file list
  has no .cpp for them, and they sit right before cOVState_ENTERLODGE, so ovstatelodge now starts at 0x1F3700.
- cOVState_BIGCHALLENGE_FAIL (0x1F76B8-0x1F7958) -> July 17 0x1B2070, after ovstatemission's asserts:
  appended to ovstatemission.
- cOVState_SAVEREPLAY's onCreateScreen (0x1FDC30) and the rest of SAVEREPLAY and cOVState_SAVEOPTIONS
  (0x1FDF00-0x1FF590) -> July 17 replay range: ovstatereplay now runs 0x1FDC30-0x1FF590.
- Left: cOVState_TOPTIMES (0x1F7958-0x1F8168; its strings hit two July 17 files), cUnknownOVState4725C8 and
  func_001FDBF0 (0x1FDB78-0x1FDC30), the text-pict helpers (0x1E92A8-0x1E9A30), cBXLoadIndicator
  (0x1F30C0-0x1F3700), and cOVStateHUD1P's methods (0x1E9A30-0x1F30C0), which July 17 puts in ovstatehud.cpp,
  while our fe/ovstatehud unit (0x21CBA0) only holds the HUD and standings screens' ctors and dtors.

## be/bestate, visualfx/ps2lensfx (2026-12-02)

- be/bestate = 0x1562B8-0x1567B8 (up to beprofilelib): cBEPostRaceState and cBEPreRaceState (getState,
  getInterface and their helpers). July 17's bestate.cpp function shares its "BEPreRace" strings with
  func_001562B8 and cBEPreRaceState::getState. The two functions before (0x1560A0, 0x1561B0: getProfileIndex /
  getCharacterID callers) stay outside.
- visualfx/ps2lensfx = 0x2EC3E0-0x2EC9D0 (up to boltonfx): cLensFxMan::construct (it news a cPS2LensFxMan with
  the "LensFX" tag, as July 17's ps2lensfx.cpp function does), cPS2LensFxMan's ctor and dtor and func_002EC478.
- Not split (thin evidence): util/statemachine, ai/topspeed, ai/riderpath, sound/icepick/worldtrigger,
  online/setupman, fe/feridermanager, object/fencenode, sound/midisys: the retail gaps between their July 17
  neighbours hold several unnamed classes with no clear first function.

## camera/race: cDEFAULT_4ChaseAlgorithm's snap and cDirectionChaseAlgorithm (2026-12-02)

`snap__24cDirectionChaseAlgorithmi` (0x1772E0) was misnamed: only cDEFAULT_4ChaseAlgorithm's vtable (0x45C9C0)
points at it, and it follows cDEFAULT_4ChaseAlgorithm::update directly. It is cDEFAULT_4ChaseAlgorithm::snap and
moved to fromfrontchasealgo; cDEFAULT_4ChaseAlgorithm derives from cLookAtChaseAlgorithm (its ctor calls that
ctor). cDirectionChaseAlgorithm's own vtable (around 0x45CB4C) names its methods: snap 0x177588,
getRaceCamFinalPhaseData 0x177558, getRestDrop 0x177548; with the ctor (0x1774C0, calls cLookAtChaseAlgorithm's)
and dtor (0x177520) they joined directionchasealgo, which now starts at update (0x177368).
