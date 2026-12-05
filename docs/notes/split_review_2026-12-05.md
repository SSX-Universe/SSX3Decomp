# Split review, 2026-12-05

## Evidence used

- **PSP per-function source files.** `C:\Ghidra\agent_export\SSXOnTour_PSP\dwarf\psp_function_srcfiles.tsv` gives the
  source file of every PSP function from DWARF line info. The PSP's game code is one all-in-one object, so this
  table, not the map, is what places game functions. Library paths map onto ours: `library/cmn/` → `snd/cmn/`,
  `library/psp/` → `snd/ps2/`, `codec|std|file|system/` → `realcore/...`, and `/psp/` → `/ps2/`.
- **July 17 linkonce sections.** `readelf -S -W disc_july17/SLUS_207.72` lists every `.gnu.linkonce.t.<mangled>`
  section. A function that is linkonce there is an inline copy, so its position says nothing about which file its
  class is implemented in.

## Batch 1 (32c07d5d)

About 300 `_Unknown` functions joined the unit next to them when the PSP put them in that unit's file, or became
a new unit when the PSP file had none yet: ai/cmpturn, ai/riderpath (both July 17 files), sound/controller,
mem/memalloc, util/bxustr, util/noisefunctions, intersect/treedef, intersect/runpacki. Unnamed functions moved
only when the functions on both sides went to the same file.

## Batch 2: units that held only inline copies

Sixteen units were named after a class whose inline copies they held (`#pragma implementation` copies; July 17
has them as linkonce), while the class's real code sat elsewhere as `_Unknown` stubs. Each such unit was split
back into one-function `_Unknown/func_<addr>` units, and the real code took the name:

| Unit | Copy block (now _Unknown) | Real code |
|---|---|---|
| main/gamestate | 0x243C80 (35, all linkonce) | 0x233AA0: gotoNextState and the cGF*State methods (83) |
| main/gamerender | 0x244240 (96; cGame getters, handler and overlay inlines) | 0x229FC8: FrustumIntersector, cGame::render ... |
| be/bestaterace | 2 | 0x153088 |
| scripter/scriptobjevent | 1 | 0x2805B8 |
| sound/banksys | 2 | 0x28FD00 (ctor, dtor, Play2DCallback) |
| sound/sndplayopts | 45 (the OPTS_* inlines) | 0x2A9350 (ctor, dtor, OPTS_Radius) |
| visualfx/transitions | 2 | 0x2EB8F0 |
| intersect/aifwddiff | 1 | 0x327810 |
| intersect/nash | 7 | 0x3284B8 |
| object/animteeter, keyframeanim, animdelta, rollermodifier | 3, 7, 2, 12 | 0x3421A0, 0x351398, 0x359228, 0x35CFE8 |
| render/bezierman, render/screentint | 3, 5 | 0x374C90, 0x390EF8 |
| ui/uistate | 20 | 0x39E2A0 |

The copy blocks belong to whichever unit first emitted them (the unit before them), but the runs around them are
long and mixed, so they were left unplaced. main/gamerender's `.rodata` piece at 0x37E008 is used only by the
copy block and is now unowned.

A check of every placed unit against the PSP table found no other misnamed unit (only realexit/exit and
netconnps2/netconnpsp, which are platform file names).

## Left as they are

- Single inline copies the PSP files with their class (one or two linkonce functions): cDebugMenuScreen's dtor,
  cUIStateBuyPopup's ctor, cFEMemCard::isNext/PrevMCPressed, cFEStateAudioOptions' dtor, cObjNode's ctor,
  cMultiSplineModifier::getRootTransform, cUIAnimation's and cUIThing's ctors, cGameModeMan::cmpScores/Times/Ranks.
- Runs the PSP files under a unit that is real code somewhere else; the PS2 build splits these differently:
  - main/game: cGame::updateStreamLoading, updateUI, updateAI, preUpdateOnline (0x244A40), after the copy block.
  - wscript/wscriptfunc: checkActiveNode and the Make*Func builders (0x2FAE38, 19), near viewer/viewer. July 17
    also has wscriptprocess.cpp and object/fencenode.cpp, either of which may hold them.
  - render/graphicsman (0x3691F8, 14): July 17 has render/ps2graphicsman.cpp too.
  - fe/ovstatenewrecord's cOVState_TOPTIMES (0x1F7958), fe/ovstatehud's text-picture helpers (0x1E92A8),
    fe/ovstateautosave (0x212138), fe/fereal's cFEFlowState/cFECustom (0x1A06B0), ai/dangerman (0x1441A0),
    intersect/riderspheretree (0x329DC8), intersect/worldrider's ctor/dtor (0x32F650), render/lightman's
    ctor/dtor (0x38AE10), util/bxmemcard's cMemCard::Create/DeleteInstance (0x2C22C8), network/commchannel's
    NetFree, bx/bx's bxLogPrint, object/physicsmodifier::writeToReplayFrame.
- Library groups whose PSP file has no PS2 unit yet (snd/cmn/susercb, sbhdrsze, sstgetrp, salloc, sclcptch,
  spatkey; snd/ps2/snddrv; realcore/codec/cmn/refdecode; realcore/file/ps2/filedev). The PSP's SND is 9.06 against
  the PS2's 8.03, so these wait for a July 17 check.
