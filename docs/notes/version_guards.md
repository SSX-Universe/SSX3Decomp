# Version guards

Every `#if` on `VERSION_US` / `VERSION_EU100` / `VERSION_EU200` in `src/` and `include/` (2026-12-18). One version
define is always set (configure.py `--version`; NTSC-U gets `-DVERSION_US`). With these guards and the configs
`scripts/pal_port.py` generates (`config/eu100/`, `config/eu200/`, from `config/<version>/port_overrides.txt`),
NTSC-U, PAL v1.00 and PAL v2.00 all link byte-identical from the same tree.

"PAL" below means both v1.00 and v2.00. The evidence column says how the difference was found:
- **removed**: `pal_port.py` finds no PAL copy of the NTSC function or datum (its "changed ... -> removed" and
  "removed data" output), or the PAL bytes skip it;
- **PAL-only**: code or data in the PAL executable that no NTSC symbol maps to (its "PAL-only code" output, or a
  label the PAL asm refers to that NTSC doesn't have), named in `port_overrides.txt`;
- **bytes**: the PAL build differed from retail only in these bytes until the guard was added.

Rows are `file:line` of the `#if`. Line numbers move: `grep -rn "#if.*VERSION_" src include` lists the current ones.

## Code and data that differ between versions

| Where | Applies to | Guards | Why / evidence |
|---|---|---|---|
| src/bx/ps2main.cpp:34 | US only (`#ifdef VERSION_US`) | `INCLUDE_ASM callWithFpuSaved__FiPvT1` and its C++ | removed: PAL dropped it; PAL's `cPS2ExecutionMan::init`/`purge` call `TIMER_addtask`/`TIMER_removetask` instead (both overrides files mark it `removed`). |
| src/realcore/system/ps2/addtimer.cpp:7 | PAL (`#ifndef VERSION_US`, whole file) | `TIMER_addtask`, `TIMER_removetask` (INCLUDE_ASM + C++) | PAL-only: 0x98 bytes of code between realexit and inittmr (v1.00 0x003E4640, v2.00 0x003E46E0) that add/remove a function in inittmr's `tmrsub[8]`. Names from the PSP map (librealsystem `addtimer.cpp.obj`: `TIMER_addtask`, `TIMER_removetask`). The unit is in the PAL yamls only (`segment =` override); NTSC never compiles the file. |
| include/realtimer.h:38 | PAL (`#ifndef VERSION_US`) | declarations of `TIMER_addtask`, `TIMER_removetask` | goes with addtimer.cpp. |
| src/main/ssxapp.cpp:1229 | US only | `INCLUDE_RODATA D_0047AAA0` (`"dial=%s"`, `"CNF\DIAL_SPD.CNF"`, `"%s%c-nogc"`...) | removed: PAL has no SPD dial-up modem support. |
| src/main/ssxapp.cpp:1233 | US only | `INCLUDE_RODATA D_0047AAC8` (`"SPDUART.IRX"`, `"PPPOE.IRX"`) | removed: same. |
| src/main/all_in_one_main.cpp:115 | US only | `INCLUDE_RODATA _vt$19cFEStateProgressive` | removed: PAL dropped the progressive-scan front-end states. |
| src/main/all_in_one_main_stubs.cpp:28 | US only | `INCLUDE_RODATA D_0047DB28` (a table pointing into the progressive-scan state code, 0x00245F00) | removed data. |
| src/inline/loadscreens_245228.cpp:23, 27, 31, 35 | US only | `INCLUDE_ASM` `_$_19cFEStateProgressive`, `onCreateScreen__19cFEStateProgressive`, `onWidgetEvent__19cFEStateProgressiveP8cUIThingUi`, `onWidgetMenu__19cFEStateProgressiveP7cUIMenuUiUi` | removed: the progressive-scan state. |
| src/inline/loadscreens_245228.cpp:98, 102, 106, 110, 114 | US only | `INCLUDE_ASM` `_$_28cFEStateProgressiveVerifyPS2`, `onCreateScreen__…`, `onUpdate__…`, `onWidgetEvent__…`, `onWidgetMenu__28cFEStateProgressiveVerifyPS2…` | removed: the progressive-scan verify state. |
| src/main/loadscreens.cpp:874, 878, 882, 886, 890, 894 | US only | `INCLUDE_RODATA` `D_0047B8F8` ("The display mode has been switched…"), `D_0047B930` ("The display mode has been set to…"), `D_0047B968` ("kT_CMNContinue"), `D_0047B978` ("cFEStateMemCard"), `D_0047B988` ("Do you want to display the game in progressive scan…"), `D_0047B9C0` ("cFEStateProgressiveVerifyPS2") | removed data: the progressive-scan screens' strings. |
| src/main/loadscreens.cpp:43 | US only | `.sdata` strings `D_004A2AC0` "Title", `D_004A2AC8` "yes", `D_004A2AD0` "no", `D_004A2AD8` "supopup" (asm build) | bytes: PAL's loadscreens `.sdata` goes "FELoad", "moby"…; the progressive-scan popup's strings are gone (0x20 bytes). |
| src/main/loadscreens.cpp:62 | US / PAL (`#ifdef VERSION_US … #else`) | `kpLoadScreenTexSuffix = D_0047BA00 + 0x18` (US) / `+ 0x10` (PAL) | bytes: NTSC's string before "_small_flat" is "cFEStateProgressive" (0x18 with padding), PAL's is "cFEStateMemCard" (0x10). |
| src/be/beintoption.cpp:73 | PAL (`#ifndef VERSION_US`) | `INCLUDE_RODATA D_0045A6B0` before `defaultGame` | PAL's `cBEOptionInterface::defaultGame` is changed and has a jump table, which splat puts in its asm; the string D_0045A6B0 ("BEOptionInt") comes before it in retail `.rodata`, so PAL includes it before the function. |
| src/be/beintoption.cpp:214 | US only | `INCLUDE_RODATA D_0045A6B0` at its NTSC place | the NTSC side of the same. |
| src/fe/festatenetconfig.cpp:820 | PAL | `INCLUDE_RODATA D_EU_00463BB8` ("kT_200NetworkAdapter") | PAL-only: PAL's `readNetSettings` adds the network adaptor list entry by string ID (`addEntryByStringID` with `GetHashValue32`), NTSC by ASCII string. v1.00 0x00463BB8, v2.00 0x00463C38. |
| src/movie/movieplayer.cpp:11 | PAL | `float D_EU_004A2800 = -0.0f` (asm build) | PAL-only: PAL's `cMoviePlayer::startPlay` (0x190 bytes against NTSC's 0x80) works out the video's scale from the frame and screen sizes and passes this -0.0f to the video driver; its `.sdata` word follows `m_isPlaying`. v1.00 0x004A2800, v2.00 0x004A2880. |
| src/render/ps2graphicsman.cpp:45 | US / PAL (`#else`) | the `modes[8]` display mode table | bytes: PAL's modes are 512 lines (0x200) instead of 448 (0x1C0), and the four 640-wide modes are interlaced too (Interlaced 0 -> 1). |
| src/online/dnasman.cpp:21 | US / PAL (`#else`) | `gDNASAuthKey` | bytes: PAL has its own DNAS key (0xEE77B10B, 0xCF7A5457). Same in v1.00 and v2.00. |
| src/fe/festateoptions.cpp:398 | v2.00 only (`#ifdef VERSION_EU200`) | `INCLUDE_ASM onRender2D__15cFEStateOptions` | PAL-only (v2.00): a new 0x20-byte function at 0x001889F0, just before `onWidgetEvent`, that only calls `cUIState::onRender2D`; `_vt$15cFEStateOptions` points to it from slot 0x7C (NTSC: `onRender2D__8cUIState`). |
| src/inline/festateoptions_1DDEE8.cpp:13 | v2.00 only | `INCLUDE_ASM onUpdate__15cFEStateOptions` | PAL-only (v2.00): out-of-line header inline at 0x001DDFB0 after `~cFEStateOptions`, calls `cUIState::onUpdate`; vtable slot 0x64 (NTSC: `onUpdate__8cUIState`). |
| src/inline/festateoptions_1DDEE8.cpp:46 | v2.00 only | `INCLUDE_ASM onRender2D__23cFEStateOptionsSaveLoad` | PAL-only (v2.00): 0x001DE1D8, after `~cFEStateOptionsSaveLoad`, calls `cUIState::onRender2D`; vtable slot 0x7C. |
| src/inline/festatemainmenu_1DE6F0.cpp:13 | v2.00 only | `INCLUDE_ASM onRender2D__16cFEStateMainMenu` | PAL-only (v2.00): 0x001DE7F8, after `~cFEStateMainMenu`, calls `cUIState::onRender2D`; vtable slot 0x7C. |
| src/fe/fememcard.cpp:1433, 1437 | v2.00 only | `INCLUDE_ASM isNextMCPressed__10cFEMemCard`, `isPrevMCPressed__10cFEMemCard` | moved (v2.00): the two header inlines are emitted in fe/fememcard between `updateChecking` and `updateSkip` (0x001D9418, 0x001D9428), with the same code. |
| src/inline/fememcard_1DDD28.cpp:20, 24 | not v2.00 (`#ifndef VERSION_EU200`) | the same two `INCLUDE_ASM` lines at their NTSC/v1.00 place | the other side of the move; the rest of the inline unit is 0x20 earlier in v2.00 (placed by overrides, the stubs are too alike to match). |
| src/fe/ovstatepreevent.cpp:763 | v2.00 only | `INCLUDE_RODATA D_EU200_0046FD40` ("kT_HELPMakeWayDnMtn") | PAL-only (v2.00): `cOVState_RIVAL_PREEVENT::onGainTransition` (changed in v2.00) shows a new help string, in `.rodata` before "kT_HELPBeatPostedScore" (D_00470080, moved to 0x0046FD58 by an override). |

## Build plumbing

| Where | Applies to | Guards | Why |
|---|---|---|---|
| include/include_asm.h:5 | per version | `ASM_ROOT`: `build/eu100/asm`, `build/eu200/asm` or `asm` | INCLUDE_ASM/INCLUDE_RODATA read the asm splat wrote for that version. |

## Not guarded, but different

These PAL differences need no source guard: they live in asm the PAL split extracts, or in function asm that
INCLUDE_ASM already takes from the version's own split.

- Changed functions with the same name, both PAL versions: `getLanguageCode`/`getCountryCode` (pick one of five
  languages), `cPS2ExecutionMan::init`/`purge`, `cBEOptionInterface::defaultGame`, `cFEStateOptionsGame::onCreateScreen`,
  `cFEStateNetConfig::readNetSettings`, `initOnline`, `cPreStartScreen::update`/`loseFocus`, `cStartScreen::load`,
  `cMoviePlayer::startPlay`, `tDNASAuth::start`, `LobbyMan::resetAccount`, `cPS2GraphicsMan::QueueDepthFogPass` and
  `FlipDisplayBuffers`, `DirtyDnasStart`/`DirtyDnasExecute` and `_dnasimports`. v2.00 also changes
  `cFEStateOptions::onWidgetEvent`, `~cFEStateVideoPlayer`, `cOVState_RIVAL_PREEVENT::onGainTransition`,
  `cUITemplate_MAP::onWidgetEvent`, `LobbyMan::onchatmsg`, `cConnMan::connect`, `cSSXAudio::MUSIC_Play`, libc's
  `_dtoa_r`, and drops libkernl's `_InitTLB` (sce/libkernl/klib is an asm segment). (`pal_port.py` also lists
  prepause/postpause and v2.00's cFEMemCard inlines as changed: those are only placed by overrides.) Their C++ under
  `#ifdef SKIP_ASM` is the NTSC version; the PAL C++ is still to write (there is no PAL objdiff set-up yet).
- PAL data that only moved is placed by pal_port's content diff.
