# Data ownership proposals (2026-12-11, h4)

Every unnamed `.data`, `.rodata` and `.sdata` piece in `config/ssx3_us.yaml`, and every asm-named `data`/`sdata`
piece of a real unit (named, but still a plain asm segment), with the unit proposed to own it. `_Unknown` and
`_UnknownLib` pieces, `.lit4`, `.sbss` and `.bss` are out of scope.

How the table was made: for every label in a piece (and every gp-relative address that lands in it), the
users are the units whose functions in `asm/nonmatchings` refer to it (`%hi/%lo`, `%gp_rel`, raw `N($gp)`), the
asm segments, and other data that points at it (`.word D_x`). Then:

- **sole user**: the symbol is read by exactly one real unit and no `_Unknown`/asm function;
- **shared**: read by several units (string literals of the front end's unity build, globals, vtables);
- **.text window**: a unit's data lies between the data of the units before and after it in `.text`, so a
  sole user outside the window (between the named neighbours `prev`/`next`) needs checking. Most "outside
  window" rows are tails of a unit's own piece (the piece right after it), which simply extend that piece;
- **confidence**: high = every referenced symbol has one sole user that lies in the window; medium = one
  dominant owner with shared or unreferenced symbols, or a sole user outside the window; low = by position only,
  or several owners (the piece needs a split point); `-` = only `_Unknown`/asm users, left alone.

Names: the "Names" column lists the names the piece's symbols already have in `config/symbol_addrs.txt`.
`scripts/psp_global_names.py` gives no new proposals today (984 shared functions, all agreeing names applied
already), so no PSP names are proposed beyond those; variables still named `D_` keep that name until a PSP/July 17
match or a clear purpose turns up.

## Findings worth knowing

- **Mis-split pieces.** split_data names a piece after the unit with the biggest cluster, so some named pieces
  hold another unit's data:
  - `.data` 0x00441278 is named `fe/festatenetconfig`, but every symbol in it is read only by
    `fe/festatenetchallenge` (which sits between `fe/feasyncfile` and `fe/fefullkeyboard` in `.text`): the piece
    belongs to `fe/festatenetchallenge` and starts at 0x00441268 (`kChallengeEventOptions_Default`). Its tail
    (0x00441340-0x00441390: "0LeftValue", "0RightValue", "0LeftAttribute", "0RightAttribute" char arrays) looks
    like local `char[]` initialisers, which only move with their function.
  - `.sdata` 0x004A37E0 `sound/musicsys`: starts with `sound/speechsys`'s pointer-to-member constant
    (D_004A37E0), and ends with `kpTriggerInfoFilename` (sound/icepick/worldtriggermanager) and
    `cWorldPainterMan::m_iCurrSection` (worldpainter/worldpainterman). musicsys's own run is 0x004A37E8-0x004A3858.
  - `.sdata` 0x004A5A10 `world/chunkresolve`: holds `sTextureState::s_defaultTextureState` and `gVu0Patch`
    (render/graphicsman), `gTextShadowOffset` (ui/uitext), sixteen words of `_Unknown/func_003AD290`, the HUD's
    constants (fe/ovstatehud) and `gSharedLoginConfig` (online/sharedloginman). Only D_004A5A68 is
    world/chunkresolve's. Needs re-splitting once the _Unknown functions are placed.
  - `.sdata` 0x004A3FB0 `input/ps2pad`: "PS2Pad" plus two words read only by `input/padcache`.
- **online/lobbyman's .sdata** is cut into 20 small pieces by `_Unknown/LobbyMan_invoke...` and
  `_Unknown/BuddyMan_invoke...` pieces (pointer-to-member constants of the functor template instantiations).
  All of it is lobbyman's; it moves once those instantiations join online/lobbyman.
- **Pointer-to-member constants** (`0xFFFF0000`/`0xFFFFxxxx` followed by a function address, as in
  sound/ssxSFX, sound/crowdsys, sound/midisys, sound/musicsys) are compiler-emitted for calls through a
  pointer to member; they move with the function that uses them.
- **gp-relative literal constants** in `.sdata` (`-0.0f`/`0`/`32` triples in ai/ridercontrol,
  movie/ps2/ps2videodriver, render/irradiance): float literals of functions still linked from asm.
- **The tail after `.sdata`** (0x004A5B50-0x004B4E60, 62 KB, with gStatBackup) and the big library blocks
  (EA sound library, RealCore, libc/dirtysock/Sony) are library data and stay.

## .data

| Piece (VRAM) | Bytes | Proposed owner | Confidence | Evidence | Names in symbol_addrs |
|---|---|---|---|---|---|
| 0x0043CE00 | 56 | leave (only _Unknown/asm users) | - | 1 used only by _Unknown/asm (asm@1218). libgcc crtstuff __EH_FRAME_BEGIN__ (toolchain); stays asm | - |
| 0x0043CE38 | 264 | split:  | low | 1 shared; 1 used only by _Unknown/asm (asm@30D028). holds cComputer::mCruiseLogic (pointer-to-member 0xFFFF0000,fn) at 0x43CF20, so ai/computer for that part; the 232 bytes before it are read by an asm segment (library) | _9cComputer$mCruiseLogic |
| 0x0043D788 | 368 | **ai/control/prewindcontrol** (already named) | high | sole user: ai/control/prewindcontrol 2 | kAnimPrewindTable, kAnimIntoAirTable |
| 0x00440F00 | 72 | be/belibrary | medium | sole user: be/belibrary 1; owner outside .text window. tail of be/belibrary's own block (kCharacterStartStatTable directly follows its tables): extend be/belibrary's piece | kCharacterStartStatTable |
| 0x00440F68 | 16 | shared global: owner by position (be/beintreward / fe/festatecharsetup) | low | 1 shared. kCharSelectOrder: by .text order fe/festatecharselect (just before fe/festatecharsetup) | kCharSelectOrder |
| 0x00441008 | 288 | **fe/festateruleselect** (already named) | high | sole user: fe/festateruleselect 8 | kRuleListTypes, kRuleTitleStrings, kRuleHelpStrings, kRaceRuleRows, kSlopestyleRuleRows +3 |
| 0x00441268 | 16 | shared global: owner by position (fe/feasyncfile / fe/festatenetconfig) | low | 1 shared. kChallengeEventOptions_Default: fe/festatenetchallenge (start of its block) | kChallengeEventOptions_Default |
| 0x00441278 | 280 | fe/festatenetchallenge (piece named fe/festatenetconfig) | high | sole user: fe/festatenetchallenge 10. the piece split_data named fe/festatenetconfig is read only by fe/festatenetchallenge, which lies between fe/feasyncfile and fe/fefullkeyboard in .text: rename the piece to fe/festatenetchallenge and start it at 0x441268 | kChallengeEventOptions1, kChallengeEventOptions2, kChallengeEventOptions3, kChallengeEventOptions4, kChallengeEventOptions5 +1 |
| 0x00441630 | 1224 | shared global: owner by position (fe/festaterewards / _Unknown/cFEStateLodge_onCreateScreen) | low | 1 shared. kCareerMessageCategories: message centre tables; most users are _Unknown message-centre functions (fe/messagecenter's _Unknown neighbours); leave until they are placed | kCareerMessageCategories |
| 0x00441D10 | 40 | shared global: owner by position (fe/ovstaterewardslist / _Unknown/func_00222448) | low | 1 shared. kOverlayOptionLabelNames: fe/ovstates or fe/ovstateeventresults; table of pointers into an unplaced .rodata piece | kOverlayOptionLabelNames |
| 0x00442100 | 48 | **main/ssxapp** (already named) | high | sole user: main/ssxapp 1 | kTextureBigFileNames |
| 0x00442928 | 240 | **main/loadscreens** (already named) | high | sole user: main/loadscreens 2 | kLoadScreenCharacterPictureNames, kLoadScreenLocationPictureNames |
| 0x00445E40 | 48 | wscript/wscriptfunc | medium | sole user: wscript/wscriptfunc 1; owner outside .text window. function-local static (wscript builder sTypes); moves with its function | - |
| 0x00446380 | 1520 | wscript/wscriptfunc | medium | sole user: wscript/wscriptfunc 22; owner outside .text window. function-local statics of the wscript Make*Func/Add*Func builders (22 tables); move with their functions | - |
| 0x0044AF80 | 24 | animation/rideranimbase | medium | sole user: animation/rideranimbase 1; owner outside .text window. kRiderSequencerNames: tail of animation/rideranimbase's .data; extend its piece | kRiderSequencerNames |
| 0x0044AFF0 | 144 | shared global: owner by position (object/fencenode / render/bxps2deferman) | low | 1 shared; 1 unreferenced. cTypeObjNode::ObjNodeCount: object/objnode | _12cTypeObjNode$ObjNodeCount |
| 0x0044C208 | 456 | main/sectionman | medium | sole user: main/sectionman 1; 10 unreferenced; owner outside .text window. cWorldCache::m_SectionLoadPriority (world/worldcache) followed by MPEG tables (scan, default_intra_quantizer_matrix, frame_rate_Table: the Sony/EA MPEG decoder, library); split at 0x44C214 | _11cWorldCache$m_SectionLoadPriority, scan, default_intra_quantizer_matrix, Non_Linear_quantizer_scale, frame_rate_Table |
| 0x0044C450 | 8 | shared global: owner by position (shape/cmn/shpdepth / snd/cmn/ssysinit) | low | 2 shared. SHAPE_memalloc/SHAPE_memallocalign/SHAPE_memfree function pointers: shape/cmn/shpmemalloc (the piece named snd/cmn/ssysinit starts with SHAPE_memfree, so its start moves to 0x44C45C) | SHAPE_memalloc, SHAPE_memallocalign |
| 0x0044C458 | 16 | split: snd/cmn/ssysinit, snd/cmn/ssysreal (piece named snd/cmn/ssysinit) | low | sole user: snd/cmn/ssysinit 2, snd/cmn/ssysreal 1; 1 shared. SHAPE_memfree belongs to shape/cmn/shpmemalloc; gotcaps to snd/cmn/ssysinit; D_0044C464 to snd/cmn/ssysreal | SHAPE_memfree, gotcaps |
| 0x0044C468 | 16 | split: snd/cmn/sserver, snd/cmn/smidi (piece named snd/cmn/sserver) | low | sole user: snd/cmn/sserver 3, snd/cmn/smidi 1. D_0044C474 is used by snd/cmn/smidi: split point | gMutexLockFn, gMutexUnlockFn |
| 0x0044C478 | 8 | **snd/cmn/salloc** (already named) | high | sole user: snd/cmn/salloc 1 | lasthandle |
| 0x0044C580 | 8 | snd/cmn/stpparse | high | sole user: snd/cmn/stpparse 1. snddefaultenvelope: snd/cmn/stpparse | snddefaultenvelope |
| 0x0044C588 | 8 | **snd/cmn/stagpat** (already named) | high | sole user: snd/cmn/stagpat 1 | freekey |
| 0x0044C590 | 256 | by position (snd/cmn/stagpat / snd/cmn/srandom) | low | 1 unreferenced. sndpantoazimuthtab (256 bytes, unreferenced in code): snd library; by position between stagpat and srandom | sndpantoazimuthtab |
| 0x0044C690 | 112 | **snd/cmn/srandom** (already named) | high | sole user: snd/cmn/srandom 1 | SNDIrandseedorig |
| 0x0044C700 | 17688 | split: realcore/file/ps2/filesys, snd/cmn/ssysinit | low | sole user: realcore/file/ps2/filesys 2, snd/cmn/ssysinit 1; 1 shared; 5 used only by _Unknown/asm (_UnknownLib/func_003C0C90, _UnknownLib/func_003C1B80, _UnknownLib/func_003C3500...); 9 reached only through pointers in other data; 66 unreferenced. EA sound library (snd*) and RealCore tables, most read by _UnknownLib functions; leave | snddtsbandcos, snddtsscalefactors, snddtscos4, snddtscos8, snddtscos16 +62 |
| 0x00450C18 | 32 | **realcore/file/cmn/hlafile** (already named) | medium | sole user: realcore/file/cmn/hlafile 1; 1 shared | request |
| 0x00450C38 | 8 | **realcore/file/cmn/hlsfile** (already named) | high | sole user: realcore/file/cmn/hlsfile 1 | sync_priority |
| 0x00450C40 | 56 | split: realcore/file/ps2/filesys | low | sole user: realcore/file/ps2/filesys 3; 2 shared; 1 used only by _Unknown/asm (_UnknownLib/func_003E32F8); 5 unreferenced. RealCore file system globals (currentfilesystem, hostdevice, cdoptions...): realcore/file/ps2/filesys, but several are read by _UnknownLib functions | currentfilesystem, availablefilesystems, hostreadpos, hostdevice, cdoptions +5 |
| 0x00450D78 | 48 | split: rc/sys/cmn/validadr | low | sole user: rc/sys/cmn/validadr 1; 1 shared; 1 unreferenced. timerlinerate etc.: RealCore timer; split | timerlinerate |
| 0x00450DA8 | 64 | **realcore/system/ps2/inittmr** (already named) | medium | sole user: rc/sys/ps2/inittmr 3, scripter/datamanager 1, rc/sys/cmn/abortmsg 1; 4 shared | tmrsub, TIMERhz, ticks, libticks, REALabortflag +4 |
| 0x00450DE8 | 16 | **realcore/system/cmn/timer** (already named) | high | sole user: rc/sys/cmn/timer 2 | timertimeout, timerlastelapsed |
| 0x00450DF8 | 8 | **realcore/system/ps2/threads** (already named) | high | sole user: rc/sys/ps2/threads 1 | s_Ps2MainThread |
| 0x00450E00 | 8 | **realcore/system/cmn/systask** (already named) | high | sole user: rc/sys/cmn/systask 2 | - |
| 0x00450E08 | 528 | split: rc/sys/cmn/printstr, rc/sys/cmn/abortmsg | low | sole user: rc/sys/cmn/printstr 2, rc/sys/cmn/abortmsg 2. PRINTchannellist: realcore/system/cmn/printstr; REALabortfilename: realcore/system/cmn/abortmsg | PRINTchannellist, PRINTinitialized, REALabortfilename, REALabortlinenum |
| 0x00451250 | 22192 | split: rc/sys/cmn/printstr, online/lobbyman | low | sole user: rc/sys/cmn/printstr 1, online/lobbyman 1; 100 used only by _Unknown/asm (_UnknownLib/___Q24RCMP11RCMP_SYSTEM, _UnknownLib/___Q24RCMP5CODEC, _UnknownLib/func_003B0410...); 136 reached only through pointers in other data; 63 unreferenced. libc/dirtysock/Sony data (impure_ptr, JIS tables, BuddyApi tags); library, leave | PRINTdevicelist, _BuddyApi_SlotTags, _BuddyApi_strShow, _Rpc_QueuedPacket, _CharMap0 +19 |

## .rodata

| Piece (VRAM) | Bytes | Proposed owner | Confidence | Evidence | Names in symbol_addrs |
|---|---|---|---|---|---|
| 0x00456900 | 80 | by position (- / ai/rideranim) | low | 1 reached only through pointers in other data. pointed to from the tail .sdata piece (library) | - |
| 0x00456B50 | 264 | ai/riderhandler | medium | sole user: ai/riderhandler 6; owner outside .text window | InvalidStateName |
| 0x00456CD8 | 2888 | by position (ai/ridercontrol / ai/ridermetrix) | low | 166 unreferenced. 166 unreferenced constants after ai/ridercontrol: probably float/string constants of functions still in asm; by position ai/ridercontrol or ai/ridermetrix | - |
| 0x00457EA0 | 1216 | split: ai/ai, ai/control/wipeoutcontrol, ai/motion/wipeoutmotion, ai/player | low | sole user: ai/ai 7, ai/control/wipeoutcontrol 7, ai/motion/wipeoutmotion 2, ai/player 1; 3 shared; 1 reached only through pointers in other data. vtables/typeinfo of the ai units (cAI, wipeout...) used by many units; header-emitted, owner by position | _vt$7cPlayer |
| 0x00458458 | 7024 | ai/ai | medium | sole user: ai/ai 8, ai/ridermetrix 5, ai/computer 3, ai/motion/wipeoutmotion 2; 44 shared; 6 reached only through pointers in other data. vtables of cRiderAnim, cAI, cComputer, cRiderHandler...: emitted by the unit that defines the first non-inline virtual of each class; split per class | _vt$10cRiderAnim, _vt$3cAI, _vt$9cComputer, _vt$13cRiderHandler, _vt$13cRiderHandler$13cScriptObject +48 |
| 0x0045A100 | 400 | split: be/beintplayer, be/beintnewrace | low | sole user: be/beintplayer 7, be/beintnewrace 2; 2 shared; 1 used only by _Unknown/asm (_Unknown/func_001458C8) | - |
| 0x0045A408 | 16 | be/beintbolt | medium | sole user: be/beintbolt 1; owner outside .text window | - |
| 0x0045A5E8 | 24 | by position (be/beintbolt / be/bedbbolt) | low | 1 unreferenced | - |
| 0x0045A660 | 80 | be/beintcharacter | high | sole user: be/beintcharacter 1 | - |
| 0x0045A6D8 | 208 | split: be/beintecon, be/beintbagt | low | sole user: be/beintecon 4, be/beintbagt 2; 1 unreferenced | - |
| 0x0045A7E0 | 48 | be/beintsavefile | high | sole user: be/beintsavefile 2 | - |
| 0x0045A858 | 64 | be/beintscore | high | sole user: be/beintscore 2 | - |
| 0x0045A938 | 88 | be/beintreward | medium | sole user: be/beintreward 3; owner outside .text window | - |
| 0x0045A9D0 | 384 | split: be/beintreward | low | sole user: be/beintreward 4; 1 shared; 1 unreferenced | gMedalsInfo |
| 0x0045AB90 | 1632 | split: be/beintreward, be/bedbreward, be/beintecon, be/beintscore | low | sole user: be/beintreward 3, be/bedbreward 1, be/beintecon 1, be/beintscore 1; 11 shared; 6 unreferenced | _vt$16cBEPostRaceState, _vt$12cBERaceState, _vt$15cBEPreRaceState, _vt$22cBEAggressionInterface, _vt$16cBEEconInterface +15 |
| 0x0045B220 | 1320 | camera/cameracontroller | high | sole user: camera/cameracontroller 28. camera/cameracontroller: all 28 constants; lies between camera/cameraalgolist and camera/camera in .text | - |
| 0x0045B8B0 | 664 | camera/cameraalgorithms | medium | sole user: camera/cameraalgorithms 4, camera/cameracontroller 2, camera/race/racecontroller 1; 1 shared | _vt$13cSimpleCamera, _vt$23cManualCameraController, _vt$22cChaseCameraController, _vt$17cCameraController, _vt$19cSplineCamAlgorithm +3 |
| 0x0045BCA8 | 2432 | split: camera/trigger/cameratriggeractions, camera/script/scriptcontroller, camera/cameraalgorithms, camera/trigger/cameratriggerlist | low | sole user: camera/trigger/cameratriggeractions 12, camera/script/scriptcontroller 7, camera/cameraalgorithms 3, camera/trigger/cameratriggerlist 3; 7 shared | _vt$22cEditorCameraAlgorithm, _vt$22cManualCameraAlgorithm, _vt$21cBasicCameraAlgorithm, _vt$16cCameraAlgorithm, _vt$16cCTBoundObjPoint +11 |
| 0x0045C850 | 368 | camera/script/scriptalgorithms | medium | sole user: camera/script/scriptalgorithms 2; owner outside .text window | _vt$22cScriptManualAlgorithm, _vt$16cScriptAlgorithm |
| 0x0045CDE8 | 24 | shared global: owner by position (camera/race/allspinchasealgo / fe/debugfe) | low | 1 shared | - |
| 0x0045D550 | 176 | split:  | low | 2 shared; 8 used only by _Unknown/asm (_Unknown/cScreenKeyboard) | - |
| 0x0045D698 | 40 | shared global: owner by position (fe/festatecharselect / fe/festatecharsetup) | low | 2 shared | - |
| 0x0045D920 | 608 | split: fe/festatecharsetup | low | sole user: fe/festatecharsetup 29; 3 shared | - |
| 0x0045DC60 | 16 | shared global: owner by position (fe/festateeventselect / fe/festatememcard) | low | 1 shared | - |
| 0x0045DD20 | 16 | shared global: owner by position (fe/festatelegal / fe/festateoptions) | low | 1 shared | - |
| 0x0045E0C0 | 400 | split: fe/festateoptions | low | sole user: fe/festateoptions 19; 3 shared | - |
| 0x0045F7E0 | 672 | shared global: owner by position (fe/festateriderbio / fe/festateruleselect) | low | 1 shared; 29 unreferenced | - |
| 0x0045FFF8 | 56 | split: inline/fepopupmultiplayermode_1E02D0 | low | sole user: inline/fepopupmultiplayermode_1E02D0 2; 1 shared | - |
| 0x00460178 | 120 | shared global: owner by position (fe/festatebonusmaterial / fe/fe) | low | 1 shared; 3 unreferenced | - |
| 0x00460210 | 480 | by position (fe/fe / fe/felocale) | low | 20 unreferenced | - |
| 0x00460790 | 24 | shared global: owner by position (fe/festatebigradio / fe/festatecharequip) | low | 1 shared | - |
| 0x00460B68 | 1808 | split: fe/fereal | low | sole user: fe/fereal 40; 6 shared; 1 unreferenced | - |
| 0x004613D8 | 64 | by position (fe/festatempcircuit / fe/feasyncfile) | low | 3 unreferenced | - |
| 0x00461A70 | 32 | shared global: owner by position (fe/festatenetmessenger / fe/festatenetaccount) | low | 1 shared | - |
| 0x004661B8 | 464 | split: fe/fepopup | low | sole user: fe/fepopup 16; 6 shared | - |
| 0x00467738 | 64 | fe/festaterewards | medium | sole user: fe/festaterewards 4; owner outside .text window | - |
| 0x00467A70 | 888 | leave (only _Unknown/asm users) | - | 17 used only by _Unknown/asm (_Unknown/func_001DAAC8, _Unknown/func_001DABD0, _Unknown/func_001DACB8...); 14 reached only through pointers in other data | - |
| 0x00467E18 | 24648 | split: fe/festatenetmainmenu, fe/festatecharsetup, fe/debugfe, path/patheditmenu | low | sole user: fe/festatenetmainmenu 4, fe/festatecharsetup 4, fe/debugfe 4, path/patheditmenu 3; 85 shared; 12 used only by _Unknown/asm (_Unknown/func_001DAAC8, _Unknown/func_001DABD0, _Unknown/func_001DACB8...) | _vt$24cFEStateReadMessagePopup, _vt$20cFEStateNetMessenger, _vt$15cFEStateRelogin, _vt$15cFEStateNetNews, _vt$13cFEStateStats +84 |
| 0x0046E340 | 32 | shared global: owner by position (fe/messagecenter / fe/ovstateeventresults) | low | 1 shared | - |
| 0x0046EA50 | 880 | split: fe/ovstatehud | low | sole user: fe/ovstatehud 2; 23 used only by _Unknown/asm (_Unknown/cBXLoadIndicator, _Unknown/cOVStateHUD1P); 1 unreferenced | - |
| 0x0046F510 | 800 | fe/ovstatenewrecord | medium | sole user: fe/ovstatenewrecord 9, fe/ovstates 5; 2 shared; 24 unreferenced | - |
| 0x00470198 | 800 | fe/ovstaterewardslist | medium | sole user: fe/ovstaterewardslist 10; 30 unreferenced; owner outside .text window | - |
| 0x00471968 | 136 | by position (fe/ovstatemap / fe/ovstates) | low | 7 reached only through pointers in other data | - |
| 0x00471CE8 | 104 | leave (only _Unknown/asm users) | - | 6 used only by _Unknown/asm (_Unknown/cOVState_ONLINE_CHAT) | - |
| 0x00471E28 | 11824 | split: fe/ovstates, fe/ovstateautosave, inline/ovstaterewardslist_222100, inline/cOVTemplate_PauseMenu_2214F8 | low | sole user: fe/ovstates 7, fe/ovstateautosave 1, inline/ovstaterewardslist_222100 1, inline/cOVTemplate_PauseMenu_2214F8 1; 39 shared; 8 used only by _Unknown/asm (_Unknown/cHUDRiderPart, _Unknown/cOVState_AUTOSAVE); 1 unreferenced | _vt$17cOVState_AUTOSAVE, _vt$20cOVState_SAVEOPTIONS, _vt$19cOVState_SAVEREPLAY, _vt$16cOVState_PROFILE, _vt$12cOVState_MAP +14 |
| 0x00474E08 | 12584 | split:  | low | 1 shared; 320 used only by _Unknown/asm (_Unknown/cOVStateHUD1P, _Unknown/func_002127E8) | _vt$8cOVState |
| 0x00478078 | 5896 | split: fe/ovstatepause, fe/ovstatelodge, fe/ovstatemap | low | sole user: fe/ovstatepause 6, fe/ovstatelodge 4, fe/ovstatemap 3; 1 used only by _Unknown/asm (_Unknown/cOVStateHUD1P) | kPeakRaceLocations, kPeakFreestyleLocations, kPeakFreerideLocations |
| 0x0047B8C8 | 1864 | split: inline/loadscreens_245228, main/loadscreens | low | sole user: inline/loadscreens_245228 68, main/loadscreens 20; 1 shared | - |
| 0x0047C538 | 2768 | split: main/gamemode, main/loadscreens, main/memcard | low | sole user: main/gamemode 9, main/loadscreens 1, main/memcard 1; 8 shared | _vt$19cFELoadStateInLodge, _vt$12cFELoadState, _vt$16cFELoadHintState, _vt$21cGameLoadStateConquer, _vt$22cGameLoadStateOutLodge +12 |
| 0x0047D008 | 104 | inline/game_244240 | medium | sole user: inline/game_244240 1; owner outside .text window. inline/game_244240's one constant | - |
| 0x0047D070 | 1960 | split: main/gamestate, main/game, main/streampause, main/loadscreens | low | sole user: main/gamestate 5, main/game 2, main/streampause 1, main/loadscreens 1; 14 shared | _vt$21cVisualEffectsObjNode, _vt$5cGame, _vt$19cGFReplayStartState, _vt$14cGFPodiumState, _vt$17cGFPostEventState +17 |
| 0x0047D860 | 920 | inline/loadscreens_245228 | medium | sole user: main/loadscreens 4, inline/loadscreens_245228 4, main/ssxapp 1; 2 shared; 1 unreferenced | _vt$16cPreFELoadScreen, _vt$18cPreGameLoadScreen, _vt$11cFadeScreen, _vt$7cSSXApp, _vt$28cFEStateProgressiveVerifyPS2 |
| 0x00480378 | 152 | split: online/dnasman | low | sole user: online/dnasman 2; 2 used only by _Unknown/asm (_Unknown/func_00256088, _Unknown/func_00256188) | - |
| 0x00480448 | 456 | split: network/gamecomm, network/dsockchannel | low | sole user: network/gamecomm 9, network/dsockchannel 2; 4 shared; 1 used only by _Unknown/asm (_Unknown/RpcAlloc) | - |
| 0x004810B0 | 784 | split: online/lobbyman, network/dsockchannel, network/commchannel, network/commsystem | low | sole user: online/lobbyman 6, network/dsockchannel 1, network/commchannel 1, network/commsystem 1; 14 shared; 1 unreferenced | _vt$12cGameConnMan, _vt$8cConnMan, _vt$11cChallenger, _vt$Q26online21tUnknownUserInfoEvent, _vt$25tUnknownSetupSettingEvent +3 |
| 0x004813C0 | 120 | leave (only _Unknown/asm users) | - | 2 used only by _Unknown/asm (_Unknown/cSetupMan, _Unknown/tUnknownSetupReadyEvent) | _vt$25tUnknownSetupUnreadyEvent, _vt$23tUnknownSetupReadyEvent |
| 0x00481850 | 160 | split: replay/frame | low | sole user: replay/frame 1; 1 shared | _vt$12cReplayFrame, _vt$15cReplayFramePtr |
| 0x00481A80 | 1184 | split: scripter/ssxscriptengine, scripter/scanimmgr, scripter/datamanager | low | sole user: scripter/ssxscriptengine 16, scripter/scanimmgr 3, scripter/datamanager 1; 1 shared; 2 unreferenced | kCharacterMappingTable |
| 0x00481F48 | 280 | scripter/bxscriptengine | medium | sole user: scripter/bxscriptengine 4, scripter/scsndmgr 1, scripter/videngine 1; 2 shared | _vt$15cScriptObjRider, _vt$15cScriptObjRider$13cScriptObject |
| 0x004820B8 | 864 | split: scripter/ssxscriptengine, scripter/scriptobjcam, scripter/videngine, scripter/scsndmgr | low | sole user: scripter/ssxscriptengine 5, scripter/scriptobjcam 1, scripter/videngine 1, scripter/scsndmgr 1; 6 shared | _vt$16cScriptObjCamera, _vt$10cVidEngine, _vt$23cScriptSoundBankManager, _vt$19cScriptEntityCamera |
| 0x00482450 | 264 | split: scripter/bxscriptengine, scripter/ssxscriptengine, scripter/scriptdbobject | low | sole user: scripter/bxscriptengine 2, scripter/ssxscriptengine 1, scripter/scriptdbobject 1 | _vt$15cBXScriptEngine$10cInSeqComm, _vt$15cBXScriptEngine, _vt$21cScriptDatabaseObject |
| 0x004825A0 | 1000 | split: sound/ssxAudio, scripter/ssxscriptengine, scripter/datamanager, scripter/scanimmgr | low | sole user: sound/ssxAudio 10, scripter/ssxscriptengine 2, scripter/datamanager 1, scripter/scanimmgr 1; 2 shared; 1 used only by _Unknown/asm (_Unknown/func_00283E60); 6 reached only through pointers in other data | _vt$12cDataManager, _vt$22cScriptAnimBankManager, kRoleToFilterEnumMappingTable |
| 0x00482DF8 | 104 | leave (only _Unknown/asm users) | - | 4 used only by _Unknown/asm (_Unknown/cSSXAudio_29ED18) | - |
| 0x00483178 | 160 | sound/sndplayopts | high | sole user: sound/sndplayopts 10 | - |
| 0x00483288 | 40 | leave (only _Unknown/asm users) | - | 1 used only by _Unknown/asm (_Unknown/func_002ADFC8) | - |
| 0x004835F8 | 632 | split: sound/ssxAudio, sound/controller, sound/crowdsys, sound/ps2soundman | low | sole user: sound/ssxAudio 6, sound/controller 3, sound/crowdsys 2, sound/ps2soundman 1; 1 shared | _vt$16cPS2SoundManager, _vt$9cSSXAudio$12cBankMonitor, _vt$9cSSXAudio$9cMusicSys, _vt$9cSSXAudio, _vt$9cSSXAudio$10cSpeechSys +8 |
| 0x00483870 | 824 | split: sound/musicsys, sound/speechsys, sound/streamsys, sound/midisys | low | sole user: sound/musicsys 3, sound/speechsys 2, sound/streamsys 2, sound/midisys 2; 4 shared | _vt$10cSpeechSys, _vt$9cMusicSys, _vt$9cMusicSys$9cSoundSys, _vt$9cMusicSys$12cBankManager, _vt$18cSongConfiguration +6 |
| 0x00483BE0 | 32 | sound/sndplayopts | medium | sole user: sound/sndplayopts 1; owner outside .text window | - |
| 0x00485FF0 | 1296 | split: util/bxps2memcard | low | sole user: util/bxps2memcard 9; 4 used only by _Unknown/asm (_Unknown/cMemCard_CreateInstance, _Unknown/func_002C28C0, _Unknown/func_002C29D0...); 1 unreferenced | - |
| 0x00486580 | 72 | util/consoleconfig | medium | sole user: util/consoleconfig 1; 1 unreferenced; owner outside .text window | - |
| 0x00486F78 | 1288 | split: util/bxps2memcard, util/bxmemcard, util/menu | low | sole user: util/bxps2memcard 2, util/bxmemcard 1, util/menu 1; 1 shared | _vt$11cPS2MemCard, _vt$8cMemCard |
| 0x00487480 | 184 | split: visualfx/angerfx | low | sole user: visualfx/angerfx 1; 1 used only by _Unknown/asm (_Unknown/func_002D3FD8, _Unknown/func_002D4030) | _vt$14cOpaqueVirtual |
| 0x00487608 | 784 | by position (visualfx/crowdrender2d / visualfx/fxloader) | low | 1 reached only through pointers in other data | - |
| 0x00487998 | 1896 | split: visualfx/dynamicsprayfx, visualfx/attachedemitterfx, visualfx/worldlightman, visualfx/boardtrailfx | low | sole user: visualfx/dynamicsprayfx 3, visualfx/attachedemitterfx 3, visualfx/worldlightman 3, visualfx/boardtrailfx 2; 23 shared; 23 used only by _Unknown/asm (_Unknown/cPS2VisualEffectsMan, _Unknown/cVisualEffectsMan_construct) | _vt$20cPS2VisualEffectsMan, _vt$22cPS2AIVisualEffectsMan, _vt$19cAIVisualEffectsMan, _vt$17cVisualEffectsMan, _vt$6cFlags +15 |
| 0x004881D0 | 2536 | split: visualfx/attachedemitterfx, visualfx/dynamicsprayfx, visualfx/trickboostfx, visualfx/speedboostfx | low | sole user: visualfx/attachedemitterfx 2, visualfx/dynamicsprayfx 2, visualfx/trickboostfx 2, visualfx/speedboostfx 2; 3 shared; 2 used only by _Unknown/asm (_Unknown/cPS2VisualEffectsMan) | _vt$18cAttachedEmitterFX, _vt$23cAttachedDynamicEmitter, _vt$14cSplashManager, _vt$14cSplashToggles, _vt$18cPS2FogParticleMan +5 |
| 0x00488CB0 | 2664 | split: wscript/wscriptfunc, visualfx/angerfx, visualfx/boardsparkfx, visualfx/boardwakefx | low | sole user: wscript/wscriptfunc 15, visualfx/angerfx 6, visualfx/boardsparkfx 2, visualfx/boardwakefx 2; 1 shared | gFXShape, _vt$9cFXLoader |
| 0x00489850 | 480 | split: wscript/wscriptman, wscript/wscriptprocess, wscript/wscripttask | low | sole user: wscript/wscriptman 8, wscript/wscriptprocess 3, wscript/wscripttask 1; 1 reached only through pointers in other data | - |
| 0x00489AE0 | 400 | split: wscript/wscriptprocess, wscript/wscriptman | low | sole user: wscript/wscriptprocess 1, wscript/wscriptman 1; 1 shared | _vt$12cWScriptTask, _vt$15cWScriptProcess, _vt$11cWScriptMan |
| 0x0048A4F0 | 64 | by position (animation/rideranimbase / animation/dcmpmain) | low | 4 reached only through pointers in other data | - |
| 0x0048A5E0 | 10720 | animation/gameanimmap | medium | sole user: animation/gameanimmap 1; owner outside .text window. 10,720 bytes ending at animation/gameanimmap's piece: the game animation name strings that gD_0048CFC0's table points at; extend animation/gameanimmap | - |
| 0x0048D7D8 | 104 | animation/rideranimbase | medium | sole user: animation/rideranimbase 2; owner outside .text window | _vt$14cRiderAnimBase, kSequencerPriority |
| 0x0048D850 | 440 | split: bx/bxstring | low | sole user: bx/bxstring 3; 4 used only by _Unknown/asm (_Unknown/func_00319660, _Unknown/tUnknownIopLoader) | - |
| 0x0048DA88 | 112 | leave (only _Unknown/asm users) | - | 7 used only by _Unknown/asm (_Unknown/main, _Unknown/systemInit) | - |
| 0x0048DB68 | 408 | split: bx/appman, bx/bxutil, bx/bxstring | low | sole user: bx/appman 1, bx/bxutil 1, bx/bxstring 1; 1 shared; 1 used only by _Unknown/asm (_Unknown/main) | _vt$16cPS2ExecutionMan, _vt$7cAppMan, _vt$13cExecutionMan, InitSeed |
| 0x0048E4F8 | 16 | shared global: owner by position (input/ps2pad / intersect/aifwddiff) | low | 1 shared | - |
| 0x0048E650 | 248 | split: intersect/worldsphere, intersect/worldline | low | sole user: intersect/worldsphere 1, intersect/worldline 1; 1 shared | _vt$10cWorldLine |
| 0x0048E758 | 16 | shared global: owner by position (object/debouncenode / object/crowdman3d) | low | 1 shared | - |
| 0x0048E850 | 16 | object/flagnode | high | sole user: object/flagnode 1 | - |
| 0x0048E880 | 16 | object/floatingnode | medium | sole user: object/floatingnode 1; owner outside .text window | - |
| 0x0048E8D0 | 248 | shared global: owner by position (object/instancenode / object/spring) | low | 13 shared | - |
| 0x0048EA70 | 1552 | split: object/animcombo, object/railmannode, object/skybox | low | sole user: object/animcombo 1, object/railmannode 1, object/skybox 1; 2 shared | _vt$14cAnimDeltaNode, _vt$14cAnimComboNode, _vt$12cRailManNode, _vt$13cParticleNode, _vt$7cSkyBox |
| 0x0048F168 | 1392 | split: object/parentmodifier, object/splinemodifier, object/movenode | low | sole user: object/parentmodifier 3, object/splinemodifier 2, object/movenode 1 | _vt$20cMultiSplineModifier, _vt$15cSplineModifier, _vt$15cMagnetModifier, _vt$15cParentModifier, _vt$17cPositionModifier |
| 0x0048F6D8 | 10456 | split: object/effectmodifier, object/flagnode, object/flexrailnode, object/instancenode | low | sole user: object/effectmodifier 5, object/flagnode 3, object/flexrailnode 3, object/instancenode 2; 16 shared | _vt$13cMeshAnimNode, _vt$13cFloatingNode, _vt$10cFenceNode, _vt$12cFlagManager, _vt$8cFlagSet +34 |
| 0x00492040 | 40 | render/bxps2deferman | high | sole user: render/bxps2deferman 1 | - |
| 0x00492638 | 240 | split: render/particle, render/dmautil, render/graphicsman | low | sole user: render/particle 3, render/dmautil 3, render/graphicsman 1; 1 unreferenced | - |
| 0x00492878 | 1520 | split: render/ps2graphicsman, render/irradiance | low | sole user: render/ps2graphicsman 12, render/irradiance 2; 1 used only by _Unknown/asm (_Unknown/func_00375A08) | - |
| 0x00492EA0 | 16 | leave (only _Unknown/asm users) | - | 1 used only by _Unknown/asm (_Unknown/cBezierMan_construct) | - |
| 0x00492F60 | 1912 | split: render/particle, render/tube, render/detailSystem, render/ps2graphicsman | low | sole user: render/particle 3, render/tube 2, render/detailSystem 1, render/ps2graphicsman 1; 1 shared; 6 used only by _Unknown/asm (_Unknown/cPS2GraphicsMan_395288, _Unknown/cPS2VisualEffectsMan, _Unknown/func_00392E98) | _vt$11cScreenTint, _vt$18cVisualEffectsTest, _vt$13cDetailSystem, _vt$10cPathArrow, _vt$11cSimpleTube +8 |
| 0x004936D8 | 1624 | split: render/bezierman, render/graphicsman | low | sole user: render/bezierman 1, render/graphicsman 1; 1 shared; 2 used only by _Unknown/asm (_Unknown/cLightMan_ctor, _Unknown/cPS2BezierMan_ctor, _Unknown/func_0038AE28...) | _vt$9cLightMan, _vt$13cPS2BezierMan, _vt$10cBezierMan, _vt$11cGarbageMan, _vt$12cGraphicsMan |
| 0x00493D50 | 16 | by position (inline/graphicsman_393FB8 / ui/uianimation) | low | 1 unreferenced | - |
| 0x00493E00 | 448 | ui/uiscreen | high | sole user: ui/uiscreen 12. ui/uiscreen: all 12 constants | - |
| 0x00494078 | 16 | shared global: owner by position (ui/uithing / ui/uitext) | low | 1 shared | - |
| 0x004941B8 | 2976 | split: ui/uigroup, ui/uiscreen, world/worldcache | low | sole user: ui/uigroup 2, ui/uiscreen 1, world/worldcache 1; 18 shared | _vt$9cUIVector, _vt$13cUITextScroll, _vt$9cUISlider, _vt$11cUIProgress, _vt$12cUIScrollBar +14 |
| 0x00494DC0 | 40 | world/worldcache | medium | sole user: world/worldcache 2; owner outside .text window | - |
| 0x00494E88 | 104 | world/worldcache | medium | sole user: world/worldcache 3; owner outside .text window | - |
| 0x00494F50 | 32 | by position (world/worldview / world/chunkresolve) | low | 1 unreferenced | - |
| 0x00495150 | 1376 | split:  | low | 1 shared; 17 used only by _Unknown/asm (_UnknownLib/GetFirstFrame, _UnknownLib/PS2_SONY_CODEC_INTERNAL_CreateFrame, _UnknownLib/PS2_SONY_CODEC_INTERNAL___nw_0042E1C0...); 19 reached only through pointers in other data; 16 unreferenced | _vt$13cChunkResolve |
| 0x00495828 | 920 | leave (only _Unknown/asm users) | - | 16 used only by _Unknown/asm (_UnknownLib/func_003C1B80, _UnknownLib/func_003C54C0, _UnknownLib/func_003C5538...); 1 reached only through pointers in other data; 13 unreferenced | - |
| 0x00495D20 | 8 | by position (realcore/std/cmn/strconv / realcore/file/ps2/filesys) | low | 1 reached only through pointers in other data | - |
| 0x00495DC8 | 88 | realcore/system/ps2/threads | medium | sole user: rc/sys/ps2/threads 1; 2 reached only through pointers in other data; 3 unreferenced; owner outside .text window | - |
| 0x00495E58 | 144 | by position (rc/sys/ps2/threads / rc/sys/cmn/abortmsg) | low | 16 reached only through pointers in other data | - |
| 0x00495F18 | 168 | by position (rc/sys/cmn/abortmsg / dirtysock/tags) | low | 2 reached only through pointers in other data; 7 unreferenced | - |
| 0x00496A58 | 17960 | split:  | low | 1 shared; 208 used only by _Unknown/asm (asm@2FF678, asm@300390, asm@303708...); 12 reached only through pointers in other data; 111 unreferenced | _ChecksumCRC32_Type, halF, ln2HI, ln2LO, __infinity +6 |

## .sdata

| Piece (VRAM) | Bytes | Proposed owner | Confidence | Evidence | Names in symbol_addrs |
|---|---|---|---|---|---|
| 0x004A0E80 | 16 | by position (- / ai/aistate) | low | 1 reached only through pointers in other data | - |
| 0x004A0EA8 | 16 | **ai/ridercontrol** (already named) | high | sole user: ai/ridercontrol 1 | - |
| 0x004A0EB8 | 440 | by position (ai/ridercontrol / ai/ridermetrix) | low | 2 reached only through pointers in other data; 53 unreferenced. 53 unreferenced .sdata words after ai/ridercontrol: probably gp-relative constants of asm functions | gStrTrickNameTolate |
| 0x004A1100 | 8 | by position (ai/rider / ai/ai) | low | 1 unreferenced | - |
| 0x004A1108 | 32 | split: ai/control/boardpresscontrol, ai/ai, ai/motion/airmotion (piece named ai/ai) | low | sole user: ai/control/boardpresscontrol 2, ai/ai 1, ai/motion/airmotion 1 | kBPEasyBalanceRate, kBPHardBalanceRate, kInAirSphereMask |
| 0x004A1160 | 104 | shared global: owner by position (ai/motion/groundmotion / be/bedbbolt) | low | 5 shared; 10 reached only through pointers in other data; 1 unreferenced. be/ globals used by many units (owner by position: ai/motion/groundmotion or be/) | _19cBENewRaceInterface$instance, _19cBENewRaceInterface$bIsBamLocation, _19cBENewRaceInterface$mNextLocation, _21cBENewPlayerInterface$instance, _16cBEStatInterface$instance |
| 0x004A11D0 | 24 | split: fe/festatecharequip | low | sole user: fe/festatecharequip 1; 1 shared | gRootBoltFolder, gEquipCameraFolder |
| 0x004A1278 | 24 | split: camera/cameraalgorithms, camera/race/racealgorithms (piece named camera/cameraalgorithms) | low | sole user: camera/cameraalgorithms 3, camera/race/racealgorithms 2; 1 used only by _Unknown/asm (_Unknown/func_0015B028) | sManualCamHeading, sManualCamPitch, sManualCamDistance, splineReady, halfpipeSplineReady |
| 0x004A1390 | 24 | shared global: owner by position (_Unknown/cScreenKeyboard / fe/festatecharsetup) | low | 3 shared | - |
| 0x004A14C8 | 264 | **fe/festateoptions** (already named) | medium | sole user: fe/festateoptions 20, inline/fepopupvideocalibration_1DEB58 3, inline/fepopupscreenpos_1DEDE8 3, inline/festateoptions_1DE9F8 1; 9 shared | gGameOptionsChanged, gSoundOptionsChanged, gHUDOptionsChanged, gControllerOptionsChanged, gSavePromptUp +3 |
| 0x004A15D0 | 24 | shared global: owner by position (fe/festateoptions / fe/festateprofile) | low | 3 shared | - |
| 0x004A1600 | 16 | shared global: owner by position (fe/festateprofile / fe/festateriderbio) | low | 2 shared | - |
| 0x004A17F0 | 64 | by position (fe/festatemainmenu / fe/festatebigradio) | low | 8 unreferenced | - |
| 0x004A1A50 | 48 | fe/festatenetaccount | medium | sole user: fe/festatenetaccount 1; 6 shared; 1 reached only through pointers in other data | kpLevelElite, kpLevelAdvanced, kpLevelIntermediate, kpLevelBeginner, gFEPath |
| 0x004A1A80 | 8 | shared global: owner by position (fe/festatenetmessenger / fe/festatenetchallenge) | low | 1 shared | - |
| 0x004A1BD0 | 8 | shared global: owner by position (fe/festatenetconfig / fe/festatenetcreate) | low | 1 shared | - |
| 0x004A1CE0 | 512 | by position (fe/fefullkeyboard / fe/festaterewards) | low | 64 unreferenced | - |
| 0x004A2028 | 8 | shared global: owner by position (fe/festaterewards / fe/fememcard) | low | 1 shared | _10cFEMemCard$mInstance |
| 0x004A2088 | 40 | split: fe/messagecenter | low | sole user: fe/messagecenter 2; 3 shared | kpCrossButtonIcon, kSquareButtonIcon |
| 0x004A20D0 | 8 | shared global: owner by position (_Unknown/func_001E1458 / fe/messagecenter) | low | 1 shared | - |
| 0x004A2280 | 24 | by position (_Unknown/cOVStateHUD1P_onCreateScreen / _Unknown/cOVStateHUD1P_onRender2D) | low | 3 reached only through pointers in other data | - |
| 0x004A23E0 | 16 | shared global: owner by position (fe/ovstatelodge / fe/ovstatemission) | low | 2 shared | - |
| 0x004A2400 | 8 | shared global: owner by position (fe/ovstatemission / fe/ovstatenewrecord) | low | 1 shared | - |
| 0x004A2448 | 40 | shared global: owner by position (fe/ovstatenewrecord / fe/ovstatepause) | low | 1 shared; 4 unreferenced | _21cOVTemplate_PauseMenu$mSelectedMenuIndex |
| 0x004A2550 | 32 | shared global: owner by position (fe/ovstatepreevent / fe/ovstaterewardslist) | low | 4 shared | - |
| 0x004A2590 | 8 | shared global: owner by position (fe/ovstaterewardslist / fe/ovstatemap) | low | 2 shared | _15cUITemplate_MAP$mMapStyle |
| 0x004A26F8 | 24 | fe/ovstates | medium | sole user: fe/ovstatemap 1, fe/ovstates 1; 4 shared | _15cOVStateManager$mStatus, _15cOVStateManager$mMiscData, _15cOVStateManager$mShowPeakPassOverlay, _15cOVStateManager$mIsPauseDialog, _15cOVStateManager$mpPDATemplate |
| 0x004A2710 | 96 | split: fe/ovstates | low | sole user: fe/ovstates 7; 1 shared; 8 used only by _Unknown/asm (_Unknown/cHUDRiderPart, _Unknown/cOVStateHUD1P, _Unknown/func_0020ED20...) | gpRadarCourse, gpRadarSegments, gpRadarMarkers, gHUDTrackerShown, gRadarRidersReset +3 |
| 0x004A28A0 | 16 | shared global: owner by position (_Unknown/func_002127E8 / main/ssxapp) | low | 4 shared. most-used .sdata global (130 units): owner by position, main/ssxapp (directly before its piece) | PadCache, ScriptEngine, SSXApp, G2D |
| 0x004A2A00 | 24 | shared global: owner by position (main/ssxapp / main/sectionman) | low | 1 shared; 2 unreferenced | TheCrowdMan2d, kPatchLODLevels |
| 0x004A2A48 | 8 | by position (main/sectionman / main/game) | low | 1 unreferenced | - |
| 0x004A2A50 | 8 | shared global: owner by position (main/sectionman / main/game) | low | 2 shared | _11cPauseState$Flags, _11cPauseState$StackIdx |
| 0x004A2AB0 | 8 | shared global: owner by position (main/game / main/loadscreens) | low | 1 shared | - |
| 0x004A2C38 | 8 | inline/loadscreens_245228 | medium | sole user: inline/loadscreens_245228 1; owner outside .text window | gLoadHintIndex |
| 0x004A2C40 | 40 | inline/loadscreens_245228 | medium | sole user: inline/loadscreens_245228 5; owner outside .text window | - |
| 0x004A2E40 | 8 | shared global: owner by position (mem/memclass / mem/meminit) | low | 1 shared | - |
| 0x004A2E78 | 8 | **mem/memalloc** (already named) | medium | sole user: mem/memalloc 1; 1 shared | mb_default, MEM_allocfailcallback |
| 0x004A2E80 | 24 | mem/memprintf | medium | sole user: mem/memprintf 3; owner outside .text window | - |
| 0x004A2EA0 | 24 | **movie/ps2/ps2videodriver** (already named) | high | sole user: movie/ps2/ps2videodriver 3 | - |
| 0x004A2EB8 | 16 | shared global: owner by position (movie/ps2/ps2videodriver / _Unknown/func_002560B0) | low | 2 shared; 2 unreferenced | _11cCommSystem$mCommSystem, _11cCommSystem$mNumNetConn, kNetGuiArgv |
| 0x004A2ED0 | 32 | **online/dnasman** (already named) | medium | sole user: online/dnasman 4, online/lobbyman 1; 1 shared | gDNASAuthKey, kDNASAuthDecodeKey, _9cGameComm$mGameComm |
| 0x004A2EF8 | 184 | online/lobbyman | high | sole user: online/lobbyman 24. online/lobbyman's .sdata is split into many small pieces by the _Unknown LobbyMan/BuddyMan functor pieces (pointer-to-member constants of template instantiations emitted in online/lobbyman); all of it belongs to online/lobbyman, but it can only move once the functor instantiations join that unit | kLobbyTimeoutBroadband, kLobbyTimeoutDefault, kRaceConnectTimeout |
| 0x004A2FC8 | 40 | online/lobbyman | high | sole user: online/lobbyman 5 | - |
| 0x004A3010 | 16 | online/lobbyman | high | sole user: online/lobbyman 2 | gLobbyServerAddress |
| 0x004A3028 | 96 | online/lobbyman | medium | sole user: online/lobbyman 11; 1 shared | _8LobbyMan$mLobbyMan |
| 0x004A3090 | 24 | online/lobbyman | high | sole user: online/lobbyman 3 | - |
| 0x004A30C0 | 40 | online/lobbyman | high | sole user: online/lobbyman 5 | - |
| 0x004A30F0 | 40 | online/lobbyman | medium | sole user: online/lobbyman 4; 1 shared | - |
| 0x004A3128 | 16 | online/lobbyman | high | sole user: online/lobbyman 2 | - |
| 0x004A3150 | 8 | online/lobbyman | high | sole user: online/lobbyman 1 | - |
| 0x004A3168 | 8 | online/lobbyman | high | sole user: online/lobbyman 1 | - |
| 0x004A3188 | 40 | online/lobbyman | high | sole user: online/lobbyman 5 | - |
| 0x004A31C0 | 16 | online/lobbyman | high | sole user: online/lobbyman 2 | - |
| 0x004A31D8 | 56 | online/lobbyman | high | sole user: online/lobbyman 7 | - |
| 0x004A3218 | 48 | online/lobbyman | high | sole user: online/lobbyman 6 | - |
| 0x004A3250 | 24 | online/lobbyman | high | sole user: online/lobbyman 3 | - |
| 0x004A3270 | 168 | online/lobbyman | high | sole user: online/lobbyman 21 | - |
| 0x004A3320 | 32 | online/lobbyman | medium | sole user: online/lobbyman 3; 1 shared | _8BuddyMan$mBuddyMan |
| 0x004A3358 | 40 | online/lobbyman | high | sole user: online/lobbyman 5 | - |
| 0x004A3390 | 16 | online/lobbyman | high | sole user: online/lobbyman 2 | - |
| 0x004A33A8 | 40 | online/lobbyman | medium | sole user: online/lobbyman 5; 1 shared | _9cSetupMan$mSetupMan |
| 0x004A33F0 | 8 | shared global: owner by position (online/sharedloginman / path/pathsys) | low | 2 shared | gpUsbKeyboard, VoipMan |
| 0x004A33F8 | 16 | leave (only _Unknown/asm users) | - | 1 used only by _Unknown/asm (_Unknown/func_00266D58, _Unknown/func_00266E30, _Unknown/func_00266F58) | gVoipLevel |
| 0x004A3438 | 8 | by position (replay/playbackman / replay/frame) | low | 1 unreferenced | - |
| 0x004A34A0 | 56 | scripter/ssxscriptengine | medium | sole user: scripter/ssxscriptengine 7; owner outside .text window | _16cSSXScriptEngine$mpScriptEngine |
| 0x004A34F8 | 8 | by position (scripter/bxscriptengine / sound/ssxAudio) | low | 1 unreferenced | - |
| 0x004A3600 | 40 | split: sound/ssxAudio, sound/ssxMusic, sound/asyncsys, sound/bankmanager | low | sole user: sound/ssxAudio 3, sound/ssxMusic 3, sound/asyncsys 1, sound/bankmanager 1 | gpAsyncSys, gpBankManager, gLongJumpPredicted, gLongJumpActive, kpLoadingScreenAudio |
| 0x004A3648 | 32 | split: sound/ssxMusic, sound/banksys | low | sole user: sound/ssxMusic 1, sound/banksys 1; 6 shared | gBankSys |
| 0x004A36C0 | 16 | **sound/ssxSFX** (already named) | high | sole user: sound/ssxSFX 3 | - |
| 0x004A36E0 | 24 | sound/ssxSpeech | medium | sole user: sound/ssxSpeech 3; 1 shared | - |
| 0x004A36F8 | 40 | **sound/crowdsys** (already named) | high | sole user: sound/crowdsys 6 | gpCrowdSys |
| 0x004A3748 | 8 | **sound/midisys** (already named) | high | sole user: sound/midisys 2 | - |
| 0x004A3780 | 40 | leave (only _Unknown/asm users) | - | 7 used only by _Unknown/asm (_Unknown/func_002ADFC8, _Unknown/func_002AE020, _Unknown/func_002AE048...) | gpSndAbortHook, gpSndHook1, gpSndAllocHook, gpSndHook2, gpSndFreeHook +2 |
| 0x004A37B8 | 40 | sound/speechsys | medium | sole user: sound/speechsys 6; 1 shared | _15cSpeechInstance$mNumTotalBanks, gSpeechEnabled |
| 0x004A37E0 | 136 | split: sound/musicsys, sound/speechsys, sound/icepick/worldtriggermanager (piece named sound/musicsys) | low | sole user: sound/musicsys 19, sound/speechsys 2, sound/icepick/worldtriggermanager 1; 1 shared | kpMusicConfigFilename, gMusicSys, kpTriggerInfoFilename, _16cWorldPainterMan$m_iCurrSection |
| 0x004A3888 | 16 | by position (worldpainter/worldpainterquery / _Unknown/func_002C2B28) | low | 3 unreferenced | kSjisTrailRanges |
| 0x004A3938 | 16 | shared global: owner by position (util/surfprop / util/bxps2memcard) | low | 4 shared | gMcInfoType, gMcInfoFree, gLastMcSyncResult, gMcInfoFormat |
| 0x004A3970 | 8 | shared global: owner by position (util/bxps2memcard / util/localefile) | low | 1 shared | - |
| 0x004A3A08 | 40 | by position (util/ssxstatsman / visualfx/avalanche) | low | 4 reached only through pointers in other data | - |
| 0x004A3AC8 | 64 | split: visualfx/avalanche | low | sole user: visualfx/avalanche 7; 2 shared | kAvalancheNodeSteps, gAvalancheBounceStatic, gFXRandSeed |
| 0x004A3B08 | 24 | split: visualfx/lensfx, visualfx/transitionman (piece named visualfx/lensfx) | low | sole user: visualfx/lensfx 1, visualfx/transitionman 1; 1 shared | _10cLensFxMan$mbDrawSun, gTransitionObjPool |
| 0x004A3B58 | 16 | visualfx/renderstateman | medium | sole user: visualfx/renderstateman 1; 3 shared | _15cRenderStateMan$m_doColourReset, _15cRenderStateMan$m_inNIS, _15cRenderStateMan$m_indoor, _15cRenderStateMan$m_hasCustomIrradiance |
| 0x004A3BC8 | 32 | by position (visualfx/cheatfx / _Unknown/func_002FB8D0) | low | 1 unreferenced | - |
| 0x004A3C18 | 472 | wscript/wscriptfunc | medium | sole user: wscript/wscriptfunc 1; 1 shared; 1 reached only through pointers in other data. cWScriptMan::TheWScriptMan and wscript statics: wscript/wscriptman | _11cWScriptMan$TheWScriptMan |
| 0x004A3DF8 | 160 | split: animation/gameanimmap | low | sole user: animation/gameanimmap 13; 6 shared; 3 used only by _Unknown/asm (_Unknown/func_00317D10, _Unknown/func_00317D18, _Unknown/func_00317D20...); 2 reached only through pointers in other data | _13cAnimDataBase$TheAnimDataBase, _14cRiderAnimBase$AIAnimEventMap, gameanimcmphack, _12cGameAnimMap$TheGameAnimMap, OutputChannelMask +3 |
| 0x004A3FB0 | 16 | input/padcache (piece named input/ps2pad) | high | sole user: input/padcache 1 | - |
| 0x004A3FF0 | 8 | shared global: owner by position (intersect/tree / object/effectmodifier) | low | 2 shared | TheCrowdMan3d, _15cEffectModifier$EffectCount |
| 0x004A4028 | 8 | shared global: owner by position (object/objnode / object/particlenode) | low | 1 shared | _17cMultiParticleMan$TheMultiParticleMan |
| 0x004A4040 | 24 | **object/railmannode** (already named) | high | sole user: object/railmannode 2 | _12cRailManNode$ActiveNode |
| 0x004A4060 | 320 | **render/bxps2tex** (already named) | high | sole user: render/bxps2tex 2 | - |
| 0x004A41A8 | 8 | by position (render/graphicsman / render/tube) | low | 1 unreferenced | gGlowFogTableBuilt |
| 0x004A4240 | 8 | object/flagnode | medium | sole user: object/flagnode 2; owner outside .text window | _6cFlags$m_EnableUpdate, _6cFlags$m_EnableRender |
| 0x004A4368 | 88 | **render/ps2graphicsman** (already named) | high | sole user: render/ps2graphicsman 9 | gMenuMicroProgram, gTrailUseAltProgram, kNoTrailPair, gWakeUseAltProgram |
| 0x004A43C0 | 8 | **render/irradiance** (already named) | medium | sole user: render/irradiance 1; 1 shared | _19cIrradianceDataBase$mDefaultId |
| 0x004A43C8 | 128 | split: render/ps2glow, visualfx/visualeffectsman, render/ps2bezierman, visualfx/renderstateman | low | sole user: render/ps2glow 4, visualfx/visualeffectsman 1, render/ps2bezierman 1, visualfx/renderstateman 1; 9 shared; 16 unreferenced | _10cLightGlow$m_Enable, _10cLightGlow$m_OverrideWP, _10cLightGlow$m_PS2CaptureSize, _10cLightGlow$m_PS2MinIntensity, _10cLightGlow$m_PS2ModIntensity +27 |
| 0x004A46B8 | 64 | by position (render/screentint / render/font) | low | 16 unreferenced | _14cShellRenderer$m_Enable, _14cShellRenderer$m_ModelTextureId, _14cShellRenderer$m_ShellTextureId, _14cShellRenderer$m_NearPlane, _14cShellRenderer$m_FarPlane +11 |
| 0x004A4700 | 104 | split: visualfx/snowfall, visualfx/speedboostfx, visualfx/boardsparkfx | low | sole user: visualfx/snowfall 10, visualfx/speedboostfx 5, visualfx/boardsparkfx 2; 1 shared; 8 unreferenced | _17cPowerUpFXToggles$m_EnableSpeedBoostStreamers, _17cPowerUpFXToggles$m_EnableSpeedBoostScreenBlur, _17cPowerUpFXToggles$m_SpeedBoostScreenBlurMaxPercent, _17cPowerUpFXToggles$m_SpeedBoostScreenBlurIncreaseRate, _17cPowerUpFXToggles$m_SpeedBoostScreenBlurDecreaseRate +20 |
| 0x004A47B0 | 40 | split: ui/uitext | low | sole user: ui/uitext 1; 3 shared; 2 unreferenced | _6cWorld$m_pTheWorld, _10cStreamMan$_NULLCHUNK |
| 0x004A4810 | 4608 | split: wscript/wscriptfunc, camera/race/racealgorithms, worldpainter/worldpainterquery, main/visualeffectsmenu | low | sole user: wscript/wscriptfunc 166, camera/race/racealgorithms 22, worldpainter/worldpainterquery 17, main/visualeffectsmenu 16; 21 shared; 249 used only by _Unknown/asm (_Unknown/cBXLoadIndicator, _Unknown/func_0013FB20, _Unknown/func_0015B028...); 6 reached only through pointers in other data; 148 unreferenced. 4,608 bytes of .sdata (743 symbols) used everywhere, mostly wscript/wscriptfunc (166): gp-relative constants; split later | _13cWScriptCache$mpWScriptCache, gSPCH_Initialized, gVoxBanks, gNumBanks, gSPCH_AddEvent +88 |
| 0x004A5A10 | 320 | split: fe/ovstatehud, online/sharedloginman, ui/uitext, world/chunkresolve (piece named world/chunkresolve) | low | sole user: fe/ovstatehud 8, online/sharedloginman 2, ui/uitext 1, world/chunkresolve 1; 3 shared; 19 used only by _Unknown/asm (_Unknown/func_00393048, _Unknown/func_003A3F48, _Unknown/func_003AD290) | _13sTextureState$s_defaultTextureState, kOpaqueWhite32, gVu0Patch, gUISoundNull, gTextShadowOffset +1 |
| 0x004A5B50 | 62224 | split: bx/memblockman, be/beintaggression, ai/rider, be/beintmission | low | sole user: bx/memblockman 7, be/beintaggression 3, ai/rider 2, be/beintmission 2; 10 shared; 129 used only by _Unknown/asm (_Unknown/func_0013FB20, _Unknown/func_0015B028, _Unknown/tUnknownIopLoader...); 1 reached only through pointers in other data; 2 unreferenced. the tail after .sdata (62 KB, inside the former lit4 segment): gStatBackup and other big tables; not .sdata proper; leave | _12cMemBlockMan$m_container16, gPowerOffSema, _12cMemBlockMan$m_container512, _12cMemBlockMan$m_container32, _12cMemBlockMan$m_container8 +32 |
