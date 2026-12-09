# Unnamed symbols to look at later

These are functions and variables that still have placeholder names (`func_`, `D_`, `jtbl_`, or a raw `$gp`
offset) and that turned up in functions already examined. Each entry has a number, the address, where it
was seen, and what is known so far. When you name one, rename it in `config/symbol_addrs.txt` (for
functions, `scripts/rename_symbol.py`), then delete its row here. Add new rows at the end of each table,
continuing the numbering.

A `$gp` offset is relative to `gp = 0x004A30F0`. Negative offsets near `-0x4000` are float constants in
`.lit4`; positive offsets are small globals in `.sdata`/`.sbss`.

## Functions

| # | Symbol | Address | Seen in | Note |
|---|---|---|---|---|
| 6 | `func_00266BA8__FPviPiT2` | 0x00266BA8 | `input__8cMenuSys` (util/menu) | Reads a key from the USB keyboard object (`D_004A33F0`): `bool (void*, int port (0), int* vkey, int* asciiKey)`; the codes are Windows virtual keys. Signature inferred from the call. |
| 38 | `func_0028E888` | 0x0028E888 | `ClearNISPlayListState__16cSSXScriptEngine` (sound/ssxMusic) | An audio method called on `cAudioInterface::bxAudio()` when a NIS play list is cleared: if the word at +0x6254 is set, calls `func_0028E8C0(this, 0x13, 1)` and clears it. Probably stops a music cue or restores music after a NIS; the PSP's ClearNISPlayListState has no audio call. |
| 40 | `func_002A62F0`, `func_002A6430`, `func_002A72D8` | 0x002A62F0 | sound/crowdsys | Crowd sound system methods (PS2-only: the PSP build has no crowd class). 0x002A6430 loops over the 15 crowd entries (0xC each) at this+0x20 and calls 0x002A62F0(this, index, fade) for each active one, so it's a stop-all with a fade time and 0x002A62F0 stops one crowd. They were named BANKMONITOR_StopBank/Fade/BANKMONITOR_StopHandle, which don't fit (tasks 2021, 2035). |
| 42 | `func_001731C0__FRC8t3Vector` | 0x001731C0 | `boundBox` of both camera trigger volumes (camera/trigger/cameratriggervolumes) | The largest of a t3Vector's three components. No PSP or July 17 symbol. |
| 43 | `func_00174808__Fie` | 0x00174808 | camera/trigger/cameratriggervolumes (no caller found) | Variadic function that returns its first argument, probably a compiled-out debug print. No PSP or July 17 symbol. |
| 44 | `func_00309618__11cWScriptManUi` | 0x00309618 | wscript/wscriptman | Deletes the process with this ID from whichever of the three lists has it. Maybe the PSP map's `remProcess`. |
| 45 | `func_003096F0__11cWScriptManP15cWScriptProcess` | 0x003096F0 | wscript/wscriptman | Unlinks a process from whichever list holds it. |
| 46 | `func_00309D20__11cWScriptManRC11tResourceIDP15tInstanceRecord` | 0x00309D20 | wscript/wscriptman | `runScript` with the given instance as `Inst` (restored afterwards). |
| 47 | `func_0030A610__11cWScriptManP15tInstanceRecord` | 0x0030A610 | wscript/wscriptman | Runs the instance's script of header type 0. |
| 48 | `func_0030A660__11cWScriptManP15tInstanceRecord` | 0x0030A660 | wscript/wscriptman | Whether the instance has a script of header type 5 (the one `doOnFrameUpdateScript` runs). |
| 49 | `func_0030B458__11cWScriptManUi` | 0x0030B458 | wscript/wscriptman | `findMission` on the active, idle and added lists. |
| 50 | `func_0030B4B8__Fv` | 0x0030B4B8 | wscript/wscriptman | Empty. |
| 51 | `func_0016CA18__17cCameraTriggerMan` | 0x0016CA18 | camera/trigger/cameratriggerman | Takes every trigger out of the spatial tree, empties both stacks, resets the trigger list and the chase controller switches. Maybe the PSP `streamOut`, which the PSP map lists without a body to compare. |
| 52 | `func_0016CEA8__17cCameraTriggerMan` | 0x0016CEA8 | camera/trigger/cameratriggerman | Only calls #51. |
| 51 | `func_0030B590__11cWScriptMan` | 0x0030B590 | wscript/wscriptman | Stops playback and resets the replay; if `cPlaybackMan::func_0026CAF8(LocalMissionId)` is non-zero, queues local-mission command 5 (preview) and returns true. |
| 52 | `func_0030B608__11cWScriptMan` | 0x0030B608 | wscript/wscriptman | Stops and resets playback and queues local-mission command 6. |
| 53 | `func_0026CAF8__12cPlaybackManUi` | 0x0026CAF8 | wscript/wscriptman | Takes a mission ID; non-zero lets `func_0030B590` start a preview. Still in asm (replay/playbackman). |
- `0x002A3CE8` `cSSXAudio::func_002A3CE8(cRider*, int)` (sound/ssxSpeech): called by `cRiderMetrix::evCheckpoint` with 1 for a local human rider after the checkpoint HUD effect (checkpoint speech or sound; the PSP calls a cSSXAudio virtual with 0x8A instead).
- `0x001E3760` `func_001E3760(int, int)` (fe unit): takes the rider's AI index and the cash earned; called by `cRiderMetrix::evAddCash` before the cash is added. Probably the earnings-goal notice (docs/notes/functions/fe.md).
- `0x001597B0` `cBERewardInterface::func_001597B0(int, int)`: takes the AI index and cash; called by `cRiderMetrix::evAddCash` where the PSP calls `awardUserCash`.
- `0x0014EB08` `cBENetworkInterface::func_0014EB08()` (be/beintnetwork): called by preInitBE and postInitBE; it appears to swap the two players' option records (DevvyDont's reading, not checked).
- `gMonsterComboTable` (ai/rider, `checkForMonsterTrick__12cRiderMetrixR13tTrickNameDef`): monster trick table, 24 entries of 0x10 bytes (monster id, points, then the orient, spin, reps, flip, postSpin, grab and lateGrab bytes).
- Callees of `cRiderMetrix::updateStaticHUD`, with the PSP call each one stands in for: `0x001298C8` (`AITick`, now named AITick__Fv), `0x0029A7D8` (`cSSXAudio::PointsEvent`, now named), `0x0029B0E0` (`StartUberSpin`, now named), `0x0029B3C0` (`EndUberSpin`), `0x00299638` (`MaxPowerEvent`, now named) and `0x002997B8` (`LoseMaxPowerEvent`, now named).

- fe/festatecareerstats: `func_001F6F30__19cFEStateCareerStats` and `func_001F5A38__19cFEStateCareerStats`, the two members cFEStateCareerStats::onCreateScreen calls after clearing the statistics.
- ai/rider PS2-only methods with no PSP counterpart (placeholders by position): `0x00120EB8` `cRider::func_00120EB8(bool)` forwards to cRiderHandler::updateRiderFX (between updateSplitMiscFX and updateSplitPaused); `0x00122638` `cRider::func_00122638()` renders Unknown88C's cAttachedEmitterFX (called from cAI::render); `0x0011B678` `func_0011B678(const char*, const char*)` is a strcasecmp wrapper used by the part loaders func_0011BD60/func_0011BE88.
| 44 | `func_0012A1F0__3cAIi` | 0x0012A1F0 | ai/ai | Whether the rider's `cGameModeMan::iCharacters` entry is among the first six values of `cGameModeMan::iCharRank`. |
| 54 | `func_002F6B48__Fie` | 0x002F6B48 | visualfx/cheatfx (no caller found) | Variadic function that returns its first argument, like #43; probably a compiled-out debug print. Last function in the cCheatFX range. No PSP name. |
| 55 | `func_001762B8__Fv` | 0x001762B8 | camera/trigger/triggeralgorithms (no caller found) | Returns pi/4. Looks like a camera-base default. |
| - | `func_00311860__15cAIAnimEventMap9tAIAnimID` | 0x00311860 | animation/rideranimbase | An AI animation's name; retail always returns "--error--" (called by cRiderAnimBase::getAIAnimName). |
| 56 | `func_00371EA0__FPvi` | 0x00371EA0 | render/dmautil | Starts a VIF1 (DMA channel 1) chain transfer from data (scratchpad addresses above 0x70000000 get the SPR bit): flags 1 sets TTE, 2 waits for the end, 4 waits for the channel first. |
| 57 | `func_00371F98__FPvi` | 0x00371F98 | render/dmautil (caller func_00383808__15cPS2GraphicsManiiiiiiii) | The same for the GIF (DMA channel 2), after setting GIF_MODE to 4. |
| 58 | `func_00372098__Fi` | 0x00372098 | render/dmautil | Sets (after touching D_PCR, then writing 1 to it) or clears the DMA controller enable bit in D_CTRL. |

## Data

- `gMenuItemIcons (was D_00441C30)` (const char*[], fe/ovstatepause): the pause menu icon names, indexed by icon in `cOVTemplate_PauseMenu::setPDAIconColor` (which appends _S or _R to look up frame labels).
- `D_0044AF80` (const char*[6], animation/rideranimbase): the name of each tAIAnimSequencerID, returned by `cRiderAnimBase::getAIAnimSequencerName`.
- `kSequencerPriority` (int[6], animation/rideranimbase): a priority per tAIAnimSequencerID, passed to `cRiderAnimBase::onInput` by `playFromAnimID` and `play` ({3, 2, 1, 0, 0, 0}).
n- `0x00441138`, `0x00441188`: the string table paths (`const char*[]`) and their language numbers (`char[]`), indexed by file number in `cFELocale::addFile`.

- `D_004A4A70` (char, dirtysock/tags): the tag field separator that TagFieldDivider swaps.
- `D_00495FC0`, `D_004960C0` (unsigned char[256] each, dirtysock/tags): the high and low hex digit of every byte value; TagFieldSetBinary uses them.

- `D_00459D70` (const char*[6], ai/riderhandler): the eMotionState names read by cRiderHandler::_getMotionStateName; a file-static array in the PSP build (0x18 bytes before ControlStateNames, no symbol).

| # | Symbol | Address | Seen in | Note |
|---|---|---|---|---|
| 9 | `D_00445D38` | 0x00445D38 | `cCrowdRender2D_init__Fv` | crowdrender2d table: starts with 0, 0x10, then the strings "an00", "an01", "an02", ... (crowd animation names?). |
| 10 | `D_00445D3C` | 0x00445D3C | `cCrowdRender2D_init`, `cCrowdRender2D_purge` | Inside #9 (the 0x10 word, perhaps a count). |
| 11 | `D_00445D40` | 0x00445D40 | `cCrowdRender2D_init__Fv` | Inside #9: the animation name strings. |
| 12 | `jtbl_00486630` | 0x00486630 | `input__8cMenuSys` (util/menu) | Switch jump table in `cMenuSys::input` (#5). |
| 13 | `D_004866B8` | 0x004866B8 | `cEnumMenuItem::render` | String "-- Invalid --", shown when the value matches no tag. Will become a string literal. |
| 14 | `D_004866E0` | 0x004866E0 | `cCharMenuItem::preRender`, `cIntMenuItem::preRender` | String "-9999999": the widest value, used to size the item. |
| 15 | `D_004866F0` | 0x004866F0 | `preRender__14cFloatMenuItem` | String "-9999999.999": the widest value for float items. |
| 16 | `D_00486C50` | 0x00486C50 | `cSpaceMenuItem::cSpaceMenuItem` | vtable: `_vt$14cSpaceMenuItem`. |
| 17 | `D_00486CA0` | 0x00486CA0 | `cNullMenuItem::cNullMenuItem` | vtable: `_vt$13cNullMenuItem`. |
| 18 | `D_00486D90` | 0x00486D90 | `cPopMenuItem::cPopMenuItem` | vtable: `_vt$12cPopMenuItem`. |
| 19 | `D_00486DE0` | 0x00486DE0 | `cSubMenuItem::cSubMenuItem` | vtable: `_vt$12cSubMenuItem`. |
| 20 | `D_00486E30` | 0x00486E30 | `cEnumMenuItem` constructors | vtable: `_vt$13cEnumMenuItem`. |
| 21 | `D_00486E80` | 0x00486E80 | `cBoolMenuItem::cBoolMenuItem` | vtable: `_vt$13cBoolMenuItem`. |
| 22 | `kBoxSelectedColor (was D_004D5380)` | 0x004D5380 | `drawBox__5cMenuRC5tRectb` (util/menu) | `tARGB` in `.bss`: a menu box colour (focused or unfocused), set up by a static constructor at startup. |
| 23 | `kBoxUnselectedColor (was D_004D5390)` | 0x004D5390 | `drawBox__5cMenuRC5tRectb` (util/menu) | The other `tARGB` box colour, next to #22. |
| 24 | `D_004875C0` | 0x004875C0 | `cCrowdRender2D_init__Fv` | String "data/textures/crwd.ssh": the crowd texture file. |
| 25 | `D_004875D8` | 0x004875D8 | `cCrowdRender2D_constructCrowdAnim2D__FPv` | String "cCrowdAnim2D": memory allocation tag. |
| 27 | `D_0048DAF8` | 0x0048DAF8 | `md5_finish` | MD5 padding block (0x80 then zeros): `pad`, static in `md5_finish`. Already matched as a local static; it only needs the data split. |
| 59 | `D_00477F30` | 0x00477F30 | `renderRank__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPQ213cOVStateHUD1P13tHUDRiderInfoi` (fe/ovstatehud) | `cOVStateHUD1P::tHUDDef[9]` in `.data`: the place elements (digits 1-6, ordinal suffix, slash, rider count). |
| 60 | `D_004A21C8` | 0x004A21C8 | `renderUberChar__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPQ213cOVStateHUD1P13tHUDRiderInfoiiR8t2VectorRC8t2Vectorii` (fe/ovstatehud) | `const char*` in `.sdata` pointing at "UBERSUPER", the HUD word renderUberChar draws one letter of. |
- `D_0045A2F8` (be/belibrary rodata): two {event, score table slot} pairs for each location 0-16, read by `cBELibrary::getScoreType`.

## `$gp`-relative globals and constants

| # | Offset | Address | Seen in | Note |
|---|---|---|---|---|
| 28 | `+0x23CC($gp)` | 0x004A54BC | `sortItems` (util/menu) | Static used during `cMenu::sortItems`: holds the sort argument (a compare function?) for the comparator `compareItems` (descriptive name, 0x002D4008), cleared afterwards. |
| 29 | `+0x300($gp)` | 0x004A33F0 | `input__8cMenuSys` (util/menu) | Global read by `cMenuSys::input`. |
| 31 | `+0x2A90($gp)` | 0x004A5B80 | `cCrowdRender2D_init`, `cCrowdRender2D_purge` | cGraphicsMan pointer set by its constructor (0x369378), cleared at 0x3695F4; also used by cFlagSet::PurgeMesh. The PSP code uses cGraphicsMan::getGraphicsMan() there. |
| 32 | `-0x3FF4($gp)` | 0x0049F0FC | `render__8cMenuSys` (util/menu) | Float constant 0.85 (font scale in `cMenuSys::render`). |
| 33 | `-0x3FF0($gp)` | 0x0049F100 | `input__13cCharMenuItem` | Float constant -0.1: stick dead zone. |
| 34 | `-0x3FEC($gp)` | 0x0049F104 | `input__13cCharMenuItem` | Float constant 0.1: stick dead zone. |
| 35 | `-0x3FE8($gp)` | 0x0049F108 | `input__13cCharMenuItem` | Float constant 0.1: acceleration step. |
| 36 | `D_004A3970` | 0x004A3970 | `cCharMenuItem::render`, `cIntMenuItem::render` | `"%d"` format string for `sprintf`. |
| 41 | `func_0010C9A8__9cComputer` | 0x0010C9A8 | `cAI::initComputerRiders` | Called on each new computer rider before updateRiderDifficulty. |
| 37 | `func_002D2790__FPPcRc` | 0x002D2790 | `get_string` | Reads one byte from a stream cursor, advances it and returns 1. |
| 40 | `func_002BA6B0__8cBankSysii` | 0x002BA6B0 | `cBankSys` vtable slot 1 | The only entry of the cBankSys vtable (D_00483A48). gBankSys (was D_004A3664) is the one cBankSys, set by its constructor. |
| 39 | `func_0028C8C0__9cSSXAudioi` | 0x0028C8C0 | `cGFGateState::update` | Stores its argument at cSSXAudio+0x6250 (called with 120). |
| 42 | `+0x9D8($gp)` | 0x004A3AC8 | `calculate__14tAvalancheNodeP10tAvalanche` (visualfx/avalanche) | `D_004A3AC8`, int 2: the physics sub-steps per history frame. The PSP build has a function-local static there, set once to `(int)(60.0f / <float global>)`; the PS2 folds it to a constant. |
| 43 | `+0x9DC($gp)` | 0x004A3ACC | `calculate__14tAvalancheNodeP10tAvalanche` (visualfx/avalanche) | `D_004A3ACC`, int 0: when set, a node that hits a static object bounces off it (velocity, position and spin). A bool read with lbu in the PSP build. |

- `0x0014FC40` `func_0014FC40(int)`: for each of 10 characters copies 0x1FE bytes from
  the profile library (source D_004A788E, stride 0xF88 per character) to gBAGTChoices[profile][character].
  Called by `cBE::newProfile`. Real name and block type unknown.
- `kMAPCOLOR_HIGHLIGHTED_LOCKED (was D_004C8B28)` / `kMAPCOLOR_HIGHLIGHTED (was D_004C8B38)` (tARGB, bss): the world map's normal and highlighted text colours (used by `cOVState_MAP::setWidgetHiliteColor` and `func_002083D8`). Real names unknown.
- `kMAPCOLOR_REGULAR_LOCKED (was D_004C8B48)` / `kMAPCOLOR_REGULAR (was D_004C8B58)` (tARGB, bss): the two colours `cOVState_MAP::setWidgetUnHiliteColor` picks between. Real names unknown.
- `func_002DBA08(void*, int, int, eAnimPlayType*)` (visualfx/crowdrender2d): steps a 2D crowd animation's frame (the object isn't used). DevvyDont calls it cCrowdAnim2D::advanceFrame; unconfirmed.
- `func_002DB6D8`, `func_002DB700`, `func_002DB748`, `func_002DB890`, `func_002DB980`, `func_002DB9C8` (visualfx/crowdrender2d): 2D crowd rendering. DevvyDont names them cCrowdRender2D's constructor, destructor, `init`, `purge`, `constructCrowdAnim2D` and cCrowdAnim2D's constructor; the PSP build has no such classes (only `Crowd2dFunc` and `tCrowd2dData`), so the class and the signatures are unconfirmed.
- `func_00320950`, `func_00320958` (_Unknown): empty functions; DevvyDont calls them `cExecutionMan::prepause`/`postpause`. Not in the PSP build.
- `func_0028F140` (sound/ssxMusic): a `cSSXAudio` method that takes a state number (0-9), stores it at 0x6290 and does nothing if it is unchanged; the title screen calls it with 0. Probably sets the music state. `cFEStateRewardsRoom::onCreateScreen` calls it with 6.
- `func_0028F140` (sound/ssxMusic): a `cSSXAudio` method that takes a state number (0-9), stores it at 0x6290 and does nothing if it is unchanged; the title screen calls it with 0. Probably sets the music state.
- `func_0028BF78__9cSSXAudioi` (_Unknown/func_0028BF78): a `cSSXAudio` method that sets the radio mode (0-3, as cBERewardInterface::getRadioMode returns it): stores it at 0x608C and returns if unchanged, then sets up the music for that mode. Called by InGameInit and cFEStateAudioOptions::onWidgetEvent. No PSP counterpart (the PSP audio options call nothing here).
- `func_0028C2D0__9cSSXAudioUl` (_Unknown/func_0028C2D0): a `cSSXAudio` method that takes the request line playlist (one bit per song); called by InGameInit and cFEStateRequestLine::onWidgetEvent when the screen closes.
- `D_004A19F0` (fe/feasyncfile): a `const char*` in small data, pointing at the string "|map_mtn" (0x461408); `cFEAsyncManager::Load3PeakPic` adds ".ssh" to it to make the picture file name.
- `0x002A34D0` `cSSXAudio::func_002A34D0(cRider*, bool flag, int viewPort)` (sound/ssxSpeech): plays a speech line for the rider, or for the view port's focus rider when it is null; `AdvancedTriggerToPatch` calls it for trigger 77. Real name and return type unknown (declared bool).
- `D_004A2E78` (bx/bigfile): an int `cBigFile::open` sets to its `memFlags` argument around `FILESYS_addbigsync` and then restores; probably the file system's allocation flags.
- `0x00259288` `func_00259288`: game-side wrapper that copies a string and sets two DirtySock tag fields with `TagFieldSetString`. Was `cDirtysock_tag_TagFieldSetUnk` (an invented name).
- `0x00259310` `func_00259310`: the matching getter, reading a field with `TagFieldGetString` and copying the results out. Was `cDirtysock_tag_TagFieldGetUnk`.
- `0x0028F768` `cSSXAudio::func_0028F768()`: starts the load screen's looping sound (bank 13, patch 0); called by `cGameLoadScreen::gainFocus`. Real name unknown.
- `LobbyApiDebug` (DirtySock lobby API, 0x3E8FD0): takes the lobby API reference and a `LobbyApiMsgT*`; `LobbyMan::onincomingmsg` forwards to it with the reference at +0x54. Real name unknown (declared `void` in dirtysock/lobbyapi.h).
- `0x002F1A08` `func_002F1A08(void*)` (visualfx/attachedemitterfx): update on the object at cRider+0x88C, called by cRider::updateSplitMiscFX.
- `0x002ECF78` `func_002ECF78(void*)`: update on the object at cRider+0x890, called by cRider::updateSplitMiscFX.
- `D_00441258` (fe/feasyncfile): three `const char*` path prefixes (0x4613D8, 0x4613E8, 0x4613F8) of the single-peak pictures `cFEAsyncManager::Load1PeakPic` loads (".ssh" appended). Real name unknown.
- `D_004A17C0` (fe/festatetitle, small data int at 0x4A17C0): frames `cFEStateTitle::onGainTransition` counts down before it focuses "Menu0000" and shows "tReal". Real name unknown.
- `D_004A5598` (gp+0x24A8): the tWorldPainterRegionType cWorldLightMan asks cWorldPainterMan::getQuery about.

- `func_002C25B8(unsigned short* dest, const unsigned short* src, int size)` (0x002C25B8, used by cConsoleConfig::setTimeString): copies a 16-bit string with a size limit.
- `cGameAnimMap::func_00314F30(int sourceID, cAdfDataSource* source)` (0x00314F30): for each animation in
  the source, maps its hash to a tAnimID with that source ID (calls func_00314EF0). DevvyDont calls it addSource.
- `D_00489D60` (animation/rideranimbase): 472 AI animation IDs, one per probability variant; cAIAnimEventMap::initMaps copies it.
- cRider virtual slots 16 to 19 (`func_00140C68()`, `func_00140C70(float)`, `func_00140C78(float)`, `func_00140C80()` in ai/rider.h, named from cRider's empty base versions; PS2 only): the pad rumble. cWipeoutControl::updateRecover passes the impact speed to 17, and to 18 twice the unplayed part of the get-up animation. cPlayer's overrides (0x1278C0-0x1278E8, same names) clear the two levels at cPlayer 0xDFC/0xE00 (16), keep the largest impact speed (17), store the get-up level (18) and hand both to the pad (19, off during replay playback).
- `func_00125B18__FPfP10cPadDeviceb` (_Unknown, declared in ai/player.h): cPlayer's rumble update; scales and decays the two levels and sets the pad's vibration, or clears them and calls cPadDevice::clearAllVibrations when off.
- cRider virtual slots 17 and 18 (`func_00140C70(float)`, `func_00140C78(float)` in ai/rider.h; empty on cRider): cWipeoutControl::updateRecover passes the impact speed to 17, and to 18 twice the unplayed part of the get-up animation.
- `D_004A19C0`: small data, one path pointer: the front end's character animation list file.
- func_00257CD8__9cGameComm (network/gamecomm, cGameComm member): moves received packets into mReadQueue by packet type; update and readPacket call it.
- func_0028F200__9cSSXAudio (sound, cSSXAudio member): cReplay::startReplay calls it for a replay that is neither instant nor silent.
- func_00258870 (network/gamecomm, cGameComm member (int ticks, int flags)): arms the link timeout; cGameComm::setState passes 1800 or 3600 frames.
- func_0031AD18: called when the game comm becomes active (GameActive); clears a flag (D_004A3ED0 per another decomp, unverified).

- main/gamerender: `cGame::func_00244328()` / `func_00244330()` return cGame +0x38 / +0x3C;
  `cGame::func_00244888()` updates the view manager's stream focus and, the first time the stream isn't ready, sets
  +0x9C and +0xA0. `func_00244520(cGameModeMan*)` sets cGameModeHandler::pManager (was D_004A2C70). The vtable at 0x0047D0E8 (was
  tUnknownVtable47D0E8) is cGenericStreamPause's: cStreamPause::construct installs it (w7, 2026-12-04).
- `func_001CE6F0(int a, int b)` (fe/festaterewards): counts the entries of `gMedalsInfo[a][b]` (5 two-byte
  entries) before the first negative one.
- `0x002668E8` `func_002668E8(void*)` and `D_004A33F0`: the object of the online/usbkeyboard unit (destroyed by func_002667C0); `cSSXApp::preUpdate` calls func_002668E8 on it each frame. Class not named yet.

- `kBoxSelectedColor (was D_004D5380)` / `kBoxUnselectedColor (was D_004D5390)` (tARGB) and `kTextSelectedColor (was D_004D53A0)` / `kTextUnselectedColor (was D_004D53B0)` (tRGB): the caption and value colours
  `cMenuItem::textRender` uses for a focused / unfocused item.
- `func_00195BE0__9cFELocale`, `func_00195DE0__9cFELocale` (fe/felocale): called by cFELocale::setLanguage after the common table is reloaded, the first when the byte at 0x58 is 1.


- `cAnimModel::func_0030EA80(int partID, int lod)` (0x0030EA80, was mislabelled delbigsync__14Bigfile_Loaderii):
  disables a part's level of detail (all four when lod < 0); the part leaves AllEnabledPartsMask once none is
  enabled. Called by cRider::loadRider and OnStartObjectUse.
- `func_003DB9D8` (library, used by util/localefile): `(table, 2)`, gives the string table entry count; `cLocaleFile::getStringByIndex` gets a string through func_003DBB68 on the table data.
- `func_003DBB68` (library, used by util/localefile): `(table, index)`, returns the string for a string table index; `cLocaleFile::getStringByIndex` passes it mpStringTableData.

- `gpAsyncSys (was D_004A3610)`: the cAsyncSys instance, stored by the cAsyncSys constructor (the PSP stores it the same way; no PSP name).
- `0x00319BD8` `func_00319BD8(void*, unsigned int)` (bx/memman): resizes a block (new, copy, free; allocation tag "resizeBlock"). DevvyDont calls it cMemMan::internalResizeBlock; the PSP build has no such function.

- `func_00172FE0(char**, cCTVolumeEllipse&)` (0x00172FE0, was the placeholder get_cCTVolumeEllipse): reads an
  ellipse trigger volume (position, scale, heading, pitch, roll) and returns the bytes read.
- `0x001FD190` `func_001FD190(int)` (fe/ovstatenewrecord): the localized name of peak event 6-11 (the kT_EventPk1Race... strings). It was wrongly labelled bxLogPrint.
- `0x002C6F78` `cConsoleConfig::func_002C6F78(unsigned short* dest, int size, int hour, int minute, int second, eConsoleTimeFormat)`: PS2-only; writes a time of day as a wide string in 24- or 12-hour form. Was named setTimeString from an old placeholder, with no PSP name.
- `0x001A2B00` `cRealFE::func_001A2B00()`: PS2-only; loads the front end's character animations into the animation database and the game's map. Was named loadCharAnimations from an old placeholder, with no PSP name.
- cMemCard vtable slot 54 (`unknownSlot54(int device)`): cFEStateProfileLoad passes it a device. Was named IsActionable, which the PSP build doesn't have.
- `0x00191228` `cFEStateRiderBio::func_00191228()` (fe/festateriderbio): fills the "BIOAutoScrollText" box with the localised string "kT_FULLBIO1<name>". Was the placeholder `cFEStateRiderBio_fillBioInfo`; the PSP build has no method list for the class.
- `func_001CAB10__13cBuyPopupInfoPCcii` (fe/fepopup): cBuyPopupInfo initialiser for buying an equipment item (item name, cost, cash; no credits; strings kT_CMNItemColon / kT_OVRCMNBuyItem). Not in the PSP build.
- `func_00241AA0__FPUsi` (main/memcard): copies a fixed string (D_0047C3A8) into a wide buffer, ignoring the size; the save file name's prefix.
- `D_004A11E8` (be/beprofilelib): the entry count of each cBEProfileLib record's ID-to-slot map (0x288).
- func_003E5398: unnamed C library function (asm/2E6290), called with 0 after SYNCTASK_run in cMoviePlayer::syncPlay, cGame::load and cGame::loadTrack; the PSP syncPlay calls sceKernelCheckCallback there. Declared in include/synctask.h.
- `func_00153688` (be/beintmission): `cBEMissionInterface` method taking (profile, character, peak); adds up the collectibles that career has at the peak's locations. It carried the name of `getCurrentCollectForPeak(int, eBEPeakID)`, which belongs to 0x001535C0 (the one that looks up the profile and character itself). Not in the PSP build.
- `0x002B3A98` `func_002B3A98(void*)` (sound/musicsys): given `&cSSXAudio::Unknown118`; resumes the music if the object has something at +0x408 (calls func_002B2070 on it). `cSSXAudio::ResumeAudio` calls it.
- `0x002B11B0` `func_002B11B0(void*, int)` (sound/speechsys): given cSSXAudio+0x5560 and an index; calls func_002B0320 on that slot of the pointer array at +4. `cSSXAudio::ResumeAudio` calls it with 0.
- `0x002A39E0` `cSSXAudio::func_002A39E0()` (sound/ssxSpeech): called at the end of `cSSXAudio::StartEvent` when the game path is single event or multiplayer; queues speech through the object at 0x5560. The PSP StartEvent has no counterpart call.
- `0x002A4550` `cSSXAudio::func_002A4550()` (sound/ssxSpeech): clears the speech words at 0x5740-0x5788.
- `0x0019FD58` `func_0019FD58`, `0x002EC418` `func_002EC418`, `0x002F0548` `func_002F0548`, `0x0038AE60` `func_0038AE60`: were named after PSP-only classes (cPSPGraphicsMan::ResolveCharModel, cPSPLensFxMan, cPSPVisualEffectsMan and cPSPBezierMan constructors). Those classes are the PSP platform layer; the PS2 build's classes are cPS2... (its type names include cPS2GraphicsMan, never cPSP...). The functions may be the PS2 counterparts, but the PS2 class names need their own evidence.
- `D_004A3EE0` to `D_004A3EEC` (small data): the four polynomial coefficients of EA::Math::fATan (0.1677023, 0.0676585, 0.052005, 0.0549847).


- `0x00190A08` `cFEStateRiderBio::func_00190A08()` and `0x00190CD8` `cFEStateRiderBio::func_00190CD8()` (fe/festateriderbio): called at the end of `onCreateScreen` to fill the screen.
- `0x004A1A70` `D_004A1A70` (int, gp-0x1680): the sound options screen shows its in-game group and item 7 when it is 1, and the front-end group otherwise (cFEStateOptionsSound::onCreateScreen).
- func_002A4040 (cSSXAudio member, sound unit): called by cSSXAudio::RestartEvent after ResetAudioVariables, before PlayHistoryExists and PlayHistoryAdd (both named from the PSP build on 2026-12-03); returning nonzero skips the rest.
- `0x00266DF8` `func_00266DF8(void*)` and `0x004A33F4` `D_004A33F4` (gp+0x304): cGameComm::displayError passes the global to the function when it is set (the PSP calls stopSyncInput at that point).
- `0x00266D58` `func_00266D58(void*, unsigned int)` and `0x00266E30` `func_00266E30(void*)`: called on `D_004A33F4` by fe/debugfe func_0017D0A8 once its network channel is up, the first with the local address (VoIP setup, by their place after online/voipman). Declared in online/voipman.h.
- `0x00266E88` `func_00266E88(void*)`: called on `D_004A33F4` by cRealFE::loadStartState (after an online race) just before func_00266DF8; stops the VoIP session if the object has one (func_003F6B50, then clears +0x4). Declared in online/voipman.h.
- D_004A11C8: small-data instance pointer of an unnamed back end interface (by its place in cBELibrary::~cBELibrary, slot 9 of eBE_Interface; slot 13 was cBERewardInterface::instance).
- `func_00136F30__14cWipeoutMotion`, `func_00137138__14cWipeoutMotion`: called first by cWipeoutMotion::step and
  ::resolve, and do nothing unless UseBoardOrientation is set. The first moves the loose board (gravity, drag,
  rotation by BoardAngVelocity); the second collides it with the terrain. The PSP inlines a loop over the yardsale
  items there (cYardsaleItem::stepMotion / resolveMotion), so these are likely the PS2's single-board versions; no
  PSP name.
- `cWipeoutMotion::updateBoardSphereTree()` (0x00137550): a PSP method name with no out-of-line PSP copy; placed
  by what it does (it fills BoardSphereTree from the loose board's pose) and its one caller, func_00137138.
  MS_Air. No PSP counterpart found.
- `D_004A4C8C` (float, .sbss): cFinishLineControl::gainFocus goes straight into the finish stance only when the
  rider's speed is at most this value. Uninitialised, so it is set at runtime (the PSP compares with one of its
  cfm_sav tunables at the same point).
- `cWipeoutMotion::func_00136D40(const t4Vector&, const t4Vector&, const tPose&)`: sets the rider's BoardOrientation
  and UseBoardOrientation, the board's velocity and angular velocity, and removes the ground-normal part of the
  velocity on the ground. The PSP has throwItem(const t4Vector&, const t4Vector&, int) here (a yardsale item
  index), so the PS2 version is the board-only form under another name.
- bx/math3d: `func_0031B6C8` (matrix inverse: det4x4, adjoint, scale by 1/det with VU0),
  `func_0031B7A8` (matrix to quaternion, the rotation part of the matrix-to-pose conversion, declared in bx/math3d.h; the tPose(const t4Matrix&) ctor at 0x31B748
  copies row 3 and calls it), `func_0031B9B0` and `func_0031BB30` are now tquat::rotateto and prerotateto (rotate/prerotate inlined) and `func_0031BCB0` is tquat::slerp(float, const tquat&) const, named from the PSP.
- ai/control/prewindcontrol: `D_0043D788` is a table of tAIAnimID (rows of 5 ids, 9 rows) that cPrewindControl::setupPrewind takes on
  the PS2; update and gainFocus pass it.
- visualfx/transitionman: `D_004A3B1C` is the small-data word cTransitionObj::operator new returns when all four buffers
  are in use (zero in the data; the PSP asserts there, then loads a global too).
- `0x001567B8` `cBEProfileLib::func_001567B8(int)`: calls func_00151600(record, index, argument) on each of the ten character records of a profile row (cBELibrary::newProfile passes 1; loadData calls it too).
- `func_0028F2C0` (cSSXAudio member, sound/ssxMusic): cReplay::stopReplay calls it when leaving a normal (not auto or instant) replay.
- ai/control/handplantcontrol: `D_00459FC8` is [eHandplantMode][eHandplantType] pairs of (tAIAnimID, int unknown); gainFocus reads
  the animation id.
- replay/playbackman: `kPlaybackPath` (directory string pointer) and `D_004A3418` (path format pointer), used by the cPlaybackMan constructor to open playback.big.
- `D_004A3AFC` (visualfx/splashfx.h): state of the effects' random stream used by the inline `FXRand`.
- `func_003E1530(handle)` (EA STREAM library, declared in world/streamman.h): cStreamMan::update treats nonzero as the queued file being finished.
- `func_0014ABE0` (called by the cBELibrary constructor between the score and mission interfaces' getThis): creates a back-end interface the PSP build doesn't have (probably the extra eBE_Interface entry 9).
- `0x001E3408` `func_001E3408()`: cOVTemplate_PauseMenu::onUpdate pulses the NewMail text while it returns more than 0.
- fe/festateprofile: `D_004A19D8` is cleared by `cFEStateProfileLoad::updateDone` before it pushes the title screen (the PSP clears a byte flag there).
- `cCrowdSys::func_002A6F38()` (sound/crowdsys) and `cSSXAudio::func_0029F5E0()` (sound/ssxSpeech): the first and last calls of `cSSXAudio::InGamePurge`. func_002A6F38 frees the crowd instances and files; it is a cCrowdSys member (cSSXAudio's first base, at offset 0): `~cCrowdSys` calls it too, as it does `func_002A7718` (now `cCrowdSys::func_002A7718()`, was a free function taking cSSXAudio*).
- be/beintplayer: `0x00147908`, `0x00147980`, `0x00147A30` (cBENewPlayerInterface, unnamed): the rider's character's message list (cBEProfileLib 0xE38, returned to fe/messagecenter), a test of one of its 256 flags (0xF08) and a setter for one.
- be/beintplayer: `0x00146F88` `cBENewPlayerInterface::func_00146F88(int rider)`: the rider's name. In a network game riders 0 and 1 use tBENetworkDB Unknown488/Unknown498 (swapped between host and guest); an empty name gets the language's default (PLAYER/JOUEUR/SPIELER/JUGADOR n). No PSP or July 17 name found.
- _Unknown/func_001523E8 (cBEProfileLib): `0x001523E8` `cBEProfileLib::func_001523E8(eBEPeakID peak)`: whether mVisitLocFlags has any bit of the peak's location mask. Called by cBENewPlayerInterface::hasVisitedPeakWC.
- `func_0022D390__11cSectionMan13eBELocationID` (main/sectionman): isLoaded(location) && mbLocationIsActivated. PS2 only.
- `func_0022E118__11cSectionMan13eBELocationID` (main/sectionman): when the race's game path is 0, activate(location, kSMMode_Freeride) and sets mModeReset. PS2 only.
- `func_002A0A30__9cSSXAudioP6cRiderT1ii` (sound/ssxSpeech, cSSXAudio member): cRider::flagEventBump/flagEventBumpKnockdown call it with (bumper, bumped rider, 1, knockdown) and flagEventPunch/flagEventPunchKnockdown with (puncher, victim, 0, knockdown); no PSP counterpart.
- render/particle: `gBlendTable` (named from the July 17 particle.cpp assert and the PSP DWARF, int[3] there; retail has a fourth 0) is the sDrawState blend mode for each emitter BlendMode.

- `func_002A4168__9cSSXAudio`, `func_002A41D8__9cSSXAudio` (sound/ssxAudio): tests used by cSSXAudio::PartialRestart; either one passing lets it replay the restart sound.
- `D_00440F68` (fe/festatecharselect): char[10] {4,0,8,5,9,6,7,3,2,1}, the character ID at each place in the character select names menu (cFEStateCharSelect::onWidgetCreate).
- `func_001D4F90__19cFEStateRewardsRoomiP8cUIThing` (fe/festaterewards): called by onWidgetCreate for the "txtmdl_0".."txtmdl_5" widgets with a reward type; reads the user's owned-reward count for that type from the reward interface and writes it as text.
- fe/festateoptions: the options screen methods vibratePad, displayPadConfig, updateWidget and saveOptionPrompt are PSP names placed by body.
- `D_00440FA0` (fe/festatecharsetup): const char*[6] {"pic1".."pic6"}, the character picture widget names of cFEStateCheatCharSelect::onWidgetCreate.

- `D_004A5950`: a tAnimID that means no animation (cRiderAnimBase::getAIAnimFrame compares it as a word).

- `D_004A3488`: 4, the bytes cScriptMemOp keeps in front of each block for its cScriptHeap pointer.
- network/gamecomm: `D_004A3ED0` (int) makes `cGameComm::checkActive` set mCheating[0] = 1 and show the network error.
- be/beintbagt: `getUberCycleAnim` and `getUberName` take their names from the PSP order after `getUberAnim`; each reads the same field of the variant as the PSP body (+2, +4). `chooseUberVar` matches the PSP body (-1 with no variants); the PS2 one drops a bool argument. The other new cBEBAGTInterface `func_` members have no PSP or July 17 counterpart (checked both).
- be/beintbagt: `kGrabDB` (named), the grab table cBEBAGTInterface::getGrabAnim reads (0x14-byte entries, an unsigned short animation first); the PSP has two (one per stance), seven entries each.
- be/beintreward: `D_004C3E98`, the cBERewardDB that cBERewardInterface::getDB returns.
- be/belibrary: `D_00440F00`, ten tBEStatDB (all zero) that cBELibrary::loadData adds 5 to for each character's starting levels. No PSP name found.
- sound/bankmonitor: `D_00483B48` is the vtable cBankMonitor's constructor stores, so probably `_vt$12cBankMonitor`. The cBankManager and cStreamSys constructors store it too, where their C++ (counted as matching) stores the derived classes' secondary vtables (`_vt$12cBankManager$12cBankMonitor`, `_vt$10cStreamSys$12cBankMonitor`); naming it would turn both into 98% partials. Settle the constructors first.
- main/gamestate: `D_004A2C68` (gp-0x488) is now `cGameState::mpGame` (PSP static name; the inline base constructor clears it).
- `0x004A1260` `gNextEarningsLimit` (int, gp-0x1E90), `0x00440F48` `gNextCollectiblesLimit (was D_00440F48)` and `0x00440F58` `gNextBigChallengesLimit (was D_00440F58)` (int[3] each): the next earnings, collectibles and big challenge medal levels that clearUserAwards works out (statics in the PSP build too, unnamed there).
- util/bxps2memcard: `func_002C53E0__11cPS2MemCardiPUs` (int device, unsigned short* text), a cPS2MemCard member that writes a device's status line (card state in Devices[device]). cPS2MemCard::GetStatus(unsigned short*) calls it with the current device (0x0C).
- `0x004A2C70` `cGameModeHandler::pManager (was D_004A2C70)` (cGameModeMan*, gp-0x480): a second pointer to the game mode manager, set by cGameModeMan::getGM next to _12cGameModeMan$instance (0x004A2C6C); cGMFreestyleHandler::getHeatScore reads iHeatNum through it.
- `0x00246278` and `0x002464E8` (cGameLoadState methods taking the widget): onWidgetCreate calls 0x00246278 for game path 2 (a multiplayer match) and 0x002464E8 otherwise.
- bx/memman: `D_004A3E84` (int, 0 in the image), the flags argument that the plain operator new (__builtin_new, __builtin_vec_new) passes to new(size, "default", flags, 0). D_004A3E88 is that "default" string.
- fe/festaterewards: `func_001D25E8__19cFEStateVideoPlayer` (no arguments), called by cFEStateVideoPlayer::onCreateScreen right after it creates the movie player.

- `func_001A0648__12cFEFlowStatec` (0x001A0648): cFEFlowState; purges, then allocates and zeroes mpValues for numStates states.
- util/bxmemcard: `func_002C4050__11cPS2MemCard`, called by the cPS2MemCard constructor (probably its member initialisation).
- `func_003AC358__16cPS2ChunkResolveP15tInstanceRecord` (world/ps2chunkresolve): called at the end of cPS2ChunkResolve::resolveInstance with the instance; resolves the instance's own DMA chains (func_003AC508 for each mesh context).
- `func_003ABF50__16cPS2ChunkResolveP12tModelRecord`, `func_003ABFC0__16cPS2ChunkResolveP11tMeshRecordP12tModelRecord` (world/ps2chunkresolve): walk a model's meshes, then each mesh's contexts, to patch the DMA chains (called from func_003ABF20).
- `func_003AC048__16cPS2ChunkResolveP18tMeshContextRecordP12tModelRecordi` (world/ps2chunkresolve): resolves one mesh context's chain and sets the VU1 microprogram calls; may insert ref tags to the shared packets D_00509400/10/20.
- `func_003AC438__16cPS2ChunkResolveP15tInstanceRecordP12tModelRecordP14tUnknownDmaTag`, `func_003AC508__...` (world/ps2chunkresolve): resolve one chain and return its end; 508 takes each pair's second block from the instance's packet data. `tUnknownDmaTag` is one DMA chain quadword.
- be/bedbprofile: `0x00151600` `func_00151600__13cBEProfileLibii` (int character, int): a cBEProfileLib member that cBEProfileLib::func_001567B8 calls on each of the ten character records of a row.
- fe/messagecenter: `0x001E39F8` `func_001E39F8__Fv`: returns the message list (tUnknownMessageList: read flags at 0xC8, count at 0xCC) that func_001E3408 counts unread messages in.
- `func_00369A78__FPC17tMdfBlendedMatrixT0iii` (_Unknown): compares two tMdfBlendedMatrix within three weight tolerances; cGraphicsMan::AddBlendedMatrix calls it.
- object/crowdman3d: the class cCrowdMan3d (named from the July 17 "!TheCrowdMan3d" assert; the PSP build has no 3D crowd) and its block tUnknownCrowd3DSection have only placeholder method names (func_00343BC0 to func_00344FF8, each described in object/crowdman3d.h). `func_00344AA0` (builds the mesh matrices) and `func_00344E18` (draws the block with cGraphicsMan::RenderModel, or slot 96 when no material flips) are still asm.
- `D_004C6310` (char[]): the static buffer `getDollarString` (fe/festatecharequip) returns.
- `0x0028E8C0` `cSSXAudio::func_0028E8C0(int code, int unknown)` (sound/ssxMusic): handles NIS and travel music codes (19 arrival, 20 travel); called by func_0028E888 with (19, 1).
- fe: `0x00441B14` `D_00441B14` (int, not small data), cleared by cFEStateLodge::onCreateScreen before it changes the music state (the PSP clears a byte at +7 of an unnamed object there).
- `0x004A4540` `D_004A4540` (gp+0x1450, main/ssxapp): set by cSSXApp::parseCommandLine to 1 when -nohud cleared cSSXApp+0x64, else 0.
- fe/festatecareerstats: `func_001F60E0` and `func_001F6490` (cFEStateCareerStats members): fill the race (page 1) and freestyle (page 2) lists; setupMenuFocus calls them.
- `0x001D2638` `func_001D2638__19cFEStateVideoPlayer` (fe/festaterewards): called by `onUpdate` once the movie has finished or a stop was asked for.
- fe (cFEStateMPCircuit): `func_001A34A0__17cFEStateMPCircuitP8cUIThing`, called by onCreateScreen with the screen's "ListBox" object.
- `0x00530990` `D_00530990`: records of 0x88 bytes per character starting with a name string (tUnknownCharacterNames).
- `0x002A41C8` `cSSXAudio::func_002A41C8(int location)` (sound/ssxSpeech): true when the location is 8, 9 or 10; the first test of func_002A4168.
- `0x002A4238` `cSSXAudio::func_002A4238(int location)` (sound/ssxSpeech): true when the location is 11, 12 or 13; the first test of func_002A41D8.
- sound/ssxSpeech: `0x002A3DE0` `func_002A3DE0__9cSSXAudioP6cRideri` (cRider*, int): a cSSXAudio member that LandedMonsterCombo calls with 8 for a local human rider; it skips replays and riders that fail func_0029F160.
- `0x004A46B8`-`0x004A46D8` (gp+0x15C8..0x15E8): the shell renderer settings edited by cShellRendererMenu (enable, model and shell texture ids, near and far planes, distance scale, depth scale and brightness, max shells).
- be/beintnewrace: `0x00145630` `func_00145630__19cBENewRaceInterfaceii` (int gameEvent, int difficulty): the last split points of a peak race event times 100; cBEEconInterface::getCashReward returns it as the cash of a medal.
- util/bxps2memcard cPS2MemCard members: `func_002C48C0__11cPS2MemCardi` (runs the card state machine from the given state), `func_002C4788__11cPS2MemCardPCcPci` (starts reading the named file), `func_002C54D0__11cPS2MemCardiPc` (copies a file slot name), `func_002C5278__11cPS2MemCard` (clears the file list), `func_002C51D0__11cPS2MemCardi` (device error result or -10), `func_002C5320__11cPS2MemCardi` (free-space field of a device entry), `func_002C53C8__11cPS2MemCardi` (device changed flag).
- be/beintreward: `0x00157EA0` `func_00157EA0__C18cBERewardInterfaceiii` (profile, character, song): sits where isSongOwned would go between isVideoOwned and isCheatCharOwned, but tests the play-list bits at 0xF78 (what getPlayList returns), not the owned bits buySong sets.
- util/bxps2memcard: more unnamed cPS2MemCard members (func_002C4290 to func_002C6CE0 range). Most store their arguments and start the card state machine (func_002C48C0) in one state; func_002C6280 disables empty slots that don't fit the free space, func_002C68C8 copies a directory entry's name, func_002C63E8 tests for a result in -9999..-10.
- `0x0028CF98` `cSSXAudio::func_0028CF98(int, int, int, int)` (sound/ssxMusic): the request line calls it with (0, 0, -1, 1) after storing the picked song at cSSXAudio+0x508; probably starts that song.
- `0x002B4978` `func_002B4978(void* music, int song)` (sound/musicsys): the request line calls it with &cSSXAudio::Unknown118 outside a game; probably previews the song.
- be/beintnetwork cBENetworkInterface: `setMyCharacterID`/`getMyCharacterID` and `setOpponentCharacterID`/`getOpponentCharacterID` (July 17 names) set and get two ints of networkOpt (0x328, 0x32C); `setMyStats`/`getMyStats` and `setOpponentStats`/`getOpponentStats` (July 17 names) set and get its two 0xAC-byte tRiderStats (0x330, 0x3DC); `func_0015C5B8` and `func_0015C5A8` return its 16-byte buffers at 0x488 and 0x498.
- fe/festatenet: `cFEStateNet` (vtable 0x0046B6F8, size 0x6D0) is a placeholder name for the base of the online screens; `func_001A8A40` pushes a popup from the bottom state of its parent chain. `cFEStateNetAccountMem` (vtable 0x004687D0) is a derived screen with no known name; its `func_001B70A8` clears two strings and `func_001B7778` passes them to func_00265F18/func_00265F68.
- fe/festatenetconfig: `cFEStateChallengeReceivedPopup::func_001B0628` is its new virtual (slot 33), the popup handler for event data 0x835; `func_001B0850(cBEInterface*, cUIScreen*)` fills the screen; `cFEStateOnlineCharacterSelect::func_001B1F18` handles popup data 0x838; `cFEStateChatRoom::func_001B2378/35B0/3760/37D8/3BF0` are popup and list handlers (3760 and 37D8 push the online character select).
- fe/festatenetconfig: `func_001B0F28(int)` returns a character's index in the ten characters at D_00440F68.
- fe/festatenetconfig: `cFEStateChallengePopup::func_001AF208(widget, visible)` shows the two arrows beside a settings list box; `func_001AF728(newRace, screen)` fills the peak, event and course texts; `func_001AF098(ranked)` sets the rule list boxes. `func_001AF930(screen)` blanks the other player's details. `cFEStateChatRoom::func_001B3BF0` refreshes the six quality icons; `func_001B3D20(item, show)` moves the highlight bar. `LobbyMan::func_0025F288(player, info)` fills tUnknownRoomPlayer, `func_0025DD08(name, int)` takes the challenged player, `func_0025DF00(name)` reports a player. `LobbyMan::func_0025F4C0(player, controller)` (0x0025F4C0) sends the challenge: it stores the player name at +0x98 and the controller at +0xA4 (called by cFEStateChallengePopup::onWidgetEvent on Submit).
- ui/uistatestack: `cUIStateStack::func_0039F698` closes the popups on top and returns the first state under them (popToFloor, 0x39F600, does the same but stops at a pop floor). `func_0039F200(cUIState*)` suspends an enabled state in mode 5.
| `func_00258C00` | `cGameComm` member: while connected with no error, counts Unknown054[0] up and sends command packet (type 3) command 2. |
| `func_00258F20__9cGameCommiUi` | `cGameComm` member: takes the AI tick and a checksum; cAI::onlineAICheck calls it once a second. |
- sound/ssxAudio: `func_00287410__9cSSXAudioi` sets controls 1, 8 and (outside WP ambience) 2 from a 0..11 setting; cFEMemCard::readDone passes iRadioBigVolume. `func_00287520__9cSSXAudioi` sets keVolumeControl_Character from iCharVolume. `func_00287558__9cSSXAudiob` turns control 2 on or off; readDone passes iUseDJSpeech.
- `0x004A19B8` `D_004A19B8`: bool that cFEMemCard::callbackReadUpdate sets just before cBE::readFromData loads a replay file back end data.

- scripter/ssxscriptengine NIS helpers (no PSP names): `cSSXScriptEngine` func_00278DF0 (sets both main lists' view), func_00278E20 (AddByVideoCategory on a list), func_00278FF8 (transfers one list into another), func_00279270 (a list's func_00277100), func_002793B8/F8, func_00279428/58, func_002794E0 (the idle lists' add by category, ready, play, reset and state), func_002796B8 (RequestScriptByIndex by master-table hash); `tNISList` func_00277100 (still asm) and func_00277248 (whether the playing head entry is a video).
- scripter/ssxscriptengine `func_0027C0A0`, `func_0027C2B0`, `func_0027C4C0`, `func_0027C6A8`, `func_0027C890` (entity, variation): return `entity->GetHeader(variation)`; each sits just before one typed GetSSX...Header(entity) getter, so probably its per-variation overload.
- util: `0x002C25F8`-`0x002C2E40` are unnamed 16-bit string helpers and the allocator, mutex and memory functions of two C function tables (`func_002C2BD8`, "GAMELINK data"; `func_002C2E78`, "ISTR data"). `TIMER_gettick` is an unnamed library function in the first table.

- `func_003739D0__19tUnknownBezierCache` (0x003739D0, render/beziercache): called by cPS2BezierMan::Reset on the cache at 0x10; clears and re-indexes its arrays.
- `func_003737D0__19tUnknownBezierCache` (0x003737D0, render/beziercache): frees the cache's seven sets of three per-level buffers.
- `func_00373C28__19tUnknownBezierCacheRC8t3VectorPA3_A3_CfT1R8t3Vector` (0x00373C28, render/beziercache): a bicubic patch point from (u^3, u^2, u), the four 4x4 coefficient matrices (three components each used) and (v^3, v^2, v); constant terms are 1. Reads nothing through `this`, so it could be a static or free function; the parameter types are inferred.
- `func_00373EA8__19tUnknownBezierCacheRC8t4VectorPA3_A3_CfT1R8t3Vector` (0x00373EA8, render/beziercache): the same with four-term u and v. Same caveats.
- `func_00374298__19tUnknownBezierCachePC12tPatchRecordP8t2Vectori` (0x00374298, render/beziercache): writes a level's grid of texture coordinates interpolated between the patch's four corners (0x20-0x3F).
- `func_00374440__19tUnknownBezierCachePC12tPatchRecordP8t2Vectori` (0x00374440, render/beziercache): writes a level's grid of light map coordinates over the patch's start and size (0x10-0x1F).
- cAttachedEmitterFX (visualfx/attachedemitterfx, the retail allocation tag "AttachedEmitterFX"; cRider+0x88C, cFERider+0xC70): `func_002F18D8` (take a type table reference, clear the slots), `func_002F19F0(cAnimModel*)`, `func_002F1A00`, `func_002F2088` (render), `func_002F2130(type, value)` (start an emitter), `func_002F2218(slot)` (delete one), `func_002F2268`/`func_002F2280(slot)` (set/clear the emitter word 0x204), `func_002F2298`/`func_002F22B0(slot)` (disable/enable it), `func_002F22C8` (bone lookup). `func_002F1A08` (above) takes the same object, so it is probably its update method. `func_002F17D0`/`func_002F1810` load and free the 20-entry emitter type table `D_004A3BB0` (reference count `D_004A3BB4`); `func_002F83B0` and `func_002F9838` fill it.
- animation/gameanimmap: `cGameAnimMap::func_00315070(tAnimID)` returns the name (`cGameAnimMap::GameAnimNames`) of the first slot mapped to the animation, or `D_0048A4C0`; `tUnknownAnimFlags::func_003159B8/E8` move/test a bit of two 64-bit flag sets; `D_004A5950` is the invalid tAnimID that unmapped slots hold.
- sound/crowdsys (see #40): the objects are now `cCrowdSys` (small data `gpCrowdSys`, named from the July 17 crowdsys.cpp assert; instance array at 0x18), `tUnknownCrowdInstance` (0x190 bytes, allocation tag "CrowdInstances"; `func_002A62F0` stops one slot, `func_002A6430` all of them, `func_002A6848` its main sound) and `tUnknownCrowdFileList` (up to five loaded files, `func_002A4CA0` picks one at random). `cSSXAudio::func_002A72D8` in the unit acts on the same layout: cSSXAudio does derive from cCrowdSys (its first base).
- replay/replaysaveload tail: `func_00272210`, `func_00272238` and `func_00272240` (cReplayFramePtr: return Block / Size; inline copies with no PSP name, the last two identical), `func_002718A8` (varargs, returns its first argument).
- online/sharedloginman: `SharedLoginMan` (cSharedLoginMan*), `D_004A33D8` (the cPS2MemCard it drives), `D_004A33DC` (device), `D_004A33E4`, `D_004A33E8` (sprintf format), `D_00537190` (0x40-byte string, inside the range symbol_addrs gives cCommSystem::mNetConns); the unit func_ functions are memory card request wrappers.
- fe/feboltfilemanager: `cBoltFileIndexManager` takes the retail allocation tag "BoltFileIndexManager" (single instance `D_004A1968`); `tUnknownBoltFileManager` (ten groups of 256 file slots, `D_004A196C`) owns it. Its unnamed members keep func_ names: 0019D000 unpacks a slot, 0019D140/D250 start and finish background loads, 0019D578/D738 free idle slots, 0019D8B8 loads one, 0019DF20/E070 start type 8/0xB requests in name order (qsort comparators func_0019DD10/DE18). cFE reaches it through the PS2-only inline getters getBoltFiles (descriptive names, after the member mBoltFiles).
- src/be class units: the unnamed back-end members decompiled on 2026-11-29 keep func_ names. cBENewPlayerInterface 0x146F40 sets a rider's player name; 0x1474E8-0x147758 get and set the dual shock flag, the next flag bit and the two ints at 0x14 and 0x18 of the rider's tempPlayers record. cBEProfileLib 0x1515B8-0x152368 work on the flags of its slot table. cBEScoreInterface 0x1550E8-0x155208 read an entry of an event's high score table (score, character name, user name).
- worldpainter/worldpainterquery: `tWPInGameData::func_002C0AA0(int&, const int&, float)` and `func_002C0AF0(float&, const float&, float)` move a value towards a target by a blend factor (1.0 copies it); the in-game data blend() functions are their likely callers. `D_004A53D0` is the irradiance name that lighting data starts with.
- `0x004A1244` `D_004A1244`: the name returned when an event has no high score table.
- inseq/inseq: `func_00272488(unsigned int, cScriptHeap&)` allocates from a script heap, storing the heap in front of the block; `D_004A3488` is the size of that prefix. Probably `cScriptMemOp::operator new(unsigned int, cScriptHeap&)` or a file-static helper.
- sound/speechsys: `cSpeechBank` and `cSpeechInstance` take the retail allocation tags "SpeechBank" and "SpeechInstance"; `cSpeechSys` is the owner at cSSXAudio+0x5560. `STREAM_ReleaseHoldCallback` takes its first word; `SPCH_FreeBank` (frees a bank) and `SPCH_Choose` are unnamed library functions.
- sound/streamsys: the cStreamSys per-stream calls (`STREAM_SetBigFile`..`STREAM_TimeMult`) forward to the cStreamInstance methods of the same names (`SetBigFile`..`TimeMult`; PSP names, named 2026-12-06). The sound and file library functions they use (`SNDSTRM_destroy`, `SNDSTRM_queuefile`, `SNDSTRM_status`, `SNDSTRM_modifyhold`, `SNDSTRM_vol`, `SNDSTRM_timemult`, `func_003E2CE0`, `FILE_loadbigheader`; declared in include/snd.h) and the game function `func_0028B240` are unnamed.
- fe/festateoptions: `D_004A14D4/D8/DC` are cleared by the sound, HUD and controller options ctors; `D_004A19D8` greys out two save/load entries; `func_00187D38(const char*)` checks the cheat code typed on the options keyboard and returns 1 for a good one; `cFERider::func_0019EBA0` and `func_0019E960(int, int, int)` (was cFERider_init) reset and set up a front-end rider.
- sound/ssxSpeech cSSXAudio members: `func_0029F0A0/F0D8/F128/F160` are true while the character, DJ (outside replays), PA and arcade speech volumes aren't zero; `func_002A1B58/1B88` handle in-sequence key events for a rider; `func_002A1DA0/1E20` map a rider identity or an index to flag bits; `func_002A3F90..4158` test location ranges and game modes; `func_002A4248..4368` test newRace.cGameEvent ranges; `func_002A4550/4590` clear the speech state at 0x5740-0x5818; `func_002A4718` is true when the location differs from the one at 0x5814; `func_002A4A38/4A68` test and clear the flag at 0x5818. `func_0029F2B0(identity, flag)` is a free function with a similar bit table.
- be/beintstat: the 14 `cBEStatInterface::get/setHuman<Stat>(profile[, value], character)` accessors (0x00148B50-0x00148D58) read and write `currentStat[profile][character]`. The stat part is certain; the "Human" prefix is inferred (the PSP has only the one-index `getSpeed(int)`/`setSpeed(int, int)` family, which the PS2 also has). They may be overloads of those in the original.
- network/commsystem: `cCommSystem::mNetConns` is `NetConfigRecT[10]` at 0x00536810, size 0xA00 (records of 0x100), but `D_00537190` (0x40 bytes, cleared and copied by online/sharedloginman) lies 0x980 into it, inside entry 9. Either the record count/size is wrong or D_00537190 is a field of the last record; unresolved.
- sound/ssxSpeech: `0x0029FF80` `func_0029FF80__9cSSXAudioP6cRideri` (cRider*, int): checks func_0029F0A0 and ReplayMode, reads the rider at +0x470 and +0x6C0; cRider::checkForReaction calls it with 0 after starting a reaction animation (0x13B).
- inseq/inseq raw script data helpers: `func_002743C0__FPCc` (a record's size, its first word), `func_00274D90__FPCci` (entity index in a script block: past the block header, whose size is the halfword at +2, then past index entities), `func_00274318__FPCci` (cScriptPlayerEntity::GetHeader(int) on raw entity data). scripter/ssxscriptengine's `func_0027C0C0`, `func_0027C2D0`, `func_0027C4E0`, `func_0027C6C8`, `func_0027C8B0` and `func_0027C980` (`__FPCcii`) chain them: the header of one entity's variation, one beside each typed GetSSX*Header getter.
- sound/speechsys: `D_004A37B4` ($gp+0x6C4) is the cSpeechSys instance pointer the speech code uses; cSpeechSys's first member is its cStreamSys (it was declared cBankManager**). `cStreamSys::STREAM_ReleaseHoldCallback(cMonitorInstance*)` is a monitor callback (stops the request in mData1, returns 1); `cSpeechSys::func_002B1248(cMonitorInstance*)` forwards to it.
- sound/speechsys: `cSpeechInstance::func_002B0088(index, section, languageHeaders)` reads one section of the speech config file (BIGFILE, BASEPATH and BANK keys; the file name is at `D_004A37B0`); `func_002AFD40` loads a section's speech headers; `cSpeechSys::func_002B1520(channel, id)` hands a queued request to its channel and `func_002B1758(index)` forwards to a channel. `FileParser::func_002A7C68(name)` and `func_002A7A20()` are called before the key loop. `SPCH_AddEventDB`, `func_003E2DF0` and `func_003E2EE0` are unnamed library functions (include/snd.h).
- sound/ssxSpeech: `0x002A3C00` `func_002A3C00__9cSSXAudioP6cRideri` (cRider*, int): cRider::updateFinishTest calls it with 2 when the rider finishes.
- fe/festatenetaccount: `cFEStateNet::func_001A9BC0(cScreenPopup*)` (0x001A9BC0, ~66 callers): pushes the popup on the UI state stack (via mpScreen+0xD0's stack and func_0039FAE8), or redraws it when it is already showing (sets its mIsPopup-area flags 0x500).
- online/lobbyman: `LobbyMan::mLobbyMan` ($gp-0xC8) is the LobbyMan instance, made by `LobbyMan::func_0025B650` (tag "LobbyMan", 0x300 bytes; constructor 0x002594D0); `BuddyMan::mBuddyMan` ($gp+0x238) the BuddyMan instance, made by `BuddyMan::func_00260F80` (tag "BuddyMan", 0xF0 bytes, inline constructor: 0x40 = -1, 0xA4 = 86400, 0xEC a cBXString). LobbyMan's `func_0025B800` (resets the connection state; ~64 callers), `func_0025A6F8`, `func_0025AA98`; BuddyMan's `func_00261460` (~62 callers) and `func_002613C8` (~61) are unnamed.
- fe/festatenetaccount: 0x001A8B88 is `cFEStateNet::handleEvent` (the base vtable 0x0046B6F8 and the chat room and online character select vtables share it at slot 0xC4); it was named as cFEStateChatRoom's. `func_001A8E40__11cFEStateNetiPv` (~27 callers) is the base vtable's slot 0xFC, an event handler with the same signature that derived screens also call directly. The base vtable's onInputBegin (0x44), getTextureElement (0xDC) and allocRewards (0xE4) were named as cFEStateAuthDNASError's; its eight own slots (0xCC-0x104: func_001DE868, func_001A89B0, func_001AAB68, func_001AA9B0, func_001DE870, func_001DE8A8, func_001A8E40, updateSkip) are declared in festatenetbase.h; 0x0C and 0x3C are unnamed. 0xDC/0xE4 had been named getTextureElement/allocRewards from reward-gallery vtables, but the base's bodies are screen set-up code taking only this; updateSkip came the same way and is unconfirmed (its bodies do set the buddy presence on entering a screen, see below).
- fe/festatenet*: the online base vtable is 0x0046B808 (`_vt$11cFEStateNet`); 0x0046B6F8 is `cUnknownFEStateNet46B6F8`, an unnamed class between it and cFEStateNetAccountMem (constructor 0x001ABF70, destructor 0x001DE918; overrides onCreateScreen, func_001DE870, updateSkip).
- fe/festatenet*: slot 0xEC is `bool func_001DE870()` (was named purgeRewards from the reward galleries, but it returns a value): true in cFEStateNet, false in cUnknownFEStateNet46B6F8 (the Blank screen) and cFEStateAuthDNASError. The base updateSkip sets the buddy presence to (1, 0) when it is true and (0, 1) when false.
- online/lobbyman: `BuddyMan::func_00262768(int, int, const char*, const char*, const char*)` (0x00262768) sets the buddy presence: when connected it puts the two numbers and up to three strings into a tag field and sends it (BuddyApiPresInit/1548/1578, func_002628C0, BuddyApiPresSend). Screens' updateSkip pass (1, 2) lobby menu, (1, 3, room name) chat room, (1, 7, LobbyMan+0x98) the screen with vtable 0x00468E38 (0x001AEBF0, class unknown; constructor 0x001ADDD0), (1, 8, name) challenge received popup. Every caller first runs the same inline "make sure the buddy manager exists and is connected" sequence.
- input/ps2pad: `func_00326D60(cPadDevice**, int)` (0x00326D60) creates up to two PS2 pads (tag "PS2Pad", 0x180 bytes, cPS2PadDevice(index, 0)) into the array and returns how many; cPadCache::init calls it.
- input/ps2pad (include/libpad.h): the Sony libpad functions cPS2PadDevice::sampleButtons and setActuator call: `func_003FF708` (opens the port), `func_003FFBC0` (pad state), `func_003FFFA0` (mode info), `func_004000D8` (sets the main mode), `func_00400490`/`func_004004F0` (pressure mode check/enter), `func_003FFCD8` (request state), `func_003FFD60` (actuator info), `func_00400250` (actuator alignment), `func_003FFA58` (reads the pad data), `func_00400190` (sets the motors). Checked PSP + July 17, none found (PS2-only Sony library).
- Leads from the July 17 prototype (disc_july17, which keeps its ELF section headers, so every .gnu.linkonce function and vtable has its name and address in `readelf -S`): LobbyMan.cpp asserts `!mLobbyMan` and `!mBuddyMan`, so the instances `LobbyMan::mLobbyMan`/`BuddyMan::mBuddyMan` are probably `mLobbyMan`/`mBuddyMan` (static or class member, not yet decided). Its buddy code prints "PRES: buddy=%s, show=%d, prod=%s, pres=%s, lang=%s", which fits BuddyMan::func_00262768's tag fields. Its source files include festatenetmessenger, festatenetchallenge, festatenetlobby and festatenetmainmenu, which aren't split out yet.
- render/bxps2tex: `tUnknownTexMemMan` (two inside cPS2TexMan, at 0x1F60 and 0x4350) manages texture memory in 0x1C-byte blocks; its methods and the unnamed cPS2TexMan methods keep func_ names. `func_003667F8` (finds a free block by size), `func_003660A8` (puts a block on its size-class list) and `func_003668F8` (frees the cheapest single block) take the size class from INLINE_intlog2 (`plzcw`); `func_003669F0` frees the cheapest run of neighbouring blocks. Both weigh blocks by `D_0053AB80` (tUnknownTexUsage[2000], per texture ID: last frame used and use count). cPS2TexMan `func_00367DB8` (render-target packet: FRAME_1/SCISSOR_1/XYOFFSET_1), `func_00367F18` (fills a texture with a colour sprite), `func_00368170` (uploads each mip level) and `func_003684F0` (uploads the clut) build GS DMA packets. `func_00368970` binds a texture to GS context 1 or 2 (TEX0/TEX1/MIPTBP1/MIPTBP2, or only TEX2 when it is already bound). The file-local `texLevelSize` helpers (no source name) give a level's page-rounded size in GS memory. `D_0044B200` is the data of the DMA packet that `func_00368138` references.
- fe/ovstatehud: overlay states with unconfirmed class names, by retail vtable: `cUnknownOVState473ED8` (screen 70peakchal_results), `cUnknownOVState473E00` and `473D28` (screen finishov), `cUnknownOVState473C50` (screen 109MultiplayerStandings).
- be/bedbbolt and be/beintbolt: cUnknownBoltDB is the character bolt-on table object at `0x004A6750` `D_004A6750` (neither the PSP build nor the July 17 section names have the class; member names mTotalNumCharBolts, mNumCharBolts and mpCharBolts are from the prototype's assert strings). cBEBoltInterface is named from the prototype's "BEBoltInt" tag. Their methods keep func_ names.
- fe/festatenetcreate: the func_ members of cFEStateCreateStep1/Step2, cFEStateCreateDuplicate and cFEStateNet (func_001A98B8 masks a string with '*', func_001A9930) are described by the comments in their headers; `LobbyMan::func_0025B9C8` submits a tUnknownNetAccount.
- fe/festatecharequip: `cFEStateCharEquip`'s unnamed methods keep func_ names. `cAptFE` holds two front-end riders at 0xB0 (`cFERiderManager`, `getHuman(i)`) and the bolt file manager at 0x1A70. `cBEBoltInterface` is BE interface 9 (`func_0014AD28` returns the career record, `func_0014B560` an item's price). Interface 9 also has `func_0014AEA8(profile, category)`, `func_0014AFB0(profile, category, item, flag)` and `func_0014B478(profile, category)` (the outfit's total cost, used for the polygon bar); the career's bolt slots are looked up through `Unknown288`. `cUnknownBoltDB::getBolt` is an inline with no source name. `func_0019AD18(delta)` scrolls the six visible rows by delta (refilling them all when it is beyond 6); `D_00441218`/`D_00441230` are the six rows' text and icon widget names, and `D_004A11E0` is the folder whose opening moves the camera.
- fe/festatecharequip: `cFEStateCharEquip`'s unnamed methods keep func_ names. `cRealFE` holds two front-end riders at 0xB0 (`cFERiderManager`, `getHuman(i)`) and the bolt file manager at 0x1A70. `cBEBoltInterface` is BE interface 9 (`func_0014AD28` returns the career record, `func_0014B560` an item's price). Interface 9 also has `func_0014AEA8(profile, category)` and `func_0014AFB0(profile, category, item, flag)`; the career's bolt slots are looked up through `Unknown288`. `cUnknownBoltDB::getBolt` is an inline with no source name.
- render/ps2graphicsman cPS2GraphicsMan: `PlatformUploadTextures` copies the 2000 words at 0x3838 over those at 0x18F8; `func_003826E0` sets the current entry at 0x5A90 from 0 to 1 and is 0 in any other state; `func_00382730` is true while 0x5A8C is 0; `func_00382740` calls func_00382760; `SetLensFXCallBack` stores two words at 0x6D0C/0x6D10; `update` calls func_00369FF0.
- fe/ovstatemap: `cSSXAudio::func_0028F5B8` / `func_0028F678(int)` are called as the world map gains focus and closes; `D_004A26E8` is the transport overlay's screen name.
- sound/ssxMusic: the unnamed cSSXAudio music helpers declared under "Music helpers" in sound/ssxaudio.h; `cMusicSys::func_002B3AC0`, and vtable slot 4 (+0x20, `unknownSlot4`), which sends a music event.
- fe/festatecharsetup: `func_00183DE0__17cFEStateUberTrick` (the uber trick screen's list setup; it had been named cWScriptMan_checkGate, which is wrong: it is called by that screen's onGainTransition and buy popup), `func_00183B08`/`func_00183C08` (show the "choose" or "custom" help), `func_00184780` (shows btext5 and ps2sq), `func_00183D08` (sizes a bar picture from its cTextureElement).
- fe/festateruleselect: `cFEStateBraggingRights::func_00194440(cUIState*, unsigned int)` handles popup 0x838 on the online path.
- render/ps2graphicsman cPS2GraphicsMan: `func_0037BD98` (11 ints/bools) sets the display up from one tDisplayMode's values (SetDisplayMode(int) passes the mode's 0x80-0x98 words, 0, two flags from 0x9C and 0xA0); `func_0037D090` forwards a texture's TEX1 filtering to cPS2TexMan::func_00369130. render/bxps2tex cPS2TexMan: `func_00367BC0(int)` frees a texture's slot, memory blocks and data (cPS2GraphicsMan::RemoveTexture).
- main/memcard: `cMCOverlayManager::func_0023D7A8` is true when the last device state, ignoring bits 4 and 0x10, has an error that has not been acknowledged.
- inseq/inseq: `func_00272530` and `func_00272550` (FPv) forward to cScriptMemOp::operator delete and have no caller; `cScriptPlayerEntity::func_00274358` reads the current variation length in frames from the raw data.
- fe/festatenetcreate (group 2): the unnamed methods of cFEStateLobbyMenu, cFEStateLogin and cFEStateNetCreateRoomPopup declared in fe/festatenetcreate.h, cFEStateNet::func_001A9150 (makes the keyboard popup),. Also the second batch of cFEStateCreateStep1/Step2 methods, and the LobbyMan methods func_0025B6D8 and func_0025BF18.
- fe/debugfe lobby handlers: the unnamed cDebugLobbyScreen methods (0x0017D688 is `update`, the class's vtable slot 2) and the LobbyMan methods they call, declared in online/lobbyman.h.
- fe/debugfe: `cDebugMenuScreen::func_0017D0A8()` (a member that ignores `this`, which update passes in a0; network setup run from cDebugMenuScreen::update: connects to the other 10.10.53.x test machine and starts cGameComm), `cDebugLobbyScreen::func_0017DA30(int)` (keeps a lobby result at 0x1C14 and moves the waiting page on) and `D_004A4E90` (the live cDebugLobbyScreen, set by its constructor, cleared by its destructor).
- fe/festatenetconfig (batch 2026-11-30): cFEStateChallengePopup (vtable 0x00468E38; name from its allocation tag at 0x00462AE8, also a July 17 vtable) - func_001AF3E0 is its new virtual slot 33 (popup handler for data 0x835), func_001AF688 sets up the challenge-options text, func_001AEC60(int) unread. cFEStateOnlineCharacterSelect: func_001B1760(int) shows the opponent character name, func_001B1B10(int, int) refreshes all 30 entries. cFEStateNetConfig: func_001B4198 sets 0x708 to 6; func_001B4C00/4C40/5CF8 are popup handlers, func_001B5268(int) restarts the config list. cFEStateNetAccountMem (probably the July 17 cFEStateNetAccountMem, not confirmed): func_001B77A8..7C70 advance to a func_001B70D0(step) according to SharedLoginMan->State. tUnknownDNASAuth is the object cFEStateAuthDNAS owns at 0x6D0 (dtor 0x002561E0, in online/dnasman; no source name in the PSP build or July 17). LobbyMan func_0025E6D0(name) and func_0025FB58(name, ctrl) take the challenged player's name.
- main/loadscreens: `cSSXAudio::func_0028FA98(float)` is called when the game load screen is purged. `cAppMan::Unknown038` reads like the load progress (100 = done).
- render/ps2graphicsman cPS2GraphicsMan: `loadexecpurge` (vtable slot 119) disables and removes the GS interrupt (cause 2) and DMA channel 0 handlers whose IDs are at 0x5AC0/0x5AC4; perhaps the PSP's loadexecpurge, but the slots between 114 and 120 can't be placed.
- fe/festateruleselect: `cFEStateBraggingRights::func_00193DE0(player, option, value)` / `func_00193F38(player, option)` set and read a screen option in cBERules::mRules (rows 0-2 and 7 belong to the other player); `func_00194080` plays the frame that fits who has confirmed; `cBraggingRightsMenu::func_001927B0` recolours its list boxes.
- fe/fepopup cScreenPopup: `func_001C8EF0(tPopupElement*, t3Vector&, float, bool)` is the unwrapped form of
  getTextBoxWrapSize(tPopupElement*, ...); `func_001CA0F0(int, bool)` sets option text n static and turns on its static
  colour. Neither has a PSP counterpart.
- fe/festatenetaccount: `cFEUseExistingAccount` (vtable 0x00469068) and `cFEStateSelectPersona` (vtable 0x00468F50) are named from their allocation tags; their unnamed methods keep func_ names (see fe/festatenetaccount.h). `cFEStateNet::func_001A9090`/`90F0`/`9150` open a keyboard popup under a char, wide or string-ID title (func_001A91B0 makes it). `cPopupInfo::func_001C5878` sets one option's confirmation. `cUIStateStack::func_0039FAE8` is what func_001A9BC0 compares a popup with before pushing it.
- online/lobbyman: the account screens' requests keep func_ names: `func_0025C3F8(accountName)` (mail the account), `func_0025C1E0(email)`, `func_0025C610`, `func_0025B6D8(int)`, `func_0025D1B8(persona)` (submit a new persona), `func_0025D428(index)` (delete one), `func_0025CD28`. 0x48/0x4C are the account name and password; 0x6C/0x70 the persona count and names.
- render/ps2graphicsman cLineBuilder: `func_00384DC0()` pads the packet to a quadword and writes the open strip's VIF/GIF tags (vertex count from 0x10); `func_00384FD0(const tUnknownLineVertex&, const t4Vector&)` writes one vertex's RGBAQ, ST and XYZ; `func_003850A8` starts a strip (reserving the packet header on the first one, closing the previous strip). cPS2GridMesh: `func_00385A38(short*, int, const t3Vector&)` packs a vertex with PackScale; `func_00385BA0(short*, int, const t2Vector&)` packs a UV as 4.12 fixed point. `func_00385EB0(int numStrip, int stripLen)` sets up the strips' DMA tags (it writes 0xC-0x18C of the mesh) and returns the size of one packed vertex buffer; `func_00386128(int numStrip, int stripLen, tUnknownGridStrip* strips, char* mem)` points one strip array's Verts/Uvs/Colours into a buffer. Both are called only by the constructor; the PSP's cPSPGridMesh has neither (checked PSP + July 17).
- render/ps2graphicsman: `func_003825C0`/`func_00382650` are the GS (cause 2) and DMA channel 0 interrupt handlers (AddIntcHandler2/AddDmacHandler2 in func_00375A40, arg = the graphics manager); cPS2GraphicsMan `func_003825F8` counts GS interrupts and moves state 4 (0x5A8C) to 5 after Unknown5AB8 of them, `func_00382688` moves state 1 to 2 and 3 to 4; both signal SemaId (0x5AC8).
- render/ps2graphicsman cPS2GraphicsMan (opus-1): `func_0037CBC8` passes a texture id and a value to cPS2TexMan `func_003691B0` (its own _Unknown unit), which sets bits 35-36 of the texture's register word at Info+0x38; slot 115 `UpdateFullScreenEffects` resets entry index of three tables through `func_0036ABA0` (0x6C64, 32-byte entries, defaults plus cDepthFog::m_Colour), `func_00390458` (0x6CA4, six floats) and `func_0036C740` (0x6CD4, seven floats); slot 116 `RenderFullScreenEffects` saves Unknown6AF0 and the scissor as entry index of the arrays at 0x5930/0x59B0 and sets the count at 0x59C0 to index + 1; `func_0037E120` writes a VU packet (DMA cnt, the matrix unpacked to VU memory 0, flags, then the free functions `func_0037E040` for an optional second matrix and `func_0037E098` for three rows and ten quadwords when flags bit 0 is set).
- render/ps2graphicsman cPS2GraphicsMan (opus-1): `func_0037BC40` returns the GS memory, in 256-byte blocks, that two frame buffers and a z buffer of a size and set of PSMs take (EnumerateDisplayModes prints it in k); slot 101 `SetShadowCharMatrices` writes a DMA ret packet with a matrix and two vectors and points the current draw state at it; `func_0037D668` (no callers) writes an A+D packet setting FRAME_1 or FRAME_2 with an FBMSK.
- render/ps2graphicsman cPS2GraphicsMan: `func_00376938(float, float, float, float)` clips a viewport window to the screen and stores it in whole pixels as Scissor (0x5900, four halfwords X/Y/W/H); `func_0037D968()` is called by SetViewportZBias while Unknown6B90 is 0. render/ps2defermanager cPS2DeferManager: `func_00364B88(const tUnknownScissor&)` finds the scissor in its table at 0x6AED4 (count at 0x6AED0) or adds it, and makes it current (Unknown69CC4).
- `func_001CED90__Fiiiii` (fe/festaterewards): (user, character, peak, trophy type, event); returns the medal level that updateBigArt uses to pick a picture, or -1.
- `func_0019DA10__23tUnknownBoltFileManageriPCciii` (fe/feboltfilemanager): requests a file for a character (group, name, 9 or 10, 1, 0) and returns the slot index.
- render/ps2graphicsman cPS2GraphicsMan: `func_0037BD38(int, int)` whether a GS z buffer format suits a frame buffer format (32/24/16S with Z32/Z24/Z16S, 16 with Z16); `func_0037C570(const tRGB&)`/`func_0037C638()` set/get the RGB scale at 0x59EC (128 = 1.0); `func_0037DEE0`/`func_0037DF40` transform a vector by the matrix at 0x58A0 (with/without the divide by w and the screen scale/offset at 0x58E0/0x58F0); `func_0037DF88(min, max)` is the mask of projected textures that ClipBoundBox does not clip the box out of.
- render/ps2graphicsman cIrradiance (PS2 layout: ten 4-float rows): `func_00389290(const float*)` fills the rows from a table 3 floats apart (row 2 = -row 1); `func_00389558(const t3Vector&)` adds to row 0; `func_00389590(other, colour, scale)` adds other scaled by scale*colour (colour y,z,w,x scale the rows x,y,z,w); `func_00389620(other, scale)` adds other w components; `func_00389660(colour)`/`func_003896C0(colour, scale)` scale each row by the swizzled colour; `func_00389C38(const t4Vector*)` sets the default lighting set plus the light at pos; `func_00389CB8(const t4Vector*, float)` adds the lights around pos (large, not decompiled). `func_00389308(scale, x, y, z, const t3Vector& colour)` adds a light of colour from direction (x, y, z) weighted by scale to every row (3x^2-1, x^2-y^2 style terms: spherical-harmonic-like; not decompiled); `func_00389520(const t4Vector& dir, const t3Vector& colour)` calls it with scale 1 (cRider::SetRiderLights calls it per light). PSP and July 17 checked: no names.
- render/ps2graphicsman cPS2GraphicsMan: `func_00383770` flushes the cache and calls `func_00383808` (8 ints) with the values at 0x5A84 (<<5), 0x5A30 and 0x5A3C; `func_00386D10`/`func_00386DD0` draw each tUnknownStrip of 2+ vertices through `func_00387EC0` (one strip; 0x387EC0 is not decompiled), with shared or per-strip floats. Globals `func_0038A530`/`func_0038A618`: direction, distance and 1/distance from a point to a tLightRecord within its range (the first also gives how much the light faces the point).

- animation/gameanimmap: `func_00314D60` (still in _Unknown) is initMap's qsort comparator; `gameanimcmphack` points at the name hashes it compares while initMap sorts. `func_003150B8(char*, ...)` is a compiled-out printf-style function that returns its first argument.
- path/pathsys: `func_0026BAA8(void*, ...)` is a variadic stub that returns its first argument.
- fe/festatenetaccount (net base helpers, 2026-11-30): cFEStateNet::func_001A89B0(state) deletes a pushed screen and shows the connection-lost popup (func_001A9930) when the connection dropped; func_001A8F98 shows it for popup 0x83E and resets the buddy and lobby managers; func_001A9890/98B0 set and get the string at 0x6C0; func_001A9A18 fills a yes/no list box; func_001AB108 shows the waiting popup, func_001AB178/AB288 the message popup for a lobby event code; func_001AB370/AB3D0 build and refresh the player-options popup through func_001AB478; func_001ABB30 reads or writes a player's messages; func_001ABC50/ABE58 call BuddyMan::func_00261EF8 with 1 or 0; func_001ABED8 shows the buddy-list-full popup. cFEStateReadMessagePopup is named from its allocation tag. BuddyMan::func_00262A38(name) searches the list at 0xAC. func_002591B8 returns a pointer into the lobby unit's data, which func_002636F0 takes.

- wscript/wscriptfunc: `func_002FEE98__FiPQ24luno9cLunoCArg` is a PS2-only script function (the PSP has no counterpart and no `cMoveNode::addDynamicParticle`). It reads a `tUnknownDynamicParticleData` (object/particlenode.h: tParticleData plus InstId, Mesh and an offset), clamps LifeR to Life and hands the data to the moving instance's `cMoveNode::addDynamicParticle(data, mesh, offset)`, which keeps it; otherwise it frees the data. Its allocation tag is "AddDynamicParticleData", so its source name was probably AddDynamicParticleFunc (not applied: a string, not a symbol).
- wscript/wscriptfunc: `func_00303D90(path)`, `func_00303DF8(mode)` and `func_00303E60(event)` compare the current race's game path, mode or event with the value a script's number stands for (IsGamePathFunc, IsGameModeFunc, IsGameEventFunc). `func_00303D88(path)` is empty and gets SetGamePathFunc's argument. No PSP or July 17 names.
- fe/festatenetaccount: `cFEStateNetMessenger` and `cFEStateReadMessagePopup` (July 17 vtable names; allocation tag "cFEStateNetMessenger") keep func_ placeholders for their unnamed methods; the declarations in fe/festatenetaccount.h describe them. `BuddyMan::func_unknownInstance()` (online/lobbyman.h) is the inline every caller expands (make the instance, reconnect, reset the lobby); no name is known. The other new BuddyMan func_ members are described there too.
- fe/festatenetaccount: `func_001A83D8` (free function) scrolls a cUITextScroll back to where it was after its text is rebuilt. `cUITextScroll::addAsciiString(const char*)` adds a string and `deleteLineByIndex(int)` drops one (called to trim old lines).

- main/crowdman2d: the class cCrowdMan2d (named from the July 17 "!TheCrowdMan2d" assert and getCrowdMan2d__C5cGame; the PSP build has no 2D crowd) has only placeholder method names, func_002292E0 to func_00229E58 (declared with one-line descriptions in crowdman2d.h). Its structs tUnknownCrowd2DSlot, tUnknownCrowd2DArea and tUnknownCrowd2DFlash have no source names. gCrowdMaterial is the tMaterialRecord it gives the crowd meshes.
- `func_002DBAC0(void*)` (visualfx/crowdrender2d, was `cCrowdAnim2D_update`): advances the 2D crowd animation object. `cCrowdSys::func_002A77C8(int instance)` (was a free function taking cSSXAudio*): a crowd instance's intensity (Unknown18C), 0 past the last instance. cGraphicsMan slot 97 (UnknownVirtual97) gives a mesh quad's corners, texture coordinates and colours.

## intersect/tree

- `func_0032DA40(int num, int* keys, int* values)`: Shell sort, largest key first, carrying the values along;
  used by `SphereTree::populateSortAxis`.
- `D_0044AF98`: its table of gap sizes.
## sound/ssxSpeech speech events (cSSXAudio; neither the PSP build nor July 17 names them)

- `func_0029F198`: the speaker bit for the language option. `func_0029F3F8`: loads the two grunt banks (0xE, 0xF).
- `func_0029F620`: 0xF, or 0xE for AI index 0.
- `func_002A0E70`, `func_002A1138`, `func_002A1280`, `func_002A1400`, `func_002A1560`, `func_002A39E0`, `func_002A3860`,
  `func_002A3708`, `func_002A34D0`, `func_002A26F0`: queue one speech request and send it to the speech library.
- `func_002A1388`, `func_002A3AA0`: monitor callbacks. `func_002A49E8`, `func_002A4A78`: post monitor callbacks.
- `func_002A19D8`: runs a speech event by number. `func_002A43B8`: runs one queued speech event.
- `func_002A1820`: 0 to 2 from how much two riders dislike each other.
- `func_002A1BD8`, `func_002A1E68`: speech event bits for a location and for a rider's placing.
- `func_002A3170`: restarts the speech state and records the current song's value.
- `func_002B1758` (cSpeechSys): declared for its callers; not decompiled here.
- camera/race/racealgorithms: `func_001635C8` (returns 0.0f), `func_001635D8`/`func_001635E0`/`func_00164868` (return 0) and `func_001635E8`/`func_001635F0`/`func_00164870` (return the splines at `D_004A4DD8`/`DDC`/`DE0` that updateAirCam and updateHalfPipeCam last evaluated) look like debug getters with no callers. `func_001673B8(void*, ...)` is a variadic stub that returns its first argument.

## fe/festateoptions (options screens, 2026-11-30)

- `cSSXAudio::func_00289DC0()` returns the speaker list entry of the current mode (cFEStateOptionsSound::updateWidget).
- `cSSXAudio::func_0029ED90(int)` is called with 1 after the game options screen changes the language.
- `D_00440FB8`, `D_00440FC8`, `D_00440FD8`, `D_00440FE8`, `D_00440FF8`: the string tables of the game options rows (label, label string, list and help widget names).
## Callees of the script functions (wscript/wscriptfunc)

No PSP or July 17 name for these; they are declared for their callers and not decompiled here.

- `func_001E3510`: called by MessageCenterFunc with the title and message string IDs, offline only.
- `cBERules::getUnknownBit6/7/8`: bits 6-8 of tBEMyRules, which IsIconEnabledFunc tests for icons 0, 2 and 1.

## main/game: cGame::purge and cGame::update (2026-11-30)

- `cGame::update` inlines the PSP update steps; their out-of-line PS2 copies are updateStreamLoading/updateUI/updateAI/preUpdateOnline at 0x00244A40 on (the game.h implementation unit, with func_00244328/30).
- `cSSXAudio::func_0029ED18()` ends the riders wipeout, uber and monitor sounds; cGame::update plays it when the network error overlay opens.
- `cOVStateManager::func_0020CA10()` (static) opens the pause menu (sends the pause command in network games); the PSP calls cAptInGameUI::pause here.
- `func_001E1458()` runs at the end of every cGame::update; its file globals include `D_004A20CC` (0x4A20CC, unsigned, 0xFFFFFFFF = none), which makes cGame::update open the network error overlay.
- cGraphicsMan `UnknownVirtual19` / `UnknownVirtual113` are called where the PSP purge calls FlushRenderer / PurgeCharModels; cRider `func_00140C80` (slot 19) is the PSP cGame::updateVibration call.
- sound/ps2soundman: cPS2SoundManager's methods are named from its vtable (0x004835F8) against cSoundManager's PSP virtual order; slot 8 is its destructor. func_002A92B8 takes a block off the unused list and func_002A92F8 gives back the lowest block. mSoundHeap is the allocation tag. snd.h gained func_003B4DD8, func_003B4FC0, func_003BC930, SNDSYS_vectortoreal, func_003B5320, SNDmemlimits and func_003B5B68.
- fe/ferider: 0x0019E380 / 0x0019E3A8 are tUnknownBoltFileManager accessors (a slot's Unknown110 / Unknown114). The cFERider methods setVisible, setCharID, init, purge and cancelAllFiles are PSP names (psp_class.py method list) placed by what each body does. 0x0019E7F0 (was named loadModels) is queueLoadExtraTextures: see the 2026-12-04 cFERider entry. cBoltOnFXInterface is named from the retail allocation tag (constructor 0x002ECA68).

## fe/ovstatehud (2026-11-30)

- `tUnknownHUDRiderPart` (0x3C bytes with its vtable pointer at 0x38; ctor 0x20EAA0, dtor 0x20EB08, vtable D_00474230): the member at 0x8 of cOVStateHUD1P::tHUDRiderInfo; no source name. `func_0020EC18__20tUnknownHUDRiderPartRC5tRectT1` (rect, area) sets its positions at 0x00-0x1C and a rect at 0x20; `func_0020EB50` loads its 11 icons and font once. `D_004A276C` counts live instances; `D_004A2768` is set while the icons and font are loaded (cleared with the last instance).

## main/gamemodehandler (2026-11-30)

cGMMPSlopeHandler and cGMMPRaceHandler (July 17 vtable names; retail vtables 0x47CE68 and 0x47CED0) take their
method names from the vtable slots. Neither the PSP build nor July 17 names these:

- `cGMRaceHandler::func_0023A4F0()` builds the computer riders' heat rosters: the player's character, two of the
  characters 10-16 and the rest of 0-9 other than the rival, shuffled.
- `cGMRaceHandler::func_0023A668()` copies the current heat's roster into the game mode manager's character slots.
- `func_0023C770(int*, int)` shuffles an int array with GMrand.
- `cGMRaceHandler::addQualifiers` is a descriptive name for an inline (retail has it only inlined into init).


## replay/playbackman playback file path (2026-11-30)

- `D_004A3414` is the sprintf format and `D_004A3430` its first string argument in cPlaybackMan::load (with the directory `kPlaybackPath`, the location and the mission ID).

## fe/ovstatenewrecord (pre-event overlays, 2026-11-30)

- `cOVState_HEAT_PREEVENT`, `cUnknownOVState472778`, `cUnknownOVState4726A0`, `cUnknownOVState4725C8`: overlay classes (all derive from cOVTemplate_Simple) named after their retail vtables; they load the screens 40race_pre, 41freestyle_pre, 50multifs_pre and 68rival_pre. Neither the PSP build nor July 17 names them; the method names come from the cUIState vtable slots.

## worldpainter/quadtree (2026-11-30)

No PSP or July 17 symbol (the retail game never builds a quad tree, so the PSP has only the readers).

- `tQuadTreeNode::func_002C16A8(key, data)` makes a node a leaf; `func_002C16B8(c0..c3)` makes it a branch;
  `func_002C1718()` clears the leaf.
- `cQuadTree::func_002C18E8(n0..n3)` frees four nodes; `func_002C1950(x, y, size, key, data)` sets the leaf of
  a square; `func_002C1A00` is its recursive part (splits and merges leaves).
- The `__9cQuadTreeUiPvfff` constructor builds a one-leaf tree; the argument order of the floats and of the leaf
  values is not confirmed.
- fe/festatenetcreate (w7 batch): cFEStateCreateStep1::func_001B9820 takes the keyboard popup text for the field it was opened for; LobbyMan::func_0025F180(room) is true for a locked room; cFEStateOnlineAgreement is the allocation-tag name of the class built by the constructor at 0x001C0418; D_004A1A60/64/68 are the other three channel-name globals (next to D_004A1A6C).
- `0x002BB318` `cWorldPainterMan::func_002BB318(unsigned int, const cBXString&)` (worldpainter/worldpainterman): has section's data loaded from the named file (calls func_002BB4D8). No PSP counterpart seen.
- `0x002BB4D8` `cWorldPainterSection::func_002BB4D8(const cBXString&)` (worldpainter/worldpainterman): starts an async load of "|" + name + ".swp".
## visualfx/boltonfx (2026-11-30)

- `cBoltOnFXInterface::func_002ECAF0` frees every slot; `func_002ECBC0(type, unknown)` returns the slot already running that effect or starts it through `func_002ECC28`, which starts it in a free slot. `tUnknownBoltOnSlot` is one slot (no source name).
- sound/ssxAudio (w3): `func_002872A8__9cSSXAudio` starts the free ride / time challenge music and speech as an event begins; `func_00289400__9cSSXAudio` posts `func_00289448__9cSSXAudio` as a monitor callback after 250 ms, which calls `cWorldTriggerManager::MonitorTriggers(true, false)`; `func_0029D678__9cSSXAudiof` and `func_002980B0__9cSSXAudio` are called by InGameDeInit; `func_0028D988__9cSSXAudioP6cRiderP13tWPInGameData` takes the surface query data in UpdateAudioWorldPainter. `D_004A3504`-`D_004A3550` are the volume scales (all 1.0) of the nine non-music, non-master controls (plus music at 0x4A3508) and of the ten character channels (0x4A352C on). `func_003B8160` sets the master volume.
## bx/ps2main: cPS2ExecutionMan (2026-11-30)

- `tUnknownVu0State` is the 0x210-byte save area at cPS2ExecutionMan +0x14080. `func_0031A308` saves the VU0 registers and `func_0031A3C0` restores them (both still asm).
- `func_0031A490(int, void*, void*)` is the interrupt handler passed to AddIntcHandler2: it saves the FPU registers and calls the function in its argument (still asm).
- `cPS2ExecutionMan::func_0031ABD0` is that function: it signals the timer thread's semaphore unless the manager is halting.
- `cPS2ExecutionMan::func_0031AC60` is the load thread: it calls the pending module's load().
- D_004A3ECC is a global copy of the load thread's id.
- sound/crowdsys: The OPTS_ methods of cSndPlayOpts are header inlines (July 17 has a .gnu.linkonce section for each). FileParser (0x2A77F8-0x2A8070) reads CROWD.INF; cCrowdSys::func_002A7468 / func_002A7678 open and play a level of options, func_002A8450 / func_002A86B8 (_Unknown) load and play a crowd file. tUnknownCrowdInstance::func_002A68B0 is the bank-monitor callback that swells the loop\x27s pitch bend.
## online/dnasman and online/usbkeyboard (2026-11-30, worker 3)

- online/usbkeyboard: `func_00266788` / `func_002667C0` create and destroy the cUsbKeyboard at `D_004A33F0`; `func_002668A8` is its per-keyboard library callback; `D_005371D0` is the library's state buffer. include/usbkb.h holds `func_003F61D0`, `func_003F62F8`, `func_003F6358`, `func_0040C7C0`, `func_0040D430`.
## online/dnasman (2026-11-30, worker 3)

- tUnknownDNASAuth: `func_002563A8` frees the two loaded files, `func_002563F8` runs the current step, `func_00256460` / `func_00256510` / `func_002565E0` are steps 1, 2 and 4. `D_004A2EE8` is the 4-byte XOR key. include/dnas.h holds the library calls `DirtyDnasInit`, `DirtyDnasUpdate`, `DirtyDnasStop`. `func_00256228` resets the object, `func_00256250` is empty (the destructor calls it), `func_00256258(unknown)` starts step 1 (loads OVERLAY.DAT) and `func_002562D0` starts step 4: it fills the tUnknownDNASParam at 0x24 (key `D_004A2ED8`) and calls the library DirtyDnasStart; func_003F3F78 returns a string copied into it.
## animation/gameanimmap (2026-11-30, worker 3)

- cGameAnimMap::func_00314F30(int sourceID, cAdfDataSource* source) maps every animation of the source to its game anim slot. 0x3158D8, 0x3158E8 and 0x3159A8 are retail's copies of the cRiderAnimBase inlines setIsFlipped, setHeadingOffset and clearGraftingMask (PSP method order and matching bodies). 0x315A00 (the unit's global-constructor stub) is still asm.
## fe/festatecharselect (2026-11-30, worker 3)

- cRealFE + 0xB0's neighbour at +0x10 is tUnknownFECamera: `func_0015E050` (in camera/camera) points it from eye to target; its first float is the field of view.
- animation/animmodel: func_0030DB90 orders two records by their first word (a sort callback). func_0030E9E0 / func_0030EB60 turn levels of detail on for one part / off for every part; the PSP names setModelPartVariant and transformHotSpot are matched to 0x30EC18 and 0x310458 by what they do (no PSP or July 17 symbol at those addresses).

## main/visualeffectsmenu (w6, 2026-11-30)

- `0x0024D6D0` `func_0024D6D0(int, ...)`: variadic, empty body, returns its first argument (probably a compiled-out debug print). No callers found.

## util/objectinterface (2026-11-30)

- `cObjectInterface::func_002D1A78(tInstanceRecord*)` passes the instance to cWScriptMan::func_0030A610 (its init script); cInstanceNode::runInitScript calls it.
## cRealFE merge (2026-11-30)

- `cAptFE` (an early PSP-mapped name) and `cRealFE` are one class, `cRealFE` (fe/fereal.h; manager ruling: the July 17 prototype has `_vt$7cRealFE` and the cRealFE inlines, and no cAptFE). Its constructor is the first function of fe/fereal (the apt/aptfe unit was merged into it on 2026-12-09).
- 0x00245730 was named `cAptFE::getControlConfig`, but it is a UI state's screen setup in a cUIState vtable (D_0047C7A8), so it is back to `func_00245730`.
- `func_003FF8F0` (include/libpad.h): pad library call that closes a port; cPS2PadDevice's destructor calls it.
- `D_004A55B8` (t2Vector, .sbss, zero): the screen point that cSplashManager drops and crystals are pushed away from (tDrop::update, tCrystal::update).
## fe/ferider: compile and render (2026-11-30)

- `cFERider::func_0019ED80()` runs once the models and textures are loaded: hands the texture references to the graphics manager, compiles the model, creates the front-end `cRiderAnim` (animation 0x1B2), poses both parts at the identity and fills the bone map. Now `compileModel__8cFERider` (2026-12-04 cFERider entry).
- `cFERider::render()` is the PSP name, placed by what it does. `cGraphicsMan` slot 69 is named `SetIrradiance` (PSP method name) from the same use.
- `cGraphicsMan::func_00369690(int, const tTextureRef*)` copies that many texture references into mTexRefs and sets mNumTexRefs (no PSP counterpart; the PSP's InitTextureFiles, now named, sits next to it).
- `cIrradianceDataBase::func_0038AC20(const char*)` returns `Get(GetIDByName(name))`.
- `cBEBoltInterface::func_0014B988(profile, character, bolt, path)` writes a bolt-on\x27s model file name; nonzero when there is one.
- `cRiderAnim::linkToFERider` (0x00104D50) is the PSP name: it clears Rider and sets FERider.
- `cAnimModel::transform` takes only the pose array on the PS2 (the callee reads its first argument as the poses), so the PSP name\x27s `int` is dropped from the symbol.

## be/bedbprofile: bolt slots (2026-11-30, w7)

- cBEProfileLib: `func_001513B8` equips the character's default bolts, `func_00151A88` (int character) builds the slot table from the character's bolts, `func_00151C90` (int boltID, bool equip) equips or removes a bolt, `func_00151EF0` (int boltID, int equip) applies the bolt's equip rules, `func_001520E8` (int* found) reapplies the rules of equipped bolts with flag 0x1000, `func_001521F0` equips each default whose key has nothing equipped.
- cUnknownBoltDB: `func_0014DC40` and `func_0014DC50` (int charID) return the count and the records of a character in the table at 0x010; `func_0014D608` lists the bolts under a parent bolt key, with the signature of func_0014D7E8.
- `D_004406F8` (tUnknownRivalPair[10], defined in be/belibrary.cpp; was referenced as D_004406FC, its second field): per character, two character indices (stride 0xC) that func_001519E0 uses to set the starting relations; `D_004A1218` is the default tBERelationDB.

- fe/festateruleselect (2026-11-30): `cBraggingRightsMenu::func_00192970(cUIScreen*)` hides the rows (and their arrow, box and "w" widgets) whose enable bit is clear; `tUnknownBraggingEvent` is the data of events 0xFB-0xFE. cFEStateRuleSelect::updateBE/getBEData/checkConflictForMenu/updateMenuColor/setupMenu are PSP names (declared in its debug info), placed by what each body does; their signatures come from the PS2 code. `cFEStateNet::func_001A94D8` (empty) is a member: its callers pass this. Unnamed tables: D_00441008 (list type per rule), D_00441018 and D_00441058 (title and help string names), D_004410C8 (rules allowed beside each rule), D_00441108 (bragging option titles), D_00441098/A8/B8 and D_004A1690-A0 (rows per game event), D_004A1710-38 (bragging options per game event).
- `cRiderHandler::func_00111AA0(const t4Vector&, const t4Vector&, int, float)` passes a landing (position, normal, surface, speed) on to the rider handler's cDynamicSprayFX base (+0xB40, func_002E23E0 with a final 0); called by cRider::flagEventLand. Not in the PSP build.
- `func_0014F810__8cBERulesi` (be/beintoption): true if any of the player's bragging-rights fields or any of the game's own rule fields is set; used by cBEScoreInterface::isEligibleForHighScore.
- network/gamecomm: `func_00258160__9cGameCommPvi` reads the next type-1 packet and says whether one came; `func_002583A8__9cGameCommUii` pings the server ("SSXPingServer") unless a ping is still being waited for; the second argument is a time in seconds.
- be/beintbolt: `cBEBoltInterface::func_0014B378(charID, list)` copies the character's bolts with Unknown01 clear. `cBEBoltInterface::func_0014AC50(rider)` / `func_0014AC30(rider)` (static) give a rider's profile index and character; `func_0014B920` / `func_0014BBA0` are the per-rider forms of func_0014B7A8 / func_0014B988.
- fe/festatecharsetup: `cFEStateUberTrick::func_00184520()` shows the selected uber trick's cost and the rider's money (cost_num, have_num). `cFERider::func_001A0358()` (_Unknown) clears mCustomized, or else mSelected, telling cSSXAudio; now `speak__8cFERider` (2026-12-04 cFERider entry).
- be/beintreward cBERewardInterface `func_00156C70(profile, character, category)` and `func_00156EE0(profile, character)`: a random bolt-on the career doesn't have (bolt flags 0x100/0x200/0x400 for category 0-2, or flag 0x800); -1 when none. PS2 only (no PSP method). `gNextEarningsLimit` is the next earnings target awardUserCash watches.
- Award popups called by cBERewardInterface::awardUser and calculateUserTrackMedalRewards (_Unknown stubs): `func_001E1C10(peak)`, `func_001E1DD0(peak, gameEvent, n)`, `func_001E2370(peak)`, `func_001E2428(n)`, `func_001E2518()`, `func_001E2578()`, `func_001E38B8(profile)`.
- dirtysock lobbyapi (asm/2E86A8.s, not split): `LobbyApiRequestCB(ref, tag, request, callback, userData)` queues a lobby request with a reply callback and returns its id; LobbyMan::func_0025B608 calls it. SSX 3's lobbyapi.o does not line up with Burnout 3's by size, so its real name is still unknown.
- online/lobbyman: `D_004A2F18` and `D_004A2F20` (unit data returned by address by func_00259198 and func_002591A8, like func_002591B8's); purpose unknown.
- online/lobbyman: `func_002591D0()` returns the object at SSXApp->[0x7C] + 0xB5ABC (its first word is checked);
  `func_00263BA8(object, mode)` shuts it down (closes a comm channel); LobbyMan::onconnectionmsg calls it with 2
  on a 'disc' message. The ErrorEvent vtable is `D_00481290` (type 0x102 with the lobby's error code; the July 17
  order says ErrorEvent rather than BuddyErrorEvent, but it isn't confirmed).
- online/lobbyman: LobbyMan `func_0025CFE0()` builds a tag-field request from the current room name (Unknown80)
  with D_004A3108 as the tag; onpersonaselected calls it before posting event 0xDA.

## fe/fereal (2026-12-01)

- `tUnknownFEUISound` (fe/fereal.h, vtable `_vt$17tUnknownFEUISound` at 0x469348): the front end's cUISoundInterface subclass; cRealFE::load puts one in the UI engine. Its playSound override is still `func_001A2E58`.
- cRealFE::update's globals: `D_004A19D0` is the play flag of the movie being played; `D_00441248` (four file names) holds the files for flags 1 and 2, then the two files for flag 4, with sound tracks `D_004A19E0` / `D_004A19E4`. `D_004A29EC` non-zero makes it service the connection managers.
- cRealFE's callees with no name: `tUnknownConnMan::func_00263828` and `cGameConnMan::func_00263CF0` (per-frame updates), `cSSXAudio::func_00289DE0` (picks the last movie).
- `tUnknownFECamera` derives from cSimpleCamera (its first member, the field of view, is cSimpleCamera::View).
## camera/cameraalgorithms (2026-12-01, w7)


- ui/uipair: `D_004A5A58` is a cUISoundInterface object that cUIPair::onInput uses when the engine has no sound interface.
- intersect/worldsphere: `func_003300F8(a, b)` returns minus the four-component dot product of its vectors (the plane offset
  of a normal and a point); only cWorldSphere::isIntersectingPlane (0x330360) calls it.
- intersect/worldsphere: `func_00330128(a, b, p)` (0x330128) returns the point of the segment a-b closest to p; only cWorldSphere::edgeSphereCollision calls it.
- `func_003512C0__12cInstanceManG11tResourceID` (0x003512C0, _Unknown): cInstanceMan lookup by tResourceID, tried by cReplayFramePtr::readReplayInstance before the world resource (placeholder).
- fe/festatecharsetup: `D_00440F78` is const char*[10], the face picture name of each character ("mobyface", "kaoriface", ...), used by the cheat character select constructor. `D_004A13B0` is the small-data string "%.1f" that cFEStateCharSelect::updateWidget formats the stats with.
- cFECustom::Unknown0C is set to 9 by the character select before it pushes the profile load (mProfileLaunchScreen in the PSP build, by its place).
- `func_00116938(int)` returns a trick name's display string from the gStrTrickNameGrab table (declared in fe/festatecharsetup.cpp, symbol func_00116938__Fi). `cUIText::func_003A1030(t3Vector&)` (0x3A1030) gets the text's width and height from its font's textExtent.
- cFEStateUberTrick::func_00183DE0 fills the uber trick list for the selected grab and lays out the button instructions.
- online/sharedloginman `func_00266358__FPiT0(int* status, int* value)` (0x266358): polls the memory card request in `D_004A33D4`; status 1 while busy, 2 when done, value the request result (free space in bytes, a found-file flag, the last libmc result); returns `func_00266578`'s code on a card error. Its file-name test is SharedFileIO's `SFIOValidateFilename`.
- `func_00266CA0__Fv` / `func_00266CD8__Fv` (online/voipman): create and destroy the cVoipMan object D_004A33F4 (class name from its allocation tag).
- ai/rider `0x0011B2C0` `func_0011B2C0()`: fills the float[2][3][4][2] terminal velocity table `gTerminalVelocityTable` (km/h) that cRider::updateTerminalVelocity interpolates, indexed [speed attribute end][surface step][boost warp step][crouch].
- ai/rider `0x00122048` `func_00122048()`: gives cGraphicsMan::SetIrradiance an irradiance built from a null position. No jal reaches it; the PSP class lists SetRiderFXLights after SetRiderLights, which may be this.
- fe/festatenetaccount (messenger list, 2026-12-01): `cFEStateNetMessenger::func_001A5898` rebuilds the listed names; `func_001A6070(index)` shows one in the name and location texts; `func_001A7390(record, unknown)` (still asm; signature inferred from that caller) shows its presence from the record tags at +0x54; `func_001A6F70` calls `BuddyMan::func_00261EF8` for some flagged buddies. `BuddyMan::func_00262468(name)` (online/lobbyman, still asm) returns the index of the buddy with this name or -1; `BuddyMan::func_002633F8(index)` (still asm) returns whether a tag of that buddy equals the string at +0xEC. Free `func_001AAD50(screen, no, ping)` colours the "quality<n><a-e>" bars.
- visualfx rider effects: `func_XXXXXXXX__<len><Class>` members (0x2D4BE0 to 0x2F1510) are what cRiderHandler::resetRiderFX, updateRiderFX and renderRiderFX call on each effect base; each declaration says which. They are probably the PSP reset, update and render methods, but only the call position was checked.
- fe/ovstates (2026-12-01): `func_0020A1A8(time)` formats a time in seconds as minutes and seconds, punctuated by the language option, into the buffer D_004C6848. `cOVState::func_0020A4E0` adds a chat line from the other console to textScrollChat. `cOVStateManager::func_0020CA10` opens the pause menu (it may be the PSP triggerPauseMenu; not confirmed). 0x0020D1D8 is cOVTemplate_Simple::onCreateScreen (slot 4 of its derived vtables). 0x004A2700 is named cOVStateManager::mMiscData from the PSP statics order (right after mStatus). cOVTemplate_PauseMenu::mSelectedMenuIndex (was D_004A2468) (cleared by func_0020CA10) and D_004A2708 (cleared before overlay 0x17) may be mIsPauseDialog and mShowPeakPassOverlay. D_00441D10 (option label names) and D_004A2860 are unnamed.
- wscript/wscriptfunc: `func_003034F8` is a script function: the SplineID of the rail the script rider is sliding on
  (kMQ_Railslide), or an invalid resource ID.
- sound/ssxAudio (w7): `cSSXAudio::func_00289470` reads up to 20 section names from the config file named by `D_004A355C` into 0x60A4; `func_00289520(name)` queues that section's "SONG" entries in the music system (`cMusicSys::func_002B3EE8`). `FileParser::func_002A7B08` returns the next section name, `func_002A7C68` finds a section by name, `func_002A7A20` follows it. `func_002AB958`, `func_00291438`, `func_0028C8C8`, `PlayHistoryUpdate`, `UpdateLift`, `UpdateAttachedSounds` (was func_00297FA0), `func_0028E100`, `UpdateTrackBanks`, `UpdateBoostBar`, `func_0029B738`, `func_0029CCA8` and `func_0029D610` are the per-frame steps `cSSXAudio::Update` runs; `func_0029F088` picks the RMS duck thresholds.
- 0x00390EF8, named `PlayThunder__11cScreenTint` (PSP `cScreenTint::PlayThunder`): the name is suspect. The body reads two small data words and, when the first is set and the second is clear, sets the second to -1 and returns 1, else 0; `cSSXAudio::Update` uses the result, so it is declared `static bool`. Not renamed.
- fe/debugfe lobby events (opus-2, 2026-12-01): free `func_0017D260(LobbyMan*, online::Event*)` is what LobbyMan::func_0025AC50 runs for each queued event: `cDebugLobbyScreen::func_0017D6F0(event)` (the debug lobby page's response, a switch on the event type) if the page exists, then `func_00259230(event)` (online/lobbyman, still asm), which hands the event to the state on top of the UI stack. `cDebugLobbyScreen::func_0017DE70` (event 0xEF) sets up a two-player network race and opens the channel to the other player (LobbyMan 0xA8/0xAC: the two addresses; 0xB4: this machine hosts). `PersonaMenu<...>::func_001DB418(LobbyMan*)` (still asm) rebuilds the persona items. `tUnknownChallengeEvent` (online/event.h) is the type 0xEC event with the challenging player's name.
- `LobbyMan::func_0025D800` and `func_0025F150` take a room index (-1: the default room at D_004A2F40), not a string; their placeholder names and declarations still say `const char*`, so callers cast. Fixing them also changes `cDebugLobbyScreen::func_0017E2F8` and `cFEStateLobbyMenu::func_001BD460`.


## be/bedbreward (2026-12-01, w6)

- render/ps2scratchpad (w4): `tUnknownScratchpadRing` (src/render/ps2scratchpad.h) is a ring of scratchpad output buffers. `func_0038F560(flags)` copies the current buffer to main memory with its recorded size, `func_0038F598(size, flags)` with a given size, `func_0038F668(end, flags)` up to a write pointer; `func_0038F6A8` advances; `func_0038F6D0(end)` gives the main-memory address a write pointer copies out to. `func_00371DD8(sadr, madr, qwc, flags)` starts the fromSPR DMA and `func_0038F768()` waits for it. 0x38F460 to 0x38F7F8 use the same layout.

## world/worldview (2026-12-01, w5)

- `0x003AD1A8` `func_003AD1A8__Fv` (asm): called by cWorldView::update when a section has unloaded. It calls cWorldLightMan::flushOverlapCache and then walks a list on the object at +0xC of the game's +0x84 member.

## be/beintscore result processing (2026-12-01, w6)

- Free `func_001E25D8(gameEvent, location, rank)`, `func_001E1EB8()` and `func_001E1550()` (still asm, in _Unknown): career message checks that `cBEScoreInterface::processRiderRanking` runs on game path 0. 0x1E25D8 dispatches on events 4 and 5; 0x1E1550 looks up the human rider's character. The argument lists come from the call site.
- `cBECharProfileDB::func_00152460(location, gameEvent, score)` (still asm, be/bedbprofile): stores the score in the event's score table slot if it beats the saved one, and returns whether it did. processEventRiderStats keeps the result in `bNewHighScore`.
- animation/gameanimmap: `func_003150F8` is the unit's static initialiser (stub func_00315A00, paired through config/static_inits.txt). It builds a file static `UnknownInvalidRegionType` (layer 0xFF, id 0xFFFFFF, placeholder as in online/lobbyman) before cfm_sav.h's colours.
- _Unknown/func_00267468 (online/lobbyman): `func_00267468` is the unit's static initialiser/destroyer (paired through config/static_inits.txt). Besides cfm_sav.h's colours and worldpainterquery.h's statics it builds the file static `UnknownInvalidRegionType` (a tWorldPainterRegionType with layer 0xFF and id 0xFFFFFF, every bit set), a descriptive placeholder: the PSP build has no lobbyman. Declaring it between worldpainterlayer.h (which now holds tWorldPainterRegionType) and worldpainterquery.h gives retail's order.
- main/aivisualeffectsmenu: `func_00250CB0(int, int)` is the file's static initialiser/destroyer (GCC's `__static_initialization_and_destruction_0`; called by the global constructor and destructor stubs func_00251690/func_002516B0, GCC's `_GLOBAL_$I$`/`$D$`, with 1/0 and 0xFFFF). It builds include/cfm_sav.h's file-static colours (D_004D1908-D_004D1C78) and world painter region types, plus the file static `__AvalancheMenu` (0x004D1C88, PSP name). Paired with retail through config/static_inits.txt (docs/decomp_workflow.md).

## render/ps2bezierman (2026-12-01, w2)

- `func_0038D638__13cPS2BezierMan` (0x0038D638): only calls ClearPatches (virtually); Init calls it.
- `func_0038CA08__13cPS2BezierManP12tPatchRecord` (0x0038CA08): returns cPS2GraphicsMan::func_0037DF88 for the patch's bounding box; called by 0x0038CA70 and 0x0038CE20.
- `func_00372B78__19tUnknownBezierCacheiiiiii` (0x00372B78, render/beziercache): the cache set-up Init calls with 900, 220 and 140 entries and 0, 0x92 and 0x5D normal blocks for the 4x4, 6x6 and 8x8 levels. It allocates the named buffers ("4x4CacheRecord", "4x4FreeList", "4x4PosCache", "4x4UVCache", "4x4LMUVCache", "4x4NrmCache", "4x4FreeNrmList" and the 6x6/8x8 ones), frees every entry and block, and fills the (u^3, u^2, u, 1) and (3u^2, 2u, 1, 0) rows. The grids are `tUnknownBezierGrid<T, n>` (no source name).
- `func_0038C590__FPC8t3VectorPC8t2Vectori` (0x0038C590): draws an n x n grid of points as line strips along rows then columns (graphics vtable slot 73, UnknownVirtual73, taking the menu vertex layout).
- `func_0038D668__FPf` (0x0038D668): replaces *value with the next VU0 R-register random number seeded by its bits.
- `gBezierUvGrid6x6` (6x6) and `gBezierUvGrid8x8` (8x8) (render/ps2bezierman): grids of texture coordinates (index / 5 and index / 7 in steps of 0.2 and 1/7) that Init fills; the first index of each is the x step.
## fe/festatenetconfig helpers (2026-12-01, w3)

- `func_00255F20__FiPCc` (network/commsystem, asm): reads a memory card's list of network settings into the 0x100-byte records at 0x00536790 and leaves the count in D_004A2EBC.
- `func_002C2688__FPUsPCUs` (_Unknown): appends one UTF-16 string to another (declared in util/bxustr.h).
- `func_001B25E0__FPCcPUs` (fe/festatenetconfig): splits "<level>.<name>" and writes the localised level and the name.
- `tUnknownChallengeInfo` (online/lobbyman.h): what `BuddyMan::func_00263270(const char*)` returns about a received challenge.

- movie/movieplayer: `func_00253B18` is varargs and only returns its first argument (probably a compiled-out log call). The PspAvPlayer constructors at 0x3ADDC0 / 0x3ADE08 are declared with int flags; the PSP build types the last two as nested enums with unknown names.

## ai/player (2026-12-01, w2)

- `func_001276F0__7cPlayer` (0x001276F0) and `func_00127848__7cPlayer` (0x00127848): getControlCmd's helpers; the index of the first of the Trick1-15 / UberGrind1-4 inputs that is on, or -1.

- fe/debugfe (cDebugMenuScreen ctor, 2026-12-01): `LobbyMan::func_0025B688` (static) resets and deletes the LobbyMan instance, then destroys cGameComm if it exists; `BuddyMan::func_00261008` (static) shuts down and deletes the BuddyMan instance. `cCommSystem::func_00255F20(const char*)` ignores this, stores func_003F3BC8(name, D_00536790, 10) in $gp-0x234 and returns true; the debug menu passes "mc0:" (D_004A12B0). cDebugMenuScreen 0x8C34 (index into cSSXAudio::Unknown60A4) and 0x8C44 are PS2-only members with no PSP name.
- camera/race/racealgorithms (updateAirCam, 2026-12-01): `D_004A1288` ($gp-0x1E68, int) is 1 while the air camera evaluates its curves and 0 otherwise; with D_004A4DD8/D_004A4DDC (the two curves) it is read by debug code.
- camera/race/racealgorithms (updateHalfPipeCam, 2026-12-01): `D_004A128C` ($gp-0x1E64, int) is 1 while the half pipe camera evaluates its swing curve (D_004A4DE0) and 0 otherwise.
- shape/cmn/shpsize `func_003B3CCC` and shape/cmn/shpsubs `func_003B3CD8`: never called; they return a shape file's image count (word 0x8) and the address of image `index` (0 past the end). They look like out-of-line copies of shape.h's INLINESHAPE_count and INLINESHAPE_pointer (the PSP map has `INLINESHAPE_count(const void *)`), but the PS2 mangling is unconfirmed.
- shape/cmn/shpsubs `func_003B3D40`: walks a shape's attachment chain for the block whose type byte is 0x69 and returns its data (+0x10) when its flags at 0x6 have bit 0x10, else 0.
- shape/cmn/shpgetoffset `func_003B3E40`, `func_003B4010` (both call SHAPE_depth and func_003B4218), `func_003B4218` (5 args, a jump table on the format calling the next four), `func_003B42B0`, `func_003B4338`, `func_003B43C0`, `func_003B4448`: the pixel-offset code. The PSP splits it into shpgetoffset.cpp (getpixeloffset, SHAPE_getpixeladr) and getoffset.cpp (GetSwizzledPixelOffset, Pixel4/8/16/32Offset); the sizes differ, so the names aren't assigned yet.
- shape/cmn/shpmemalloc `func_003B4458(a, b, c)`: stores three function pointers (D_0044C450/454/458, the shape library's allocator hooks; SHAPE_destroy calls SHAPE_memfree).
- visualfx/dynamicsprayfx (cDynamicSprayFX, 2026-12-02): 0x28 is the ten cDynamicColourEmitter array and 0x2C a ten-entry profile array (0xE8 each, a tParticleData plus 0x10). func_002DF448 restarts every emitter from its profile (float read from emitter+0x58, tParticleEmitter::SeedX0 in the current layout). func_002E26B8 sets 0x124 = (rider view index >= 0) and picks one of two value sets for profiles 5 and 6 (tParticleData +0x10, +0x18, +0xCC) then restarts those two emitters. func_002E2550 switches the emitters on or off (m_enabled at +0x174 of each) by the rider field at 0x898 (0, 1 or other), the rider playing a NIS (0xAC4) and 0x124. func_002DF3B0 (reset) clears 0x04, 0x10, 0x1C, 0x78, 0x80, 0xE0, 0x12C and sets 0x90 to (1,1,1,1) and 0x120 to 0.5; func_002E24D0 renders the emitters that are enabled and have live particles. func_002DE398(t4Vector&) adds two random offsets to pos: along 0x50 by Unknown12C*55 +- (1-|Unknown12C|)*55, and along 0x40 by +-10.
- visualfx/dynamicsprayfx `func_002E1120__15cDynamicSprayFX` (2026-12-02): updates emitter 4, puffs from in front of the rider's head (HeadSkelIndex matrix times (-3, 0, 4)). 0x18 blinks on and off with period 0x24 (0.4 on, 0.4-1.0 off by the glow 0x1C), 0x1C goes to 1 in animation category 30 and decays by 0.1/s, the alpha falls as cRenderStateMan::Temperature at the rider rises, and 0x14 counts emissions at 18-24 a second. Nothing above kph2cps(40). The file-static clampf(x, lo, hi) is a descriptive helper name (no PSP clamp inline found).
- visualfx/dynamicsprayfx (cDynamicSprayFX, 2026-12-02, chunk 2): update (was func_002DF920) is the per-frame update (rider lean side 0x12C, lean*brake 0xB4, speed 0xB8/0xBC, direction 0xC0, board axes 0x30/0x40/0x50 and position 0xA0, surface 0xD0, landing detection into func_002E23E0, colour 0x90), then the enabled emitters' updates. func_002DF4D0 looks up 30 bones by name into 0x7C and sets 0x80. func_002DFE88 = emitter 3 (rock spray), func_002E1598 = emitters 5/6 (landing impacts, reports to cSplashManager), func_002E1A80 = emitter 7 (cloudy spray), func_002E02B8 = emitters 2 and 1 (chunky spray: just after a landing both burst from 0xF0 along 0x100, scaled by speed and 0xE0; otherwise they throw chunks off the board edge, by the surface's Small/LargeChunkySprayChanceScale, the carve (0xB4, DigDir) or brake (Brake, BoardPressBal) amount and the speed, following the board wake's last velocity when the surface has ChunksUseWakeVelocity). File-static minf(a, b) is a descriptive helper name (a compare-and-branch min; fMin gives min.s).
- wscript/wscriptfunc (was viewer/viewer): `func_unknownParticleInRange` (file-static inline, expanded twice in AddParticleFunc; the PSP stubs AddParticleFunc out, so no name) says whether a particle effect at a position is worth making: always while a NIS plays (the PSP inline cSSXScriptEngine::IsNISActive), otherwise only within 30000 units of a player or mission rider. MakeParticleFunc to AddParticleFunc are wscriptfunc.cpp script functions (July 17 has only wscriptfunc.cpp asserts around them); the old name addParticle__7cViewer was wrong.
- visualfx/dynamicsprayfx (cDynamicSprayFX, 2026-12-02): 0x28 is the ten cDynamicColourEmitter array and 0x2C a ten-entry profile array (0xE8 each, a tParticleData plus 0x10). func_002DF448 restarts every emitter from its profile (float read from emitter+0x58, tParticleEmitter::SeedX0 in the current layout). func_002E26B8 sets 0x124 = (rider view index >= 0) and picks one of two value sets for profiles 5 and 6 (tParticleData +0x10, +0x18, +0xCC) then restarts those two emitters. func_002E2550 switches the emitters on or off (m_enabled at +0x174 of each) by the rider field at 0x898 (0, 1 or other), the rider playing a NIS (0xAC4) and 0x124. func_002DF3B0 (reset) clears 0x04, 0x10, 0x1C, 0x78, 0x80, 0xE0, 0x12C and sets 0x90 to (1,1,1,1) and 0x120 to 0.5; func_002E24D0 renders the emitters that are enabled and have live particles. func_002E10B8 (a cDynamicSprayFX member, no caller found) sets 0x18 to 1, clears 0x20 and sets 0x24 to FXRand(0.4, 0.5).
- fe/messagecenter: `0x001E3570` `func_001E3570__Fv`: true when the world circuit is active (not event 6 or 9) and the first rider's `getHelpDone` is 0, i.e. a new message can be added.
- fe/messagecenter: `0x001E3680` `func_001E3680__Fi`: the position of a message record among the type-4 slots (list messages counted backwards from the end, then category slots), or 0xFF; returns its argument when `D_004A20C4` (0x4A20C4, int, gp-relative) is set.
- fe/messagecenter: `0x001E3760` `func_001E3760__Fii`: for the first rider, posts message items 0xF7 / 0xF8 (flags 0x34 / 0x35) once total money plus the amount reaches the earnings target of peak 2 / peak 3 (cBERewardInterface::getEarningsTarget 0 / 1).
- fe/messagecenter: `0x001E38B8` `func_001E38B8__Fi`: for the first rider, posts message items 0xF9 / 0xFA (flags 0x36 / 0x37) once trophy 2 of peak 1 / peak 2 is owned (cBERewardInterface::isTrophyOwned).
- fe/messagecenter: `0x001E3AC8` `func_001E3AC8__Fffc`: (float a, float b, char pad) sets the two actuators of the pad when it has two, from a (scaled 0.91333336, minus 18.518518, clamped at 0) and b (scaled 0.9916667); the float constants are retail's .lit4 words 0x3F69D037, 0x419425ED, 0x3F7DDDDE, 0x44730E39, 0x3C23D70A, 0x459C4000, 0x3BCCCCCD.
- online/lobbyman: `LobbyMan::func_00260E50(int)` (`func_00260E50__8LobbyMani`): returns the cBXString text for a lobby error code ("dupl" and "time" have their own, others print the code). A member by its callers (the debug lobby passes LobbyMan::mLobbyMan in a1, the result in a0); it does not read `this`.
- network: `func_002560B0()` (`func_002560B0__Fv`), next to func_00256088 in the comm system code; the debug menu runs 0x256088 for network mode 3 and 0x2560B0 for mode 4 (DNAS).
- object/flexrailnode `sFlexRailBasis` (0x004FF6C0, 8 rows of four floats) and `sFlexRailBasisReady` (0x004A5980): file statics (descriptive placeholders) that cFlexRailNode::render fills once with the cubic basis rows (t^3, t^2, t, 1) for t = 0, 1/7, 2/7 and then 3/7 for rows 3 to 7; nothing reads them (the drawing loops are empty).
- fe/messagecenter (cOVState_MESSAGECENTER, 2026-12-02): no PSP class, so every unnamed method keeps its placeholder as a member. `func_001E4458` sets the button label of the selected row (kT_BTNView, kT_BTNExpand or kT_BTNCollapse for a folder's first record) and shows or hides the two button icons; `func_001E4658` shows the up/down scroll arrows from the first visible row and the message count; `func_001E4758` sets the total and unread count texts (kT_OVRCMNTotalMsg, kT_OVRCMNUnread); `func_001E4840` / `func_001E4878` hide / show a widget when it exists; `func_001E48B0` rebuilds the eight visible rows (messages counted from the end, then the type-4 category slots) and the menu's scroll range; `func_001E4B80` is the per-record variant byte for the subject text (record kind 3: the record's variant / 2 mod 10, 4: mod 10, 5: mod 11, 8: mod 4, else 0, and 0xFF when D_004A20C4 is 0 or the record is not a kind-1 record); `func_001E4C78` fills one row (unread mail icon or folder icon, number text, sender, subject); `func_001E4F70` sets the subject text of a career record by its kind (kT_MSGSubjectBCFinishWin/Loss, Aggression, Foreshadow, BeatThePeak, each with the variant); `func_001E50C8` pushes the cOVState_ViewPopup for a record; `func_001E5148` deletes a message and clamps the selection. Members: 0x9C-0x11C the eight rows' UnreadMail%d, FAQIcon%d, From%d, Subject%d and Number%d widgets; 0x13C/0x140 the count texts; 0x144 MenuFroms; 0x174 the first visible row; 0x170 the delete-allowed flag from onWidgetMenu; 0x17C the screen (not mpScreen at 0x40). `D_004A20C0` (gp-0x1030, int) is 1 while the overlay is shown. The two file statics `sCrossButtonName` / `sSquareButtonName` are retail's `char*` pointers to "ps2x" / "ps2sq" (.sdata 0x4A2098 / 0x4A20A8, loaded with lw from gp).
- visualfx/worldlightman: `func_002F5AF0` finds the strongest lights at a position (IntersectLights) and adds each to a cIrradiance through `cIrradiance::func_0038A6A8`; its PSP name is likely getRealTimeLights but the PS2 signature differs. `func_002F5400` (0x594) is still asm; it is the only caller of `evictOverlapNode` (0x2F5A70), which was `func_002F5A70` until 2026-12-07 and is named from the PSP DWARF method list (the only cWorldLightMan method returning tOverlapListNode*, right after evictHashTableEntry as on the PS2; inlined on the PSP, no July 17 string).
- fe/messagecenter (cOVState_ViewPopup, 2026-12-02, w4): the popup for one message (screen 113ViewMessage; no PSP class). `func_001E5428` fills the widgets from the record (FAQ messages hide the two buttons and relabel the keep button with kT_BTNKeepMsg, show the number as kT_MSGFAQNumber; others show the row number), then calls `func_001E55D0` (subject line; a record with flag 1 goes to `func_001E5638`, which builds the kT_MSGSubject... string name like `func_001E4F70` does) and `func_001E5780` (shows the body text for flag 0/1). `func_001E58E0` moves to the next FAQ message or next unread message, or closes the popup. `func_001E5AA0` is the variant byte of `func_001E4B80` for the popup. Members (named from the widget hash names): 0x48 NumberLabel, 0x4C Number, 0x50 From, 0x54 Subject, 0x58 MessageLine0, 0x5C ps2x, 0x60 MV_DeleteMessage, 0x64 MV_KeepMessage; MenuDummy gets mDisableDirSound. Event 0x14 on the parent's onPopupEvent closes it. Naming: none from the PSP; names are widget hashes read from the asm.
- network/gamecomm (w4, 2026-12-02): `cBERules::func_0014F898` swaps the two players' bragging rights (syncGame calls it on the client). `cGameComm` members at 0xC4-0x114 are `mPingIDs[4]`, `mAIRandSeed[6]` (0xD4, the seed syncGame saves) and `mSync[2]` (0xEC / 0x100: the cCommSystem broadband flag and a 16-byte version string "NA_R_F004" per machine); `mPingIDs` was wrongly 20 long. Descriptive names; no PSP names (the PSP layout differs).

## render/ps2graphicsman garbage list (2026-12-02, w6)
- func_003865D8(node, head) pushes a node onto a list (next at +8) and func_003865E8(list) deletes every node through its virtual destructor. The node (tUnknownGarbageNode: int at 0, vptr at 4, mNext at 8; the base chain only reproduces the vptr at 4) is the PS2 cGarbageMan, the base of cGridMesh (cPS2GridMesh Unknown008 starts with mNext); the PSP cGarbageMan::Trash/Purge are the likely names but the PS2 versions take the list explicitly, so they keep placeholders.

## shape/cmn/unpackf name strings (2026-12-02, w3)
- `kUnpackedName` (D_004956E0, "unShp") and `kDxtName` (D_004956E8, "undxt"): file statics of shape/cmn/unpackf.cpp, the allocation names SHAPE_unpack passes to SHAPE_memalloc. Descriptive placeholders; no PSP or prototype name found.
- fe/ovstates: `cUnknownOVState474B80` (overlay state 0xE; it overrides only its destructor, func_0021C848) and `cUnknownOVState473248` (state 0x28, 0xE4 bytes; destructor at 0x002214D0; it is the in-game read-private-message overlay, the counterpart of cFEStateReadMessagePopup, with its methods in _Unknown/cUnknownOVState473248) are overlay classes named after their retail vtables; cOVStateManager::triggerOverlay builds them. Neither the PSP build nor July 17 names them.
- fe/ovstates: `func_0020BAB8__15cOVStateManager12tOVStateEnum` builds the overlay for an id exactly as triggerOverlay does and pushes it as a popup of the current state. Candidate PSP name: `cOVStateManager::triggerPopup` (it follows triggerOverlay, as triggerPopup does in the PSP class's method list), but the PSP build keeps no code for it and nothing calls it.

## ai/rider load-list builders (2026-12-02, opus-1)
- `0x0011BD60` `cRider::func_0011BD60(tUnknownCharBolt**, int)` and `0x0011BE88` `cRider::func_0011BE88(tUnknownCharBolt**, int)`: add each bolt's model (0x28) or texture (0x2C, or the profile path from cBEBoltInterface::func_0014B988) file to MdlTexLoader through the inlined PSP tRiderLoadList::addMdlFile/addTexFile, then qsort that part of the list. Candidate PSP names: cRider::populateMdlLoadList(const char*) and cRider::populateTexLoadList(const char*, int), by body only; the PS2 arguments differ, so they stay placeholders.
- `0x00120378` `cRider::func_00120378()` (first call in updateSplit4; PS2 only, no PSP counterpart): sets the TimeScale of the HeadRel2nd/TorsoRel2nd/LegsRel2nd sequences from the speed over the ground (bracket 0.5-2 of speed / kph2cps(60)); every sixth AI tick (AITick() % 6 == AIIndex) it picks each part's look animation (0x19B-0x1AF) from the velocity in the frame of bone pose Q times the part's reference quaternion. The struct `cRider::tUnknownRelAnimRef` (0x940/0x970/0x9A0) holds those references; loadRider fills them.
## render/font text fitting (2026-12-02, w6)
- cFont::centertext / righttext (unsigned short overloads, 0x392980 / 0x392AD0) are the PSP overloads by their call to text(unsigned short*) and textExtent(unsigned short*).
- fe/fefullkeyboard: `func_001CC6E8__14cKeyboardPopupc` (0x001CC6E8) selects the key that types a given character (backtick gives the tilde key; `*` and a lone `@` are skipped) and returns whether allowSelection took it; called by onInputBegin. No PSP counterpart found yet, so no PSP name.
- fe/ovstatelodge (w2): `func_001F5300__17cFEStateBuyAttrib` pays for the chosen levels (candidate PSP name buyExperience: PSP onPopupEvent calls it on accept). `func_001CAFC0__16cUIStateBuyPopupiii` (cUIStateBuyPopup, sets cost, money and the item/type/question elements like initBuyTrick, called from cFEStateBuyAttrib::onWidgetEvent). `func_00145870__19cBENewRaceInterfacei` is a 17-way jump table taking an event (called with the freestyle event table of cFEStateCareerStats::func_001F6F30 and from ovstatemap). The BuyAttrib ctor at 0x001F4728 was named from its vtable store; `onInputBegin__19cFEStateCareerStatsP8cUIInput` was the placeholder cFEStateCareerStats_onInputBegin (virtual slot of cUIState::onInputBegin).
- fe/ovstateeventresults (2026-12-02): D_004C8408 is a tARGB (the chat window selected-line colour), copied into cUITextScroll::mSelectedColour by cOVState_FINAL_STANDINGS::onGainFocus. Unnamed.
- `0x0021D1A0` `cOVStateHUD1P::func_0021D1A0(float fill, float sx, float sy, const tHUDDef* defs, char element, int set, const tBarConfig* bar, const tARGB& colour, int flags, tRect* rect)` (fe/ovstatehud): draws boost gauge texture set `set` (Unknown4FC) as a bottom piece, numMidSegments middle pieces and a top piece stacked upwards, cut at the fill level; onRender2D calls it three times.
- `0x0021F338` `cOVStateHUD1P::func_0021F338(const tHUDDef* defs, int count, int flags, const t2Vector* pos, const t2Vector* scaleMul, float alpha)` (fe/ovstatehud): draws `count` copies (1-5) of the icon of defs[16] side by side, tinted by a per-count colour (D_004C8568..D_004C85E8), centred on pos or placed at the element position.
- `D_004C8668` (fe/ovstatehud): a tARGB, the wipeout meter fill colour; cOVStateHUD1P::renderWipeoutMeter copies it and scales its alpha. Function statics there: `D_004A5B28` / `D_004A5B2C` are the fill inset t2Vector (3, 3) and `D_004A4E98` its guard.
- fe/fefullkeyboard: `func_001CC6E8__14cKeyboardPopupc` (0x001CC6E8) selects the key that types a given character (backtick gives the tilde key; `*` and a lone `@` are skipped) and returns whether allowSelection took it; called by onInputBegin. No PSP counterpart found yet, so no PSP name.

## Multiplayer mode choice (2026-12-03, manager)
- `D_004A19D4` (`$gp`-0x171C): cFEPopupSelectMultiplayerMode::onWidgetEvent sets it to whether the accepted button's misc data is nonzero (button "2" of cFEStateSelectMultiplayerMode carries 1); cFECustom::getNextState reads it.

## Noise table (2026-12-03, manager)
- `kClintsNoiseFunction`: the 161-float table (160 samples plus the wrap) that noiseValue(float) interpolates; perlinNoise sums octaves of it for cBoardWakeFX.
- `D_00441128` (bonus material, 2026-12-03): the table of the three bonus movie paths (`data\movies\nfsxsell.mpc`, `nflxsell.mpc`, `st3xsell.mpc`) that cFEStateBonusMaterial::onWidgetEvent indexes with the button's misc data.
- `func_001A34A8__17cFEStateMPCircuit` (0x001A34A8): an empty member called after the circuit list changes (onGainFocus and onWidgetEvent); no PSP counterpart (the PSP build has no cFEStateMPCircuit).
- `func_0029B818__9cSSXAudioPcRi` (0x0029B818, 2026-12-05, was `AttachAudioBank__9cSSXAudioG11tResourceIDPc`): PS2-only cSSXAudio member that attaches a swap trigger's named bank: sets the bank out-parameter to 3, compares the name with 0x5838 and loads it into slot 3; cWorldTriggerInstance::Update starts the swap sound once it returns 1. Not the PSP's AttachAudioBank(tResourceID, char*) (that one builds a track path from cBENewRaceInterface); `func_00286CA8(tResourceID, char*)`, next to UnAttachAudioBank, is the likelier match for that name. No July 17 string.
- `SNDSTRMI_create` (0x003B7450, 2026-12-05, was `__Q24RCMP14PspAudioPlayerii`): PS2 SND stream creation, not a constructor: RCMP::PspAudioPlayer is a PSP-only platform class. It takes about nine arguments, clears a 0x138-byte stream record, calls SNDPKTPLAY_create and STREAM_create, registers the stream in the sndss slot table, then calls SNDSTRM_purge, and returns the slot or -9. Neither the PSP map nor July 17 has a name for it (no SNDSTRM_create). The PAL copy (0x003B6FA0) is demoted too.
- `func_002B35A0__9cMusicSysPCciPfi` (0x002B35A0, 2026-12-05, was `func_002B35A0__9cMusicSys`): cMusicSys vtable slot 2 (+0x14, declared as `unknownSlot2`): opens a play-options level, sets its volume control, starts the song with func_002B3838 and closes the level. ssxmusic calls it as unknownSlot2 with a song name, 0xC and the music or ambient volume. No PSP counterpart (no cMusicSys in the PSP build); the July 17 cMusicSys vtable has no slot for it.
- `func_0028F478__9cSSXAudioPCciPfi` (0x0028F478, 2026-12-05, was `func_0028F478__9cSSXAudio`): cSSXAudio's override of that slot (in _vt$9cSSXAudio$9cMusicSys, delta -0x118): calls cMusicSys::func_002B35A0 with the same arguments, then raises a UI event on the "hud" state when the music volume is above 0. No PSP or July 17 name.
- `func_0029B818__9cSSXAudioPcRi` (0x0029B818, 2026-12-05, was `AttachAudioBank__9cSSXAudioG11tResourceIDPc`): PS2-only cSSXAudio member that attaches a swap trigger's named bank: sets the bank out-parameter to 3, compares the name with 0x5838 and loads it into slot 3; cWorldTriggerInstance::Update starts the swap sound once it returns 1. Not the PSP's AttachAudioBank(tResourceID, char*) (that one builds a track path from cBENewRaceInterface); that name is on 0x00286CA8, right before UnAttachAudioBank. No July 17 string.
- `D_004A37E8` (0x004A37E8, sound/musicsys, 2026-12-05): a `const char*` to "data/config/music.inf" (0x4833C8), the song list the cMusicSys constructor parses with FileParser. Its own word after the 8-byte member-pointer constant at 0x4A37E0 (the D_004A37E7 references are that constant's ldl). No PSP counterpart (no cMusicSys in the PSP build); no July 17 symbol.
- `func_002854F8__9cSSXAudioiPCciP8t4VectoriPvfii` (0x002854F8, 2026-12-05, was `func_002854F8`; parameter order radius, pan, side fixed by 1811): cSSXAudio's override of cSpeechSys vtable slot 1 (`unknownSlot1`, in _vt$9cSSXAudio$10cSpeechSys, delta -0x5560); cSpeechInstance calls it to start a speech stream: STREAM_Queue, then a play-options level with radius, ptr, position/viewport and the two-player pan, then a MONITOR_STREAM instance with SetStream. Returns the stream handle. Not in the PSP build (no SetStream there); no July 17 name.

## Network profile backup (2026-12-03, manager)
- `D_004A125C` (signed char, `$gp`-0x1E94): which character of the row that record is.
- `func_0014EBB8__19cBENetworkInterfacePCc` / `func_0014EBD8__19cBENetworkInterfacePCc` (PS2 only): copy a string into networkOpt's 16-byte fields at 0x498 and 0x488; LobbyMan's func_00259098 calls both with lobby strings.

- main/ssxapp initOnline (w7, 2026-12-03): the IOP module loader is `tUnknownIopLoader` (bx/ps2main.h) through `D_004A3E94`; `func_00319718` loads a module with NUL-separated args, `func_003197D0` loads one more module, `func_00319930` starts a module looked up by name. DirtySock `func_003F6A40` (binds IOP RPC service 0x237) and `func_003F6AB0` (clears its bound flag) stay unnamed: they sit after protoaries (0x3F5D88 on), where SSX 3's older library has objects that don't line up with Burnout 3's by size (E_B3DEBUG_symbols.csv: no run of 0xE0/0x70/0x8/0x38 in libdirtysock.a).

## Shape depth table (2026-12-03, manager)
- `shapetypetobpp (was D_0044C3D0)` (unsigned char[128]): bit depth per shape pixel type (0, 4, 8, 15, 24, 32, 16, ...); SHAPE_depth(int) and SHAPE_depth(const SHAPE*) index it with the low 7 bits of the type.
- fe/festatenetmainmenu (w7, 2026-12-02): `cFEStateStats::func_001C3310` refills the ten visible rows of the results table (personaItem/resultsItem/pointsItem 00-09) from the lobby manager list; `func_001C3EE8(mode)` switches the results screen to overall (0), race (1) or freestyle (2). `LobbyMan::func_0025F338` returns the entry count of the current list and `func_0025F388(index, value, rank)` returns an entry (tUnknownListEntry, rank at 4, the name stored in place at 8); the old unmangled `func_0025F338` is now `func_0025F338__8LobbyMan`. `LobbyMan::func_0025EED8` (was unmangled) posts the AcctLockedEvent after a quick match is aborted. `cFEStateOnlineAgreement::func_001C0540` fills the 178 agreement string IDs (kT_TOS000 to kT_TOS165 plus the lettered clauses).

## sound: cSSXAudio's virtual bases (2026-12-03, opus-2)
- `cStreamSys::GetBankManager()` (no source name) returns the cBankManager through cStreamSys's virtual base
  pointer; it stands in for retail's `[0x118][0]` loads (`(*Unknown118)->` before) without the null check a
  pointer conversion adds. `cSSXAudio::GetMusicSys()` and `GetSpeechSys()` do the same for the 0x118 and 0x5560 bases.
- render/bxshadow (w3, 2026-12-03): `D_004A431C` (float, 3.402823466e+38 = FLT_MAX) and `D_004A4320` (float, -FLT_MAX) are the starting minimum and maximum of cPlayerShadow::CalculateShadowProjection's bone bounds. They sit in .sdata between cSplashToggles::m_CrystalMaxRotationChange and cDepthFog::m_Enable, but retail addresses them with lui/lo (not gp), so bxshadow.cpp declares them as incomplete arrays.
- input/inputmap (w3, 2026-12-03): `0x00321010` `func_00321010__9cInputMap(cInputPad*, int, eButtonModifiers, float x8)` is getValue with a default button modifier and Config[1-8] set first; called by func_00320C18.

## cFERider method names (2026-12-04, w4; replaces the 2026-12-03 pose-helper entry)
The PSP map has no cFERider bodies, but the DWARF of all_in_one_fe.cpp lists the methods the PSP defines out of
line, in source order: cFERider, ~cFERider, setProfileIndex, isLoaded, isVisible, setVisible, getCharID, setCharID,
setSelected, setAnimateBoard, setDrawLayer, updateModelPose, setPose, translate, rotate, setBoardPose,
translateBoard, rotateBoard, getBonePosition, setBonePosition, getBoneQuaternion, setBoneQuaternion, initBoneMap,
queueLoadExtraTextures, cancelAllFiles, init, purge, compileModel, render, update, updateAnimModelParts, getAnimID,
getAnimPercent, speak (with parameter types). The PS2 address order is setVisible, setCharID, initBoneMap,
0x19E7F0, init, purge, cancelAllFiles, 0x19ED80, render, 0x19F138, 0x19F2D0, setPose, ...; the gaps place:
- `queueLoadExtraTextures__8cFERider` (0x19E7F0, was loadModels): between initBoneMap and init/cancelAllFiles in
  both; requests the kind-6 bolt-on files when loadAll, as init calls it.
- `compileModel__8cFERider` (was func_0019ED80): between purge and render in both; compiles the model.
- `update__8cFERider` (was func_0019F138): right after render in both; the per-frame step (re-init after setCharID,
  then one load stage a frame, then animate and pose while visible). cFERiderManager::update calls it.
- `updateModelPose__8cFERider` (was func_0019F2D0, returning bool): defined just before setPose in both. With the
  PSP's void return it now matches (it was 96.93% as bool).
- `translate`/`rotate`/`translateBoard`/`rotateBoard` (`...RC8t4Vector`, `...RC8t4Vectorf`, were func_0019F418,
  F488, F578, F5E8) and `getBonePosition__C8cFERider7tBoneID`, `setBonePosition__8cFERider7tBoneIDRC8t4Vector`,
  `getBoneQuaternion__C8cFERider7tBoneID`, `setBoneQuaternion__8cFERider7tBoneIDRC11tQuaternion` (were F6A8, F6C8,
  F6F0, F718): the same run in both, with the PSP signatures. tBoneID is the PSP enum (14 bones; BoardRoot 12 and
  BoardChild 13 are the two updateModelPose resets), now in ai/rideranim.h and sizing mBoneMap.
- `getAnimID__8cFERider` / `getAnimPercent__8cFERider` (were F740/F760) and `updateAnimModelParts__8cFERider`
  (was F780: shows the equipped bolt-on parts on the model). The PS2 has updateAnimModelParts after the two getters.
- `speak__8cFERider` (was func_001A0358): the last method in both; has cSSXAudio say the customise/select line.
The class declaration (psp_class --methods) also lists getTextureID, addTextureFile, loadTextures, loadModels and
initBoltMap, which the PSP never defines out of line (inlined). The PS2 has them after getTextureID in the order
getTextureID, addTextureFile, loadTextures, loadModels, as declared:
- `getTextureID__8cFERiderPCc` (was func_0019F878): the texture ID of the texture ref with a name, or -1.
- `addTextureFile__8cFERiderPvb` (was func_0019F908): adds each image of a shape file as a "charshp" texture.
- `loadTextures__8cFERiderP13cBEProfileLibii` (was func_0019FBE0) and
  `loadModels__8cFERiderP13cBEProfileLibP14tBEProfileSlotbi` (was func_0019FF00 ...ibi): request the texture /
  model files of the equipped items; init calls loadModels, queueLoadExtraTextures (if loadAll), loadTextures,
  update. Parameter types are from the asm (the PSP declaration has none). The second argument of loadModels walks
  a tBEProfileSlot array (init passes 0).
Still placeholders, with no PSP method that fits (July 17: no cFERider sections):
- `func_0019FA78__8cFERiderP13cBEProfileLib` (was ...i): releases the loaded texture file of every bolt-on not of
  kind 6, and sets mDoneLoadingTextures only when none of kind 6 is still loaded; a null career means the rider's
  own. initBoltMap is the only unplaced loading name left, and this builds no map.
- `func_0019FD58__8cFERider` / `func_001A0100__8cFERider` (were unmangled): once every equipped item's texture /
  model file has loaded, add the textures (through addTextureFile) / the model parts, release the files, and return
  true. The declared bool isDoneLoadingTextures/isDoneLoadingModels match in return type and in the flag test at
  the top, but the PSP has them as plain flag getters (no out-of-line body), and these do the loading work; left
  for review.

## Transition UVs (2026-12-04, manager)
- Note (2026-12-04): `nextSegment__12cAnimChannelRif` (0x351A80, was func_00351A80) is the PSP's cAnimChannel::nextSegment(int&, const float), the one out-of-line helper of cAnimFrame::update/getDeriv on the PS2. The PSP's cAnimChannel/cAnimSegment wrap tChannelRecord/tSegmentRecord; their getSegment/checkTime/getDeriv are inline on the PS2. Declaring those classes is what's left before update/getDeriv can be written.
- replay/replaycache (w3, 2026-12-04): `0x0026D390` `func_0026D390__12cReplayCacheUi(unsigned int frame)` truncates the recording at a frame: the covering command's Count becomes total - frame + 1 and RecordCursor ends after it. Checked PSP + July 17, none found (the PSP cReplayCache has no such method; no July 17 sections).
- ai/control/wipeoutcontrol (w6, 2026-12-04): `D_004A4C08` (small data, a tAnimID; $gp+0x1B18) is the animation ID that cWipeoutControl::playWipeoutStuckAnim and cRider::flagEventWipeout pass as getAIAnimFrame's last argument. The PSP loads the same argument from 0x4C6300, which its map labels kPathRenderOffset (size 0x10, so not a real name for it). Checked PSP + July 17, none found.
- worldpainter/worldpainterquery (spare, 2026-12-04): `0x002C0B30` `func_002C0B30__FPCce(const char* format, ...)` is a compiled-out debug print that returns its format, like replaysaveload's func_002718A8. No callers in retail. Checked PSP + July 17, none found (no PSP counterpart in the worldpainterquery object; no July 17 section).
- `D_004A3744` (0x654(gp)): the cMidiSys, set at the end of its constructor and cleared by its destructor (`_$_8cMidiSys`). `gBankSys (was D_004A3664)` (0x574(gp)) is cleared the same way by `_$_8cBankSys`.
- `SNDmidiinit` and `SNDmidirestore` (snd library, include/snd.h): called by cMidiSys's constructor and destructor. 97D8 registers SNDI_midiserver as a 100 Hz SNDSYS client and sets up sndms (its ssi, smp at 0x700 and lasthandle at 0x7C0); 9880 removes that client (SNDseqstop follows it). Checked PSP + July 17, none found: PS2-only (the PSP has no cMidiSys), probably the seq sublibrary's init/close.
- `func_003D3058` (stream library, include/snd.h): the size of tUnknownMusicStream's "PathfinderOverlay" buffer, `func_003D3058(1, 0)`: func_002AE478() + 0x110 + count * 16, rounded up to 16, plus 16. Checked PSP + July 17, none found: the PSP build has no tUnknownMusicStream (no "SongInstance"/"Pathfinder" code), and July 17 names only linkonce sections.
- ai/control/boardpresscontrol (w5, 2026-12-04): `D_004A1114` and `D_004A111C` (`const t2Vector*`, small data in ai/ai's table at 0x004A1108, split out in config/symbol_addrs.txt) are the two 4-point graphs cBoardPressControl::checkForWipeout evaluates at BoardPressBal.Value (cfmGraphEval) and blends by BalanceSec into the balance slider's rate. They point into .bss (0x004FE920/0x004FE940); the word before each points at a float table in .sdata (0x004A61F0/0x004A6210).
- be/beintnewrace (w4, 2026-12-04): `0x00145818` `func_00145818__19cBENewRaceInterfacei(int)` maps an event to 0-4 in blocks (0-4 -> 0, 5-7 -> 1, 8-10 -> 2, 11-13 -> 3, 14-16 and anything else -> 4); the sibling of func_00145870, unreferenced in the PS2 code. No PSP or July 17 name (checked psp_class --methods cBENewRaceInterface and the map).
- _Unknown/func_002EA538 (w4, 2026-12-04): `0x002EA538` `func_002EA538__FPP13cBoardTrailFXi(cBoardTrailFX** trails, int count)` draws the board trails of count riders in one pass (pushes a draw state, walks each trail's samples). PS2 only: cAI::render calls it where the PSP build calls cRiderHandler::renderBoardTrailFX per rider. A free function because it never uses a0 as this (a0 is the array). No PSP or July 17 name (psp_class --methods cBoardTrailFX: reset, update, render, initialize, shouldSample, shouldPlow, replay frame I/O).
- be/beintbagt (spare, 2026-12-04): `0x00150558` `func_00150558__FiP16tUnknownBAGTData(int character, tUnknownBAGTData* data)` sets up a character's default uber variants for the first 15 grab slots and their variant masks. Its only caller is cBEProfileLib::func_00151600 (new profile setup). Checked PSP + July 17, none found (no PSP counterpart in cBEBAGTInterface or the map; July 17 only has the BAGT inlines and vtable).

## realcore/file/cmn/locatbig (2026-12-05, w6)

- `func_003E2740`, `func_003E2D60`, `func_003E2DA8`, `func_003E2E50`, `func_003E2F70`, `func_003E2FC8`: PS2-only
  BIG helpers with no PSP counterpart and no July 17 name (checked both). 0x003E2740 returns the version from
  BIG_debuginfo; 0x003E2D60/0x003E2DA8 return the address of member number `index`, and 0x003E2F70/0x003E2FC8
  copy its name (each pair through BIG_locateentry and BIG_locateentryz); 0x003E2E50 runs BIG_locate over a
  comma-separated name list. Declared in include/filesys.h.
- `func_003E2490` (its own `_UnknownLib` C unit): a case-insensitive strcmp sitting just before BIG_typeofheader,
  where the PSP has `BIG_stricmp(const char*, const char*)` (0x0032823C, just before its BIG_typeofheader).
  BIG_locateentryz calls it. It probably belongs to locatbig (a split and a rename for the naming pass).

## camera/race/racealgorithms static data (2026-12-04, w2)

- `CamAxisFlip (was D_004C53A0)` (t4Matrix, camera/race/racealgorithms): built by the unit's static initialiser as t4Matrix(0,-1,0,0, 0,0,1,0, 1,0,0,0, 0,0,0,1) (columns), so x = -y, y = z, z = x: a world-to-camera axis swap. camera/camera's cSimpleCamera::updateCamMat, cCamera::updateCamMat and tUnknownFECamera::func_0015E050 load it where a view matrix starts (all three now use it). No PSP name found: the PSP builds it at 0x4D3EA0 in __sti__all_in_one_camera_cpp, but no DWARF variable carries it.
- `persistentTypeInitializer` (racealgorithms): the static cPersistentTypeInitializer object; the PSP has the type and its constructor but no variable name.
- bx/appman (w2, 2026-12-04): `0x00319D18` `func_00319D18__Fii(int, int)` is a PS2-only stub (returns 0) that cAppMan::mainLoop calls with (1, 1) after deleting the outgoing module. The signature is inferred from that call. No PSP counterpart (the PSP mainLoop makes no such call), and no July 17 name.
- SND globals (2026-12-04): `0x0044C46C` `D_0044C46C` and `0x0044C470` `D_0044C470` are the lock/unlock hooks SNDSYS_entercritical/leavecritical call, the PSP's Snd::gMutexLockFn/gMutexUnlockFn; SND 8.03 probably predates the Snd namespace, so the plain names need a PS2 source before they're used.
- DirtySock 0x3EFC68-0x3F17D8 (2026-12-05): 33 unnamed `_UnknownLib` functions between DispList and NetConn, called
  mostly from online/lobbyman (`func_003F00D8` 12 calls, `func_003F0610` 8, `func_003EFED0` 7), so most likely
  the rest of the lobby API or a lobby helper object. Neither Burnout 3 nor the PSP links a lobby API, and size
  runs against all of Burnout 3 found only coincidences. Name them from LobbyMan's call sites (arguments, the
  tags they build).
- EA library stubs (2026-12-05): 28 one-function `_UnknownLib` C units in the SND/realcore range now have C
  (trivial returns and wrappers, e.g. `func_003B1270` = `func_003B1300(1)`, `func_003C42D8` passes a fifth
  argument of 10 to `func_003C4788`). Their callees' signatures are declared locally as `int f();` until the
  real names and types are known; name them from the PSP SND/realcore map or July 17 when their files are placed.

## realcore/file/cmn/hlafile (2026-12-05, w6)

- `func_003DF3C0__FiiPv`, `func_003DF808__FiiPvi`, `func_003DF8E8__FiPFi_v`: three PS2-only ASYNCFILE helpers
  with no PSP counterpart and no July 17 name. 0x003DF808 reads `size` bytes at an offset from a file that is
  already open, as a request (`(handle, offset, address, size)`, returns the request id); 0x003DF3C0 is its read
  callback (loadfilereadcallback, but finishing instead of closing); 0x003DF8E8 sets a request callback and
  calls it at once when the request has already finished. Nothing in the game calls 0x003DF808 or 0x003DF8E8.
- hlafile statics: `D_00519BF0` (numrequests), `D_00519C00` (requestidcounter) and
  `D_00519C08` (mutex) carry the PSP static names in comments. 0x00519BF8 is named `freequeue` (a REQUESTQUEUE;
  it used to be misnamed gFileSysOpts).
- snd stream setters next to snd/cmn/sst3dpos (the PSP build links empty `sstvol.c`, `ssttmul.c`, `sststat.c`, `sstsetgl.c` and `ssthold.c` objects, so those are the likely files, but it has none of the functions): `SNDSTRM_vol(handle, volume)` sets the stream's volume (byte at +0xEC, then SNDvol), `SNDSTRM_autovol(handle, fadeTime, volume)` fades it (SNDautovol with fadeTime / 10), `SNDSTRM_getprogvol(handle)` returns it (the voice's, or the stored one), `func_003B8010(handle, value)` (byte at +0xF0, voice call `func_003B8700`), `SNDSTRM_fxlevel(handle, index, value)` (byte at +0xF1, `SNDfxlevel`), `SNDSTRM_lowpass(handle, value)` (short at +0x100, `SNDCTRL_lowpass`), `SNDSTRM_timemult(handle, value)` (short at +0xFA, `SNDCTRL_timemult`) and `SNDSTRM_setgreedylevel(handle, value)` (passes the value to the realcore stream through `STREAM_setgreedylevel`, which stores it at the stream's +0x44 and may call `STREAM_setgreedystate`; `sstsetgl` may be 'set greedy level'). `SNDCTRL_getprogvol(handle)` reads a voice's volume. All are declared in include/snd.h and include/stream.h.
- be/beintsavefile: `func_001515B8__13cBEProfileLib` runs on each of a player's ten careers at the end of `cBESaveInterface::loadSaveProfile`, after the career's `Unknown288` table pointer (saved before the copy) is put back; it rebuilds whatever that table indexes. `tSavedPlayerControl` (beintsavefile.cpp) is a descriptive name for the save game's per-player record: iUseDualShock in bit 0 and cControlMap in bits 1-8.

## main/gamemodehandler: cGMFreestyleHandler helpers (2026-12-06, manager)
- `cGMFreestyleHandler::func_00239938()` and `func_00239AA0()`: called by init when a new event starts (the manager's Unknown84 is 1), after the scores are cleared. No PSP counterpart found (the PSP has no cGMFreestyleHandler functions in its line table).
- `func_00239938` fills the manager's character slots: the player, the rival, then the other characters shuffled (outside the world circuit the last of them replaces the rival).
- `func_00239AA0` starts the heats' scores: the humans' are cleared, the computer riders get posted scores for each heat (func_001453D0; outside the world circuit the first heat's score for all three).

## sound: cSSXAudio::func_002A4B68 (2026-12-06, manager)
- `cSSXAudio::func_002A4B68()` (0x002A4B68, still an `_Unknown` unit after sound/ssxSpeech): stops speech slot 0 (`func_002B11B0`) when `cMusicSys::func_002B49E0()` returns 0x191. Called at the end of cGFTrackStartState::gainFocus. No PSP counterpart found.

## ai/rider: func_002105B0 (2026-12-06, manager)
- `func_002105B0(int aiIndex)` (0x002105B0, an `_Unknown` unit): stores 1 in the first word of rider aiIndex's
  0x18-byte record at `D_004C8BC8`. cRider::putAt calls it with AIIndex where the PSP calls
  `cRiderDebug::spewRiderDataMessage(this, eRDM_TELEPORT, eSRDM_SPEW_POINT_TOO)`, so it may flag a teleport, but
  the PSP function takes the rider and two enums, so the name isn't carried over.

## spch (EA speech library): unnamed leftovers (2026-12-06, manager)
- `func_003D8028(int channel)` (lib/spch/spchevnt): returns `D_0044FFF8.counts[channel]`, the channel's queued event
  count. No NASCAR 2005 / FIFA 2005 / NFS MW symbol fits.
- `func_003D8598` (lib/spch/spchevnt, not decompiled): 0x30 bytes after iSPCH_EventInFollowGroup; NASCAR has
  iSPCH_TestEventPriority and iSPCH_Callback_EventRule as candidates.
- `func_003DB3B8(value, ignore, EventSpec*)` (lib/spch/spchrule) and `func_003DB978` (lib/spch/spchsamp; clears an UnkSpan).
- The library's globals (`D_004A4820` gSPCH_Initialized, `D_004A4824` gVoxBanks, `D_004A4828` gNumBanks,
  `D_004A4834` gGameNum, `D_004A4838` gDataRate, `D_0044FFB8` gEventDats, `D_0044FFF8` gVoxEvents, `D_00450660`
  gVoxInGame, `D_004506A0` gFilterSetting, `D_004506E0` _SpchPick_iWeightMultipliers, `D_0044FF90` gCallbacks,
  `D_0044FFA8` gExtVecs): the names in quotes are the NFL Street 2 decomp's, taken from NASCAR 2005's symbols; not
  applied yet. `Unk*` structs in lib/spch/spchpriv.h still need their fields named.

## sound/ssxSFX: board loop starters (2026-12-07, manager)
- `D_004A3688`, `D_004A3690`, `D_004A3698`, `D_004A36A0` (.sdata, 8 bytes each): pointers to member used as play callbacks by BeginChatter, BeginGlide (local human, then computer rider) and BeginCarve. Probably HandleChatter, HandleGlide, the computer riders' glide handler and HandleCarve; the values haven't been read back to confirm.

## mem: realcore memory library leftovers (2026-12-07, manager)
- `func_002516F0` (after mem/memblock): clears the class table memclass.
- `func_00252650` (mem/memstd): returns the block header's type word. FIFA's memstd.o has MEM_name in this place, but a name isn't a type, so it stays unnamed.
- `func_00252688` (mem/memstd): sets the text pointer func_00252660 reads.
- `func_002523D0` (after mem/memfree): the library's own free (locks the class mutex, merges free neighbours); MEM_free itself only calls operator delete[].
- `func_002525F8` (cMemMan::blockSize, still asm: an out-of-line copy of the header inline), `func_002526B8` (decompiled, `void* func_002526B8(void* ptr, unsigned int size)`): mutex-guarded calls into cMemMan (internalBlockSize, func_00319BD8).
- `func_00252FC8` to `func_002530D0` (decompiled): seven wrappers of MEM_allocaligna and _MEM_allocaligna with fixed arguments (func_00252FC8 aligns to 0x80 and takes name, size, flags; func_00252FF0/00253018 take name, size, flags; the last four take only a size).
- `func_00251CF0`, `func_00251CF8` (decompiled): return 0.


## online/lobbyman: handlers batch (2026-12-07, manager)
- `BuddyMan::func_002610D0()`: onrosterupdate calls it when the first full roster has arrived.
- `func_002634C0(ref, arg, reca, recb)`: the buddy list's DispListSort compare function.
- `online::tUnknownUserInfoEvent` (type 0x10D, 0x164 bytes, vtable 0x481110): a player's details (texts M, N, A; numbers P, F; record). July 17 has no such class.
- LobbyMan `Unknown104[]`: onPlayerFound stores START + RANGE by SEQN; `Unknown44`: cleared by onQuickMatchResponse.
- `LobbyMan::func_0025A730(player, address)`: onplaymsg passes a player's name and the address the lobby sent for them (FROM for the host, ADDR for the opponent); the result is kept as the address to use.
- `func_00259098(object, int, int)`: onplaymsg calls it with func_002591D0()'s object, LobbyMan's UnknownA4 and 0, before posting event 0xEF.
- `func_003EFD30(text, len, out, max)` (DirtySock): decodes the login reply's CPAT field into LobbyMan's Unknown1C.
- `BuddyMan::func_00262A08(name)` returns a count for a sender (onReceiveMessage drops an older message when it is over 30); `BuddyMan::func_00261CD0(sender, text, time)` stores a received message; `BuddyMan::func_unknownDropMessageFrom(name)` is the inline loop that deletes the first stored message from a sender.
- LobbyMan chat helpers (onchatmsg): `func_0025AB40(player, text)` takes a chat line; `func_0025FB80(player, reply)` answers a private message with "ignore", "abortChal" or "badversion"; `func_0025FA48(player)` / `func_0025FAD0(player)` handle "lockChal" in states 0x16 / 0x17; `BuddyMan::func_00262AF0(player, 12 values, text)` takes a received "challenge".
- BuddyMan roster helpers (online/lobbyman): `func_002620D8(name, kind, result, existing)` adds a roster record (kind 0 buddy, 1 blocked, 2 temporary; result 1/2 when the 40/10 limits are hit, 3 for our own name); `func_00261EF8(name, kind, result)` replaces the record a player has; `func_00262280()` / `func_002622F0()` count the regular and the temporary entries; `func_00262620(index)` / `func_00262658(index)` return the entry when its flag 4 (buddy) / 0x200 (blocked) is set, `func_00262390` / `func_002623E0` as bools, `func_00262360(name)` / `func_002623B0(name)` by name; `func_00262EC0(index)` removes a temporary buddy. The roster record is `tUnknownBuddy` (name at 0, flags at 0xA8; DirtySock's own struct name isn't known).
- `func_00266F38(voip)` (0x266F38): returns func_003F6C40's value for the VoIP object; the lobby login sets hardware flag 0x100 when bit 4 is set (a headset).
- `0x00267128`: BuddyMan's message vector `_M_insert_aux`. The July 17 symbol (`BXAllocator<cBXString*>`) is on the copy at 0x1DB918, so this one is named with `BXAllocator<cPrivateMessage*>` to keep them apart; the real allocator type is probably the same.
- LobbyMan request senders: `func_0025C610()` login ('auth'), `func_0025B9C8(account)` create account ('acct'), `func_0025BF18(account)` edit account ('edit'). `func_00259198()` / `func_002591A8()` return the language ("en") and country ("US") codes.
- More BuddyMan helpers (online/lobbyman): `func_00262E20(player)` the index of the player's challenge; `func_00263018(player)` drops it; `func_00262950(index)` / `func_00262A08(name)` count a buddy's messages; `func_002628C0(kind)` returns kind (0 to 3) when the buddy API exists; `func_00263338(index)` and `func_002633F8(index)` test a roster entry (byte 0xA7 bit 0 or temporary; its "S" tag field equal to UnknownEC).
- BuddyMan lifecycle (online/lobbyman): `func_00260F80()` creates the instance, `func_00261008()` shuts it down and deletes it, `func_00261248(...)` connects, `func_002613C8()` reconnects with the stored details, `func_002614E8(resource)` creates the buddy API, `func_00261490()` runs it each frame, `func_00261408()` resets the connection state, `func_00261530()` shuts the API down, `func_00261070()` deletes the stored messages, `func_002610D0()` makes message senders temporary buddies, `func_00262690(player, message)` sends a message, `func_00262768(...)` sends the presence. `func_00259288(record, reclen, name, value)` sets a text field with a leading "'" replaced by "`".
- dirtysock/buddyapi (0x3EFE20-0x3F2220), still unnamed after the Burnout 3 pass: `func_003F0610` (changes the connection state and calls the connect callback; in _BuddyApiStatus's place but a third of its size), `func_003F0800` (BuddyApiStatus by size and place), `func_003F0808`.
- realcore/system/cmn/validadr: `func_003E62B0` (0x20 bytes, after MEMSYS_validaddress): `break` when the word at 0x00450DA4 is set; 0x3ADEC8 and 0x3AED40 call it. FIFA 2005's validadr.cpp.obj may name it.
- main/gamerender, PS2 only: `cUnknownPatchPass` (0x22C1B0 constructor, 0x22C3B8 destructor, `func_0022C410` adds a patch) is the terrain patch pass on cGame::renderPatches' stack; `D_004A2A10` is its edge level-of-detail table. `func_00229F30` and `func_00229F88` copy matrices to VU0 data memory.
- LobbyMan (online/lobbyman, 2026-12-07): `func_0025B6D8(address)` connects to the lobby (by address, or by looking up "ps2ssx04.ea.com"); `func_0025EED8()` asks for a quick match; `func_0025F4C0(player, controller)` sends a challenge; `func_0025F628(post, notify)` backs out of a challenge or game; `func_0025F740(event)` leaves state 0x19; `func_0025E6D0(name)` asks for a player's details; `func_0025E420(start, range, cancel)` asks for part of a rank list. `gLobbyServerAddress` is the lobby address used when one is given, `D_004A3180` a number added to 4 for the CHAN field.
- dirtysock/lobbyapi (0x3E76A8-0x3EAE68), still unnamed after the Burnout 3 pass: `func_003E7C40`, `func_003E7F70` (ends the connection and tells the connect callback 'disc'; no Burnout 3 name matched), `func_003E8248` (0x18, LobbyMan calls it 8 times), `func_003E8368` (builds the lists and sends a request), `func_003E8AF8`, `func_003E8F08` (acts like LobbyApiInfoInt, but Burnout 3's order and size don't support it), `func_003E8FB8`, `func_003E9160`, `func_003E94F0` (the server ping callback; acts like _LobbyApiPingServerCb, but Burnout 3's order and size don't support it).
- netgame/netgameutil callers in LobbyMan (2026-12-07): `func_003E7120(ref, kind, name)` advertises the persona under "SSX-PS2-2004" and `func_003E7218(ref, kind, name)` returns the address of the machine advertising a name (DirtySDK's NetGameUtilAdvert and NetGameUtilLocate have these shapes; no symbol table confirms them yet). LobbyMan's small helpers: `func_0025A650()` makes the advertiser (UnknownF4) once the persona is known, `func_0025A6F8()` destroys it, `func_0025A730(player, address)` prefers a located address, `func_0025AA98()` disconnects and destroys the lobby API, `func_0025AAE0(message)` sends 'mesg', `func_0025D770(room)` sends 'peek', `func_0025D800(room, password)` joins the room at index, `func_0025DD08(player, address)` pings a player, `func_0025F120()`/`func_0025F1B0()` count the rooms/players shown, `func_0025F150(room)`/`func_0025F180(room)` give a room's name and locked flag, `func_0025CD28(persona)` passes a persona name to `func_0025CD50`. `tUnknownRoom` is the room record (flags at 0xA, name at 0x1C).
- LobbyMan list and challenge helpers (online/lobbyman, 2026-12-07): `func_0025A850()` frees the 29 rank lists, `func_0025A8B0()` frees the room, player and third (Unknown64) lists and the name lookup; `func_0025CD50(persona)` selects a persona ('pers' with PERS, MID, PID and CDEV; event 0xD9) and stores its name in Unknown80; `func_0025F1E0`/`func_0025F248`/`func_0025F288` read a shown player's name, flag bit 21 and record (`tUnknownLobbyUser`); `func_0025F388` reads a rank-list entry; `func_0025F430()` is true in a room; `func_0025F858()` sends an empty 'chal'; `func_0025FA48`/`func_0025FAD0(player)` send 'chal' with HOST=1 (state 0x15) or HOST=0 (state 0x18); `func_0025FC70(player, state)` sends "lockChal" and posts event 0x110; `func_0025FB58`, `func_0025FC28` ("decline"), `func_0025FC48` ("abortChal"). `func_00268EA0` is the lobby callback that calls `func_0025F8A0` through the member pointer at `D_004A3248`. `D_004A5154` is a float set to 21 when "lockChal" goes out.
- LobbyMan setup and callbacks (online/lobbyman, 2026-12-07): `func_0025A948()` makes the lobby API (PROD "SSX-PS2-2004", VERS "PS2/Beta 1.04-Sep 17 2003", LANG, SLUS) and sets the four message callbacks with `func_003E8248(ref, kind, callback, userData)` (kinds 0 incoming, 1 chat, 3 connection, 4 play); `func_0025A778()` makes the room, player and third lists; `func_0025AB40(player, text)` posts a ChatEvent; `func_0025F8A0(msg)` handles a 'chal' reply by its MODE; `func_0025FB80(player, reply)` sends a private 'mesg' (PRIV, TEXT, ATTR) with callback `func_00268EC8`; `func_00260E50(error)` is the error text. DispList callbacks: `func_00259398`/`func_002593B8` sort rooms/players by name, `func_002593D8` filters players by flag bit 21, `func_002593F0`/`func_00259400` sort rank lists. `func_002591E8(size)` and `func_00259210(ptr)` are the "Lobby" allocate/free hooks the DirtySock library calls (decompiled, declared extern "C" in include/dirtysock.h).
- Connection managers (online/lobbyman, 2026-12-07): `tUnknownConnMan` (in cRealFE at 0xB5AB0; vtable `_vt$15tUnknownConnMan` at 0x4810C0) has `func_002636A8(netConn)` (starts the connection; timeout `kLobbyTimeoutBroadband` = 60 s on broadband, else `kLobbyTimeoutDefault` = 180 s) and `func_002636F0(error)` (resets the buddy and lobby managers, disconnects, posts a NetErrorEvent). `func_002591B8()`/`func_002591D0()` return cRealFE's ConnMan/GameConnMan. `LobbyMan::func_00260C68(msg)` posts a reply's error and event 0x101.
- `cSetupMan` (online/setupman, 2026-12-07): no source names for its methods. It sets up a challenge race between the two machines over a cCommSystem channel with 0x14-byte `tUnknownSetupMsg`s in `tGameCommPacket`s, and posts lobby events 0xF3-0xF8, 0x10C and the two data events `tUnknownSetupRowEvent` (0xFB) and `tUnknownSetupSettingEvent` (0xFC). `func_00264960`/`func_00264990` allocate and free a packet, `func_002649B0` reads one, `func_00264BE8` sends; `func_00264F88`-`func_00265290` handle character choices (`mState` 1-5), `func_00265458`/`func_00265568` rule rows, `func_00265688`/`func_00265700` confirm and take back, `func_00265768` leaves. Their meanings come from the front-end callers (fe/festateruleselect, fe/festatenetchallenge). `func_002642B8` (the update and message handler) is still asm.
- render/bxps2intc (0x361E30-0x3623D8, 2026-12-07): the class is `tUnknownPS2IntC` (real name not known; members mIntCID/mDMACID from July 17 asserts), instance `D_005059D8`. `func_00361EB8` sets it up, `func_00361F40` shuts it down, `func_00361F98`/`func_00362008` add/remove an interrupt handler, `func_00362058`/`func_003620C8` a DMA handler, `func_00361F60` clears the three counter pairs at 0x80. `func_00362340` (VIF1) and `func_003623A8` (VU1) are the handlers; with `func_00362120`/`func_00362230` (save/restore of the 32 FPU registers) they are hand-written assembly. `func_00361F90` is empty.
- render/bxps2ds (0x3623D8-0x364360, 2026-12-07): 15 functions placed by file order, none decompiled. `tUnknownGSPacket` (count at 0x0, write pointer at 0x4) appends GS register writes: `func_003623D8` SCISSOR, `func_00362448` TEXFLUSH, `func_00362478` ALPHA (a 22-case switch), `func_003625C0` CLAMP, `func_00362660` ZBUF, `func_003626D8` TEST. `tUnknownDMAChainer::func_00362978` links DMA blocks into a chain (first block at 0xC, last closing tag at 0x10). `func_003627A8` closes the list with its tags (partial); eight larger functions after it are not started.
- Second small batch (2026-12-07): `cUIState::func_0039E438(char ctrl)` sets controller ctrl's bit in mCtrlBits (all bits when ctrl is negative) and `func_0039E470(char ctrl)` clears it; neither is out of line in the PSP build. `cMonitor::func_002ADD78(int slot)` resets one monitor instance; `cBankMonitor::func_002ADDA0()` resets all 48. `func_00252650(void* data)` returns a memory block's type word, `func_00252658` its name (always null), `func_00252660` / `func_00252688` read / store the text pointer kept (unaligned) 4 bytes after the data of a block whose type has bit 0x800. `cAnimFrame::func_00351410` / `func_00351448` write / read the 0x40 bytes of Seg to / from a replay frame. `cInput::func_00320C18(state, modifier, c1..c8)` is cInputMap::func_00321010 for the input's own pad. `func_00398A60(float&, float&)` (ui/uiicon) swaps two floats.
- Small-function batch (2026-12-07): `cSSXAudio::func_00289D60(int mode)` maps an audio mode to its speaker list entry (func_00289DC0 passes mAudioMode; it doesn't use this). `func_001E12F0()` runs once from `func_001E1458` (flag `D_004A20C8`); `func_001E14C0(int)` runs from it with 1 when more than 600 ticks have passed since `D_004A20BC` (the tick of the last call), both only while the message centre overlay is closed (`D_004A20C0` == 0). `func_001E2648(location, rank)` / `func_001E2828(location, rank)` are func_001E25D8's handlers for game events 4 and 5. `func_001E2518()` / `func_001E2578()` set message flag 0x3C / 0x38 once and add message 0xFF / 0xFB, never during replay playback. `func_0031B008(file, argc, argv)` shuts the disc and SIF down and calls LoadExecPS2; `func_00256088()` runs it on "cdrom0:\\NETGUI\\NTGUI.ELF;1" with the one-entry argv at `D_004A2EC0`. `func_00371D10(madr, sadr, qwc, flags)` is the toSPR counterpart of func_00371DD8; `D_004A5B84` is the scratchpad address func_0038F708 / func_0038F738 copy through. `tUnknownIopLoader::func_00319690(path, name)` builds a module's path for func_00319718, which retries sceSifLoadModule while it fails with retry set or with -0xCC; `func_003197D0` loads "MSIFRPC.IRX". `cSpring::writeToReplayFrame(cBxReplayFrame*)` writes the spring into a replay frame (cFlexBridgeNode::writeToReplayFrame). `D_004D3E98` is the table of int pointers `func_002ADFB0` indexes; `D_004C8BC8` the 0x18-byte per-rider records whose first word `func_002105B0` sets. cGraphicsMan `Unknown278` / `Unknown27C` (set by cPS2GraphicsMan::func_00369890), `Unknown280` (256 tTextureRef copied by func_00369690) and `UnknownE80` (their count); cPS2GraphicsMan `Unknown6C64` / `Unknown6CA4` / `Unknown6CD4` are per-view copies of the cDepthFog, cScreenTint and cLightGlow statics. cSSXAudio `Unknown5738` is the int func_0029F088(0) returns. The eight online screens that override `cFEStateNet::func_001DE870` (cFEStateLogin, cFEStateCreateStep1/2, cFEStateCreateDuplicate, cFEUseExistingAccount, cFEStateSelectPersona, cFEStateAuthDNAS, cFEStateNetConfig) return false. `func_0014ABE0` is still a stub: see docs/problematic_functions.md.

## realcore/file/ps2/filesys: unnamed functions and data

No symbol table has names for these (config/symbol_addrs.txt, the PSP map and July 17 checked).

- `func_003DCF10` / `func_003DCF40`: an operation's error code / userdata.
- `func_003DD878`: queues an operation that does nothing (FOPTYPE_null).
- `func_003DDE50`: sets the priority limit of the operations that may start, then runs the queue.
- `func_003DDE78` / `func_003DDF80`: set / copy the current directory (`currentdirectory`, 0x100 bytes). A leading disc
  (`D_00450C08`, 3 characters) or host (`D_00450C50`) prefix also selects the device.
## realcore/system/ps2/threads: unnamed functions and data

- `func_003E5068`: undoes THREAD_init.
- `func_003E5098`: THREAD_createparam with a null thread argument.
- `func_003E5498`: a thread's current priority (null = main thread, -1 = calling thread).
- `D_0051ED88`: the mutex THREAD_init creates.
- `D_00450DF8`: the main THREAD (PSP static s_PspMainThread). `D_0051ED88`: the mutex THREAD_init creates.
- realcore/file/cmn/stream (2026-12-07; July 17 checked, no names): `func_003E15E8(handle)` returns the id of the
  request that the tap's next chunk belongs to (0 when the tap has nothing to get); `func_003E16B0(handle, request)`
  returns that request's state (`REQUESTSTRUCTtag::active`; 0 when the id is not queued). `Unknown114` (new) is the
  memory pointer of a `STREAM_queuemem` request.
- `D_0044C474` (snd library, src/snd/cmn/smidi.cpp): int, the index into sndms.smp of the partial SNDI_midiparsenoteon used last; it searches round robin from the next one. Checked the PSP data export and July 17: no name found.

## sound/ssxSFX: leftovers (2026-12-07, w3; PSP map, psp_class --methods and July 17 checked, no names)
- `cSSXAudio::func_00290FD0(int view)`: second slot of `_vt$9cSSXAudio` (July 17 has the same two-slot table,
  unnamed). 3 normally; in the air with at most 3 seconds left, 0 to 2 by the view's trick power.
- `cSSXAudio::func_00291438(float)`: a per-frame step of Update; replays patch 16 of bank 8 on volume control 5,
  keeping the handle in `Unknown5FCC`.
- `cSSXAudio::func_002906B8`: is the PSP's `cBankSys::SFX_End()` (same callers and calls; touches only cBankSys's
  members). Not applied: sound/banksys was claimed when this was checked.
- `cSSXAudio::func_002906B8`: lead, not applied. The PSP's SFX_Play2D calls `cBankSys::SFX_End()` where the
  PS2's calls this.
- `cSSXAudio::func_002906B8`: second lead, not applied (w7, 2026-12-09). The PSP's `cSSXAudio::PlayGrunt` calls `cBankSys::SFX_Begin(int, int)` at the point where the PS2's `PlayGrunt` (0x0029F660) calls this, and the PS2 callers use its return as a sound handle. So it may be SFX_Begin rather than SFX_End. The class (cSSXAudio vs cBankSys) and the signature differ, so it stays unnamed.
- main/ssxapp: `D_004A29C8` and `D_004A29CC` (the model and rewards big file names) and `D_00442100` (the 11 character texture big file names) that cSSXApp::initload adds.
- main/ssxapp: `func_00256188__Fv` (adds data from D_004803D0 as one more big file) and `func_0031A6B8__Fv`, both called by cSSXApp::initload.
- world/chunkresolve: `func_003AD188__Fv` (returns the running game) and `func_003AD198__Fv` (returns its occlusion manager), called by cPS2ChunkResolve::resolve.
- world/chunkresolve: `func_002105D0__FPc`, which takes a loaded chunk of stream data type 21.
- object/fencenode: `D_0044AFD0`, float[8] sin(i·π/7), the half sine wave cFenceNode::updateGrid bends the fence grid by.
- _Unknown/func_00329CE0: `func_00329CE0__C16cRiderSphereTreeR9tBoundBox`, the box around every collision sphere ignoring the mask; nothing in retail calls it and the PSP build has no counterpart.
- dirtysock/rpc-e: `D_0051F0C0`, RpcStateT, the rpc layer's state (command table, call queue, thread, alarms, vblank cycle count).
- dirtysock/rpc-e: `D_004A4BB0` (gp+0x1AC0), set once RpcStartEE has run; RpcAliveEE returns it.
- dirtysock/rpc-e: `D_004A5B04` (gp+0x2A14), volatile, set while _RpcThread sleeps.
- dirtysock/cryptssc2: `D_004A4B9C` (gp+0x1AAC), set once the shared SSC2 state `D_0051EEF8` has been keyed from `D_00497008`; `D_00497018` is the second key CryptSSC2StringEncrypt mixes in.
- dirtysock/cryptmd5: `D_004A4B98` (gp+0x1AA8), pointer to the hex digit string CryptMD5Final writes with.
- dirtysock/protoname-e: `D_0051F000`, `D_0051F010`, `D_0051F020`, the RpcCallT bindings of _SocketLookupDone, _SocketLookupFree and _SocketLookup (probably function statics).
- dirtysock/protoping-e: `D_0051EEE8`, ProtoPingResponse's RpcCallT binding.
- dirtysock/rpc-e: `D_004A5B00` (gp+0x2A10), volatile, set while RpcDone waits on the queue semaphore.
- dirtysock/tags: `func_003EF088`, returns 0; TagFieldSetEpoch calls it for the current time when given 0 (a stubbed-out clock, DirtySock's time call).
- online/lobbyman (uncalled members, argument types from the registers): `LobbyMan::func_0025C878()` cancels the pending request in state 8; `LobbyMan::func_0025EAA0(const char*)` sends an 'onln' request for a persona with onchallengeresponse as the callback; `LobbyMan::func_0025F478(int, int)` challenges the player at an index; `BuddyMan::func_00262AB0(const cBXString&)` is true when there is any message (it compares the first sender but ignores the result).
- online/lobbyman (more uncalled ones): `func_00259468(void*, void*, void*, void*)` sorts the player list by connection quality; `LobbyMan::func_0025DD68(int)` pings the shown player at an index; `BuddyMan::func_002631E0(const cBXString&)` is func_00263128 with a cBXString. tUnknownLobbyUser 0x30 is the address the lobby sent for the player.
- online/lobbyman: `LobbyMan::func_0025BC48(LobbyApiMsgT*)` (was `int`) takes the OPTS account-name offers; `LobbyMan::func_0025EE20(void**, int)` (was `int, int`) sends the quick match with festatenetmainmenu's five picked options; `BuddyMan::func_00263500(const cPrivateMessage*)` (uncalled) removes a message, starting its search at end(). `func_003E8F08` (dirtysock/lobbyapi) is the lobby's number for a tag ('slot').
- be/bedbreward: `cBERewardDB::func_0015AEC0()` finishes an async init(true): when the front end's bolt file manager has the rewards file, it calls initRewards on it and releases the slot (no PSP equivalent).
- _Unknown/cScreenKeyboard (no PSP or July 17 copy of the class): `cScreenKeyboard::func_001805D8(const char*)` sets the text with the cursor at its end; `func_00180618`, `func_00180678`, `func_001806D8`, `func_00180768` move the selected key left, right, up and down; `func_001807C8` toggles shift; `func_001807D8` returns the text masked with `*`; `func_00180840` presses the selected key (event 0xD to the state for END, else 0xC); `func_001809B0(int, char*)` and `func_00180A90(int, char*)` build a key's "keyboard_" and "cursor_" widget names.
- fe inline copies with no callers or vtable references (class unknown): `func_001DE280` (festateprofile.h run, stores a1 at 0x27C), `func_001DF778` (festatenetmainmenu.h run, returns the word at 0x6D0), `func_001E0570` (festatebigradio.h run, returns the word at 0x74).
- be/beintcharacter (2026-12-09): `cBECharacterInterface::func_0014F108(int rider)`, `func_0014F1B0` and `func_0014F1E0` return strings from the rider's tBECharacterDB record; `func_0014F170` and `func_0014F210` return ints from it. No PSP names (getIsFemale, next to them, is PSP-named).
- main/loadscreens: `cInitLoadScreen::func_00243AD8()` sets progressive; `cGameLoadScreen::func_00243BF0(int)` and `cFELoadScreen::func_00243C70(int)` return mTexID[index].
- fe/festatenetbase: `func_001DE890()` sets Unknown6B0 to 1; `func_001DE8A0(int)` sets Unknown6C4.
- fe/messagecenter (the message categories, table D_00441630 of 61 tUnknownMessageCategory): `func_001E12F0` sets each category's count and first item; `func_001E14C0(type)` runs `func_001E1548(category)` (empty) for unflagged categories of a type or type 5; `func_001E1A30`, `func_001E1AD0(category, character)` picks a record for a character (0x100 for none); `func_001E1C10(peak)` posts a peak's message; `func_001E1DD0(peak, event, unknown)` sets flags for game events 6-11; `func_001E1EB8`; `func_001E20D0`/`func_001E2220(peak, second)` post a peak's first or second record; `func_001E2370`, `func_001E2428`; `func_001E2648`/`func_001E2828(location, rank)` post a location's rank message once; `func_001E2A08(character, tick)` posts another rider's message; `func_001E2B38(character)` gives a character's category. Helpers: `func_001E3A30(i)` tests and `func_001E3A78(i, set)` sets a category's flag, `func_001E2FE0(item, unsigned char)` posts a message, `func_001E32C8(int)`.
- sound/ssxaudio.h inline run (2026-12-09): `func_002BAD30` sets Unknown578C and Unknown6254 to 1 and Unknown5790 to 0; `func_002BAD48` returns Unknown578C. Retail-only (no July 17 linkonce copy; GetFirstTimeOnPeak next to them reads Unknown5790).
- render/particle.h: `func_003965B8` returns `this` (the copy just before cStaticEmitter::getBoundBox; class unknown).
- inline-copy runs placed in batch 19 (2026-12-09), class unknown: `func_001411A0` (returns the word at 0x44), `func_001411B0` (word at 0) and `func_001411B8` (this + 0x30), between the motion/control destructors around inline/uiengine_1411A8; `func_002688E0` (a second destructor copy that sets `_vt$15cPrivateMessage` and frees three cBXStrings; the PSP-named one is in inline/fe_1DCAC0), `func_00268950` (destructor, vtable D_004810E0 at 0x3C, two cBXStrings), `func_00268A80` and `func_00268A88` (return the word at 0), all in inline/lobbyman_268890; `func_00268EA0`, `func_00268EC8` and `func_00268EF0` there are LobbyApi callback thunks that pass a LobbyMan at a stored offset to a handler, likely more `LobbyFunctor<...>::invoke` instantiations.
- world/chunkresolve: `func_00210608__FPc`, called when a chunk of stream data type 21 is unloaded (cPS2ChunkResolve::unresolve).
- snd/cmn/stpparse: `D_0044C580`, the default ENVELOPE (time 0x7FFFFFFF, volume 127) SNDI_parsetimbre uses when no tag gives one.
- dirtysock/rpc-e: `D_00451300` (the "call queued" SIF command packet) and `D_004A5B08` (set while a synchronous call sleeps), used by _RpcCall.
- render/ps2graphicsman `tUnknownTenVec3::tUnknownTenVec3(30 floats)` (was func_00389160, 0x389160): constructor of a 0xA0-byte struct of ten 3-float vectors with w = 0. No caller and no PSP name; the class name is a descriptive placeholder.
- render/ps2graphicsman `func_0037A430` (cPS2GraphicsMan): closes the menu vertex packet func_0037A260 started: pads VifPtr to a quadword from `Unknown5A2C`, queues the packet (`Unknown5A28` to VifPtr) with AddDMAToWorld, clears bits 6-9 of the draw state word 0 and the top bits of word 0xC, and clears both pending fields.
- render/ps2graphicsman `func_0037A260(numVertices)` (cPS2GraphicsMan, partial): starts a menu vertex packet (DMA tag, VIF direct/MSCAL words, GIF tag, 0x30 bytes per tUnknownMenuVertex) in the scratchpad ring, remembers it in `Unknown5A28`/`Unknown5A2C`, switches the draw state to the menu layer bits and returns where the caller writes the vertices; func_0037A430 closes it. The gp variable at 0x4A4380 (`D_004A4380`) picks VU1 micro address 0x12B0 or 0x12B8 and is cleared on use.
- visualfx/worldlightman: `func_002F5400` is now `cWorldLightMan::func_002F5400(tInstanceRecord*, bool)` (partial 72.72%): the cached per-instance lighting lookup; PSP name unknown (checked PSP + July 17).
- _UnknownLib/func_003AEFA8 is now `func_003AEFA8__FPv` (int func_003AEFA8(void* audio)): asks the movie's audio stream whether it has finished; its only caller is RCMP::PspAvPlayer::IsAudioFinished (checked PSP + July 17).
- render/ps2graphicsman: `func_00379860` is now `cPS2GraphicsMan::func_00379860(int, const tUnknownMenuVertex*)` (partial 74.88%): func_0037A260's packet in a loop; draws a strip of menu vertices, at most 0x48 per packet (checked PSP + July 17).
- render/ps2graphicsman: `func_00379860` is now `cPS2GraphicsMan::func_00379860(int, const tUnknownMenuVertex*)` (partial 74.88%): func_0037A260's packet in a loop; draws a strip of menu vertices, at most 0x48 per packet (checked PSP + July 17).
- visualfx/worldlightman: `func_002F5400` is now `cWorldLightMan::func_002F5400(tInstanceRecord*, bool)` (partial 72.72%): the cached per-instance lighting lookup; PSP name unknown (checked PSP + July 17).
- render/ps2graphicsman: `func_0037C198` is now `cPS2GraphicsMan::func_0037C198(const int*)` (partial 88.62%): packs 16 three-bit values into Unknown59E0 (0x59E0), one per nibble; its caller is Init (checked PSP + July 17).
- _UnknownLib/func_003AF010 is now `func_003AF010__FPi` (void* func_003AF010(int* p)): zeroes the first two words of p and returns it; no caller found (probably a vtable or constructor-style helper, checked PSP + July 17).
- _UnknownLib/func_003AED20 is now `func_003AED20__FPQ24RCMP7DECODERPQ24RCMP8STREAMERPQ24RCMP5CHUNK` (void f(DECODER*, STREAMER*, CHUNK*)): a CODEC_IDATA release callback (GetFirstFrame passes it to the constructor); it calls func_003AECE0 with the streamer first member and the chunk. func_003AECE0 is now `func_003AECE0__FPvPQ24RCMP5CHUNK`: STREAM_release on a0+0x30 and the chunk first word, then frees the chunk through the movie library memory callbacks (RCMP.rcmp_sys + 4). Checked PSP + July 17.
- _UnknownLib/func_003AF230 is now `func_003AF230__FP13tUnknownArrayUi` (void* func(tUnknownArray* array, unsigned index)): element index of an array of 0x34-byte records (Data at 0, Count at 4), null when index is past Count; no caller found. Checked PSP + July 17.
- _UnknownLib/func_003B03A8 is now `func_003B03A8__FPii`: a setter for the field at +0 of the 0x34-byte video settings struct func_003B0340 initialises (no class name known; no caller found). Checked PSP + July 17.
- _UnknownLib/func_003B03B0 is now `func_003B03B0__FPii`: a setter for the field at +4 of the 0x34-byte video settings struct func_003B0340 initialises (no class name known; no caller found). Checked PSP + July 17.
- _UnknownLib/func_003B03B8 is now `func_003B03B8__FPii`: a setter for the field at +8 of the 0x34-byte video settings struct func_003B0340 initialises (no class name known; no caller found). Checked PSP + July 17.
- _UnknownLib/func_003B03C0 is now `func_003B03C0__FPii`: a setter for the field at +12 of the 0x34-byte video settings struct func_003B0340 initialises (no class name known; no caller found). Checked PSP + July 17.
- _UnknownLib/func_003B03C8 is now `func_003B03C8__FPii`: a setter for the field at +16 of the 0x34-byte video settings struct func_003B0340 initialises (no class name known; no caller found). Checked PSP + July 17.
- _UnknownLib/func_003B03D0 is now `func_003B03D0__FPii`: a setter for the field at +20 of the 0x34-byte video settings struct func_003B0340 initialises (no class name known; no caller found). Checked PSP + July 17.
- _UnknownLib/func_003B03D8 is now `func_003B03D8__FPii`: a setter for the field at +24 of the 0x34-byte video settings struct func_003B0340 initialises (no class name known; no caller found). Checked PSP + July 17.
- _UnknownLib/func_003B03E0 is now `func_003B03E0__FPii`: a setter for the field at +28 of the 0x34-byte video settings struct func_003B0340 initialises (no class name known; no caller found). Checked PSP + July 17.
- _UnknownLib/func_003B03E8 is now `func_003B03E8__FPii`: a setter for the field at +32 of the 0x34-byte video settings struct func_003B0340 initialises (no class name known; no caller found). Checked PSP + July 17.
- _UnknownLib/func_003B03F0 is now `func_003B03F0__FPcc`: a setter for the field at +36 of the 0x34-byte video settings struct func_003B0340 initialises (no class name known; no caller found). Checked PSP + July 17.
- _UnknownLib/func_003B03F8 is now `func_003B03F8__FPcc`: a setter for the field at +37 of the 0x34-byte video settings struct func_003B0340 initialises (no class name known; no caller found). Checked PSP + July 17.
- _UnknownLib/func_003B0400 is now `func_003B0400__FPcc`: a setter for the field at +38 of the 0x34-byte video settings struct func_003B0340 initialises (no class name known; no caller found). Checked PSP + July 17.
- _UnknownLib/func_003B0408 is now `func_003B0408__FPcc`: a setter for the field at +39 of the 0x34-byte video settings struct func_003B0340 initialises (no class name known; no caller found). Checked PSP + July 17.
- _UnknownLib/func_003ADE58 and func_003ADE90 are the PspAvPlayer constructors that take func_003ADEC8's own arguments (the second without preload, which it passes as 2): now `__Q24RCMP11PspAvPlayerPCciiT1iiii` and `__Q24RCMP11PspAvPlayerPCciiT1iii`. Checked PSP + July 17.
- EA movie library callbacks (2026-12-09): func_003AECB8 is the CODEC_IDATA get-data callback (now `func_003AECB8__FPQ24RCMP7DECODERPQ24RCMP8STREAMERPPQ24RCMP5CHUNK`, it calls func_003AEAD0, now `func_003AEAD0__FPvPQ24RCMP7DECODERPPQ24RCMP5CHUNK`, which reads the stream into a chunk); func_003AE978 is `PspAvPlayer::func_003AE978(int volume)` (calls func_003AEF48 = `func_003AEF48__FPvi`, SNDSTRM_vol on the stream handle); func_003B0B10 forwards to func_003B0B40, the sceMpegAddBs bitstream feeder. Checked PSP + July 17.
- _Unknown/func_0021CB98 is now `func_0021CB98__Fv`: returns the int `D_004A275C` ($gp-0x994). func_0021CB90 (still a stub) is its setter. Nothing else reads or writes it, and neither accessor has a caller; the neighbouring words D_004A2750/D_004A2760 belong to func_0020ED20's rider table. No PSP or July 17 match found (not cOVStateManager::mMiscData, not cUITemplate_MAP::mMapStyle).
- bx/bx func_00317F18 is now `func_00317F18__Fv`: only calls `cMemMan::validate()` (no caller found). In the PSP map cMemMan::validate is listed in the bx object right after operator delete[], where this function sits, but no PSP wrapper name exists. Checked the PSP map.
- _Unknown/tUnknownIopLoader func_00319800 is now `func_00319800__17tUnknownIopLoader`: calls sceSifMExitRpc only, the counterpart of func_003197D0 (which loads MSIFRPC.IRX). No caller found; PS2-only (no PSP or July 17 name).
- _Unknown/func_002A77A8 is now `cCrowdSys::func_002A77A8(cBankMonitorInstance*, float)` (`func_002A77A8__9cCrowdSysP20cBankMonitorInstancef`): the crowd loops' bank monitor callback, the pointer to member in `D_004A3700` (delta 0, index -1, pfn 0x2A77A8) that func_002A4E88, func_002A5D08 and func_002A7718 install and destroy. It forwards to `tUnknownCrowdInstance::func_002A68B0` on the instance in the monitor's mPtr. DevvyDont calls it cCrowdSys::LoopPitchCallback; no PSP or July 17 name (the PSP build has no crowd class).
- _Unknown/func_00128660 is cPlayer's vtable slot 2 (0x458338+0x10) and calls `cRiderHandler::writeToReplayFrame`: it is `cPlayer::writeToReplayFrame(cReplayFramePtr*)` (PSP 0x6620C), the twin of `readFromReplayFrame__7cPlayerP15cReplayFramePtr` (_Unknown/func_00128680).
- `D_004A33F8` (online/voipman, $gp+0x308, an int initially 75): the VoIP level `func_00266F58(void*, int level, int)` keeps after passing it to the VoIP library's `func_003F6C10(level, unknown)` (called only while the VoIP object's first word is set). No PSP or July 17 name.
- `func_002ADFC8(int size)` (C, sound server): allocates through the hook `D_004A378C` (MEM_alloc after func_002AE048) with the name "pathxSND" (`D_00483288`), or returns 0; func_002AE000 is the matching free.
