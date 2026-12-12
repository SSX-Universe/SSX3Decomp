# Partials tool bundle (2026-12-13)

Every remaining partial run through the scripted tools in one pass: the diff signature (`check_func.py`), the allocator's near-ties (`rtl_alloc.py`) and the PSP debug build (`psp_disasm.py`). Generated, not hand-checked.

- **Rows**: instructions that differ from retail.
- **Ties**: pairs of variables whose allocation priority is within 4% and that sit in different registers; a small source change can flip these.
- **PSP**: the function exists by name in the PSP debug build (unoptimised: one stack slot per local, statements in source order).
- **Copy / Slot / Likely**: retail keeps a register copy ours folds (a parameter or variable reused); retail leaves a delay slot empty where ours fills it (often a volatile field); retail uses a plain branch where ours uses branch-likely.
- **Score**: a rough ranking (few rows, ties, PSP coverage, a signature). Higher is more promising for these tools.

| Score | % | Function | Unit | Rows | Ties | PSP | Copy | Slot | Likely |
|---|---|---|---|---|---|---|---|---|---|
| 10 | 97.80 | `restartstream__FP15STREAMHEADERtagi` | realcore/file/cmn/stream | 24 | 4 | yes | 1 | 0 | 0 |
| 9 | 92.79 | `OnEndObjectUse__6cRideri` | ai/rider | 21 | 1 | yes | 1 | 0 | 0 |
| 9 | 96.83 | `preupdate__10cInputSync` | main/inputsync | 34 | 6 | yes | 1 | 0 | 0 |
| 9 | 94.20 | `render2D__10cUIListBoxff` | ui/uilistbox | 40 | 6 | yes | 1 | 1 | 0 |
| 8 | 98.57 | `Lift__9cSSXAudioP6cRider` | sound/ssxSFX | 5 | 0 | yes | 1 | 0 | 1 |
| 8 | 99.34 | `readFromData__10cBELibraryPv` | be/belibrary | 9 | 3 | yes | 0 | 0 | 0 |
| 8 | 99.74 | `setupGrid__15cFlexBridgeNode` | object/flexbridgenode | 11 | 6 | yes | 0 | 0 | 0 |
| 8 | 99.50 | `simStep__13cAirPredictor` | ai/airpredictor | 11 | 6 | yes | 0 | 0 | 0 |
| 8 | 99.42 | `compactTables__9cBEBoltDB` | be/bedbbolt | 14 | 6 | no | 1 | 0 | 0 |
| 8 | 98.65 | `update__17cHandplantControlRC13tHandplantCmd` | ai/control/handplantcontrol | 16 | 6 | yes | 0 | 0 | 0 |
| 8 | 99.47 | `__13cRailModifierRC12tAddRailDataP15tInstanceRecord` | object/railmodifier | 19 | 1 | yes | 0 | 0 | 0 |
| 8 | 99.49 | `HUFF_decompress__FPUcT0` | util/huffread | 20 | 6 | yes | 0 | 0 | 0 |
| 8 | 99.48 | `Process__8cSunHaloR9tViewInfoi` | visualfx/sunfx | 20 | 4 | yes | 0 | 0 | 0 |
| 8 | 99.66 | `setupMenus__15cUITemplate_MAP` | fe/ovstatemap | 24 | 6 | yes | 0 | 0 | 0 |
| 8 | 99.49 | `checkCollisions__17cCameraTriggerManR6cRider` | camera/trigger/cameratriggerman | 26 | 6 | yes | 0 | 0 | 0 |
| 8 | 99.67 | `doLegIK__6cRiderRQ26cRider8tLegInfoRC5tPosef` | ai/rider | 32 | 2 | yes | 0 | 0 | 0 |
| 8 | 99.67 | `updateHalfPipeCam__21cLookAtChaseAlgorithmRC11cChaseSetupf` | camera/race/racealgorithms | 33 | 6 | yes | 0 | 0 | 0 |
| 8 | 98.96 | `preloadUpdate__18cGFTrackStartState` | main/gamestate | 33 | 2 | yes | 0 | 0 | 0 |
| 8 | 99.65 | `step__16cRailslideMotion` | ai/motion/railslidemotion | 34 | 6 | yes | 0 | 0 | 0 |
| 8 | 99.88 | `renderLines__20tActiveAvalancheNode` | visualfx/avalanche | 37 | 3 | yes | 0 | 0 | 0 |
| 8 | 99.51 | `__13cRiderHandleri` | ai/riderhandler | 43 | 6 | yes | 0 | 0 | 0 |
| 8 | 99.60 | `compile__10cAnimModelb` | animation/animmodel | 50 | 6 | yes | 0 | 0 | 0 |
| 8 | 99.70 | `onUpdate__13cOVStateHUD1P` | fe/ovstatehud | 55 | 6 | yes | 0 | 0 | 0 |
| 7 | 90.41 | `MIX_setlowpass` | snd/mix/smixlowp | 14 | 0 | yes | 0 | 1 | 0 |
| 7 | 93.88 | `SNDPLATFORM_memalloc` | snd/ps2/snddrv | 24 | 2 | no | 2 | 0 | 0 |
| 7 | 96.04 | `SFILTER_rsf__FPviT0T0i` | snd/mix/sfrsf | 33 | 0 | yes | 2 | 0 | 0 |
| 7 | 95.58 | `avoidGround__7cCamera` | camera/camera | 41 | 1 | yes | 0 | 0 | 0 |
| 7 | 96.61 | `buildXform__13cRailModifier` | object/railmodifier | 45 | 2 | yes | 0 | 0 | 0 |
| 7 | 97.15 | `update__14cSplashManager` | visualfx/splashfx | 65 | 3 | yes | 1 | 0 | 0 |
| 7 | 97.65 | `onWidgetEvent__15cUITemplate_MAPP8cUIThingUi` | fe/ovstatemap | 86 | 6 | yes | 3 | 0 | 0 |
| 7 | 97.85 | `loadRider__6cRider` | ai/rider | 150 | 5 | yes | 3 | 0 | 1 |
| 7 | 97.63 | `getFrameData__20tActiveAvalancheNodef` | visualfx/avalanche | 152 | 6 | yes | 2 | 0 | 0 |
| 6 | 99.81 | `iSNDcalcvol__Fi` | snd/cmn/slib | 2 | 0 | yes | 0 | 0 | 0 |
| 6 | 98.86 | `SNDSTRMI_parsedata` | snd/cmn/sst | 7 | 3 | no | 0 | 0 | 0 |
| 6 | 99.45 | `ApplyDisplayMode__15cPS2GraphicsManUiUiUiUiUiUiUisssb` | render/ps2graphicsman | 8 | 3 | no | 0 | 0 | 0 |
| 6 | 99.67 | `renderBigRadio__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefb` | inline/ovstatehud_21CBA0 | 10 | 6 | no | 0 | 0 | 0 |
| 6 | 99.75 | `sampleZBuffer__13cPS2LensFxManR10cLightHaloRf` | visualfx/ps2lensfx | 11 | 6 | no | 0 | 0 | 0 |
| 6 | 99.99 | `getpatchesandinstances__12cOverlapListRC9tBoundBox` | intersect/overlaplist | 12 | 6 | no | 0 | 0 | 0 |
| 6 | 99.89 | `DrawCharModel__15cPS2GraphicsManPC15tMdfModelHeaderPCcfbi` | render/ps2graphicsman | 12 | 6 | no | 0 | 0 | 0 |
| 6 | 99.34 | `IsGamePathFunc__FiPQ24luno9cLunoCArg` | wscript/wscriptfunc | 13 | 0 | yes | 0 | 0 | 0 |
| 6 | 99.34 | `IsGameModeFunc__FiPQ24luno9cLunoCArg` | wscript/wscriptfunc | 13 | 0 | yes | 0 | 0 | 0 |
| 6 | 99.34 | `IsGameEventFunc__FiPQ24luno9cLunoCArg` | wscript/wscriptfunc | 13 | 0 | yes | 0 | 0 | 0 |
| 6 | 99.98 | `gettyped__12cOverlapListRC9tBoundBox` | intersect/overlaplist | 14 | 6 | no | 0 | 0 | 0 |
| 6 | 99.73 | `BuildChain__16cPS2DeferManagerPPUlPUiPPcT3` | render/bxps2ds | 16 | 6 | no | 0 | 0 | 0 |
| 6 | 99.49 | `updateRockSpray__15cDynamicSprayFX` | visualfx/dynamicsprayfx | 19 | 1 | no | 0 | 0 | 0 |
| 6 | 98.85 | `resolveItemMotion__14cWipeoutMotion` | ai/motion/wipeoutmotion | 23 | 2 | no | 0 | 0 | 0 |
| 6 | 98.80 | `UpdateMusic__9cSSXAudio` | sound/ssxMusic | 27 | 4 | no | 0 | 0 | 0 |
| 6 | 98.98 | `buildItemList__17cFEStateCharEquipi` | fe/festatecharequip | 28 | 6 | no | 0 | 0 | 0 |
| 6 | 98.84 | `Init__15cPS2GraphicsMan` | render/ps2graphicsman | 36 | 6 | no | 0 | 0 | 0 |
| 6 | 97.65 | `sphTreeRLE__FPUcT0ii` | intersect/riderspheretree | 41 | 1 | no | 0 | 0 | 0 |
| 6 | 99.48 | `buildMeshMat__13cInstanceNodePC15tInstanceRecordiR8t4Matrix` | object/instancenode | 50 | 0 | yes | 0 | 0 | 0 |
| 6 | 72.86 | `SNDI_precalcaztospkrvol__Fv` | snd/cmn/satospkr | 120 | 6 | yes | 0 | 1 | 0 |
| 6 | 94.21 | `set__Q24luno10cLunoTableRCQ24luno8cLunoVarT1` | luno/lunotable | 125 | 4 | yes | 1 | 0 | 0 |
| 6 | 93.33 | `update__15cRenderStateMan19eRenderStateQueryIdfff` | visualfx/renderstateman | 163 | 6 | yes | 4 | 0 | 0 |
| 6 | 88.70 | `blend__10cAnimModeliPC15tAnimBlendFrameb` | animation/animmodel | 347 | 6 | yes | 7 | 0 | 1 |
| 6 | 95.23 | `render__5cGame` | main/gamerender | 382 | 6 | yes | 0 | 1 | 0 |
| 6 | 85.74 | `execute__Q24luno7cLunoVMRCQ24luno9cLunoFuncRQ24luno8cLunoVar` | luno/lunovm | 837 | 6 | yes | 12 | 0 | 0 |
| 6 | 84.63 | `onRender2D__13cOVStateHUD1P` | fe/ovstatehud | 2305 | 6 | yes | 67 | 3 | 0 |
| 5 | 84.29 | `ResetMusicLevel__9cSSXAudioP6cRider` | sound/ssxMusic | 5 | 0 | no | 1 | 0 | 0 |
| 5 | 93.22 | `LoadTriggerBank__9cSSXAudioPcRi` | sound/ssxSFX | 9 | 0 | no | 2 | 0 | 0 |
| 5 | 87.35 | `SHAPEI_pixeloffset16` | shape/cmn/shpgetoffset | 9 | 1 | no | 0 | 0 | 0 |
| 5 | 95.38 | `SNDMIXI_restorefx2__Fv` | snd/mix/sfxrevc | 11 | 3 | no | 0 | 0 | 0 |
| 5 | 91.34 | `_TagFileAddTagToMap` | tagfile/tagfile | 12 | 0 | no | 1 | 0 | 0 |
| 5 | 96.47 | `init__9cBlockManiPC14tBlockPoolDesci` | bx/blockman | 13 | 0 | no | 1 | 0 | 0 |
| 5 | 96.84 | `fATan__Q22EA4Mathf` | bx/math3d | 16 | 0 | yes | 0 | 0 | 0 |
| 5 | 96.31 | `fASin__Q22EA4Mathf` | bx/math3d | 18 | 0 | yes | 0 | 0 | 0 |
| 5 | 95.61 | `challengePlayer__11cFEStateNetPCcP8cUIStateUii` | fe/festatenetaccount | 18 | 0 | no | 1 | 0 | 0 |
| 5 | 94.54 | `SNDI_midiparsenoteon__FiP11SNDMIDICHANii` | snd/cmn/smidi | 21 | 1 | no | 0 | 0 | 0 |
| 5 | 96.25 | `readNetSettings__17cFEStateNetConfig` | fe/festatenetconfig | 23 | 0 | no | 1 | 0 | 0 |
| 5 | 88.76 | `updatePlayListCheckMarks__19cFEStateRequestLine` | fe/festatebigradio | 26 | 0 | yes | 0 | 0 | 0 |
| 5 | 83.87 | `EnumerateDisplayModes__15cPS2GraphicsMan` | render/ps2graphicsman | 32 | 3 | no | 0 | 0 | 0 |
| 5 | 86.29 | `CDVD_scandir` | realcore/file/ps2/cdvd | 54 | 0 | no | 1 | 1 | 0 |
| 5 | 88.86 | `CDVD_readstep` | realcore/file/ps2/cdvd | 56 | 0 | no | 2 | 0 | 0 |
| 5 | 92.91 | `PATH_createstream__FiPciPviiT1i` | lib/path/pathinit | 58 | 6 | no | 0 | 0 | 0 |
| 5 | 91.34 | `updateMarkers__20cFEStateMountainRoom` | fe/festaterewards | 60 | 6 | no | 0 | 0 | 0 |
| 5 | 97.99 | `onCreateScreen__30cOVState_PEAKCHALLENGE_RESULTS` | fe/ovstateeventresults | 61 | 6 | no | 1 | 0 | 0 |
| 5 | 97.80 | `update__12cBoardWakeFX` | visualfx/boardwakefx | 64 | 6 | yes | 0 | 0 | 0 |
| 5 | 97.05 | `render__14cGraphMenuItemRC5tRect` | util/menu | 75 | 5 | no | 3 | 0 | 0 |
| 5 | 97.23 | `BuildDepthFogTable__15cPS2GraphicsManPci` | render/ps2glow | 83 | 6 | no | 1 | 0 | 0 |
| 5 | 97.27 | `getFrameRoot__10cAnimModelRC15tAnimBlendFramei` | animation/animmodel | 86 | 3 | yes | 0 | 0 | 0 |
| 5 | 97.73 | `updateChunkySpray__15cDynamicSprayFX` | visualfx/dynamicsprayfx | 112 | 6 | no | 1 | 0 | 0 |
| 5 | 97.04 | `renderProgress__13cHUDRiderPartP6cRider` | fe/hudradar | 113 | 6 | no | 1 | 0 | 0 |
| 5 | 98.89 | `onGainTransition__24cOVState_FINAL_STANDINGSb` | fe/ovstateeventresults | 134 | 6 | yes | 0 | 0 | 0 |
| 4 | 99.62 | `CDVD_findfile` | realcore/file/ps2/cdvd | 5 | 0 | no | 0 | 0 | 0 |
| 4 | 98.68 | `initMessageCategories__Fv` | fe/messagecenter | 7 | 0 | no | 0 | 0 | 0 |
| 4 | 98.61 | `QueuePatches__13cPS2BezierManiiPC11tPatchEntryRPUl` | render/ps2bezierman | 11 | 0 | no | 0 | 0 | 0 |
| 4 | 97.60 | `__17cFEStateCharEquipP9cUIEnginecbT3` | fe/festatecharequip | 20 | 0 | no | 0 | 0 | 0 |
| 4 | 98.53 | `onWidgetEvent__16cFEStateMainMenuP8cUIThingUi` | fe/festatemainmenu | 23 | 0 | no | 0 | 0 | 0 |
| 4 | 99.59 | `_$_7cPlayer` | ai/player | 58 | 0 | no | 0 | 0 | 0 |
| 4 | 99.29 | `__9cMusicSysiii14eSOUNDDEF_MODE` | sound/musicsys | 59 | 0 | no | 0 | 0 | 0 |
| 4 | 96.56 | `PATHI_queuenode__FP9PATHTRACK` | lib/path/pathnode | 65 | 5 | no | 1 | 0 | 0 |
| 4 | 93.17 | `SetState__17cMCOverlayManager22tMCOverlayManagerState` | main/memcard | 93 | 0 | yes | 2 | 1 | 0 |
| 4 | 90.89 | `renderVideo__5cGame` | main/gamerender | 117 | 2 | yes | 0 | 0 | 0 |
| 4 | 85.38 | `BuildPacket__12cPS2GridMeshiiP10tGridStripPc` | render/ps2graphicsman | 129 | 6 | no | 5 | 0 | 0 |
| 4 | 54.19 | `AddDirectional__11cIrradianceffffRC8t3Vector` | render/irradiance | 138 | 6 | no | 1 | 0 | 0 |
| 4 | 95.23 | `updateCamMat__7cCamera` | camera/camera | 150 | 0 | yes | 1 | 0 | 0 |
| 4 | 96.43 | `PATHI_serviceaction__FP9PATHEVENTP10PATHACTION` | lib/path/pathaction | 153 | 6 | no | 4 | 0 | 0 |
| 4 | 77.70 | `WriteFogDraw__15cPS2GraphicsManiiPPc` | render/ps2glow | 157 | 6 | no | 2 | 0 | 0 |
| 4 | 74.68 | `DrawScreenTintPass__15cPS2GraphicsManiPPc` | render/ps2screentint | 237 | 6 | no | 2 | 0 | 0 |
| 4 | 21.48 | `SNDPLATFORM_set3dpos__Fi` | snd/ps2/snddrv | 330 | 5 | no | 4 | 0 | 0 |
| 4 | 86.10 | `Init__Q24RCMP17AV_SUBTITLE_ARRAYPvUi` | av/cmn/avsubtitle | 510 | 2 | no | 3 | 0 | 0 |
| 3 | 94.50 | `setRankedSettings__22cFEStateChallengePopupb` | fe/festatenetchallenge | 7 | 0 | no | 0 | 0 | 0 |
| 3 | 95.76 | `removeSection__13tCrowd3DBlockUi` | object/crowdman3d | 10 | 0 | no | 0 | 0 | 0 |
| 3 | 96.14 | `TagFieldSetString` | dirtysock/tags | 16 | 0 | no | 0 | 0 | 0 |
| 3 | 22.68 | `onWidgetPair__17cFEStateLobbyMenuP7cUIPairUi` | fe/festatenetcreate | 22 | 0 | no | 0 | 0 | 0 |
| 3 | 95.23 | `iSPCH_AddEvent` | lib/spch/spchevnt | 27 | 0 | no | 0 | 0 | 0 |
| 3 | 97.83 | `onWidgetCreate__22cFEStateChallengePopupP8cUIThing` | fe/festatenetchallenge | 74 | 0 | no | 1 | 0 | 0 |
| 3 | 97.18 | `DrawPatches__13cPS2BezierMan` | render/ps2bezierman | 104 | 0 | no | 3 | 0 | 0 |
| 2 | 96.58 | `onWidgetEvent__13cFEStateStatsP8cUIThingUi` | fe/festatenetmainmenu | 76 | 0 | no | 4 | 0 | 0 |
| 2 | 75.22 | `renderFlashes__11cCrowdMan2d` | main/crowdman2d | 91 | 2 | no | 0 | 0 | 0 |
| 2 | 94.04 | `GetTexel__15cPS2GraphicsManUiff13eGMFilterMode` | render/ps2graphicsman | 108 | 6 | no | 0 | 0 | 0 |
| 2 | 74.30 | `iSPCH_ChooseSentence` | lib/spch/spchpick | 134 | 0 | no | 2 | 0 | 0 |
| 2 | 80.08 | `LobbyMSort` | dirtysock/lobbysort | 179 | 0 | no | 3 | 1 | 0 |
| 2 | 80.66 | `func_00320550__Fii` | bx/dynamicmem_tail | 189 | 0 | no | 2 | 0 | 0 |
| 2 | 57.06 | `Rotate__11cIrradianceRC8t3Matrixii` | render/irradiance | 265 | 2 | no | 0 | 0 | 0 |
| 2 | 50.02 | `func_0015B028` | be/all_in_one_be | 689 | 0 | no | 6 | 0 | 0 |
| 2 | 61.87 | `func_00393048__Fii` | render/vifpacket | 926 | 0 | no | 18 | 0 | 0 |
| 2 | 46.14 | `func_002D2988__Fii` | util/all_in_one_util | 1043 | 0 | no | 21 | 0 | 0 |
| 2 | 91.33 | `func_002127E8__Fii` | fe/all_in_one_fe2 | 4064 | 0 | no | 26 | 0 | 0 |
| 0 | 94.89 | `iSPCH_ChooseSamples` | lib/spch/spchpick | 62 | 0 | no | 0 | 0 | 0 |

## Details

## intersect/overlaplist  `getpatchesandinstances__12cOverlapListRC9tBoundBox`  99.99%  (12 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 127 global pseudos; near-ties (within 4%): r116 (10 refs / 920 live = 326, reg 30) vs r762 (4 / 240 = 333, reg 23); r117 (19 refs / 819 live = 927, reg 20) vs r139 (18 / 784 = 918, reg 21); r134 (8 refs / 64 live = 3750, reg 18) vs r279 (12 / 98 = 3673, reg 17); r134 (8 refs / 64 live = 3750, reg 18) vs r347 (12 / 98 = 3673, reg 17); r134 (8 refs / 64 live = 3750, reg 18) vs r415 (12 / 98 = 3673, reg 17); r134 (8 refs / 64 live = 3750, reg 18) vs r483 (12 / 98 = 3673, reg 17)
- PSP debug: no

## intersect/overlaplist  `gettyped__12cOverlapListRC9tBoundBox`  99.98%  (14 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 103 global pseudos; near-ties (within 4%): r136 (2 refs / 9 live = 2222, reg 18) vs r176 (2 / 9 = 2222, reg 19); r176 (2 refs / 9 live = 2222, reg 19) vs r216 (2 / 9 = 2222, reg 18); r176 (2 refs / 9 live = 2222, reg 19) vs r256 (2 / 9 = 2222, reg 18); r176 (2 refs / 9 live = 2222, reg 19) vs r296 (2 / 9 = 2222, reg 18); r176 (2 refs / 9 live = 2222, reg 19) vs r336 (2 / 9 = 2222, reg 18); r176 (2 refs / 9 live = 2222, reg 19) vs r376 (2 / 9 = 2222, reg 18)
- PSP debug: no

## render/ps2graphicsman  `DrawCharModel__15cPS2GraphicsManPC15tMdfModelHeaderPCcfbi`  99.89%  (12 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 91 global pseudos; near-ties (within 4%): r147 (32 refs / 756 live = 2116, reg 20) vs r194 (3 / 14 = 2142, reg 17); r619 (6 refs / 101 live = 1188, reg 15) vs r848 (11 / 282 = 1170, reg 30); r619 (6 refs / 101 live = 1188, reg 15) vs r857 (11 / 280 = 1178, reg 23); r619 (6 refs / 101 live = 1188, reg 15) vs r864 (11 / 286 = 1153, reg 34); r635 (16 refs / 59 live = 10847, reg 5) vs r1066 (10 / 27 = 11111, reg 6); r640 (18 refs / 29 live = 24827, reg 7) vs r1015 (18 / 29 = 24827, reg 6)
- PSP debug: no

## visualfx/avalanche  `renderLines__20tActiveAvalancheNode`  99.88%  (37 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 15 global pseudos; near-ties (within 4%): r229 (7 refs / 318 live = 440, reg 53) vs r284 (7 / 316 = 443, reg 52); r323 (5 refs / 156 live = 641, reg 20) vs r326 (5 / 155 = 645, reg 19); r335 (3 refs / 320 live = 93, reg 23) vs r483 (3 / 314 = 95, reg 22)
- PSP debug: yes, frame 592 bytes, 18 stack slots written, 13 calls: t4Matrix::t4Matrix, cGraphicsMan::PushDrawState, cGraphicsMan::SetBlendMode, cAvalanche::RenderLines, t4Vector::t4Vector, t4vect::operator+=, t3Vector::t3Vector, t3vect::operator!, t4mat::preRotate, t4mat::setOffset, cPSPGraphicsMan::RenderLineStrip, cGraphicsMan::PopDrawState

## snd/cmn/slib  `iSNDcalcvol__Fi`  99.81%  (2 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 5 global pseudos; near-ties (within 4%): none
- PSP debug: yes, frame 352 bytes, 15 stack slots written, 14 calls: sprintf, strlen, iSNDabortmsg, __extendsfdf2, SNDI_ftoifast

## visualfx/ps2lensfx  `sampleZBuffer__13cPS2LensFxManR10cLightHaloRf`  99.75%  (11 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 36 global pseudos; near-ties (within 4%): r121 (5 refs / 225 live = 444, reg 30) vs r130 (5 / 219 = 456, reg 23); r215 (5 refs / 5 live = 20000, reg 3) vs r309 (9 / 14 = 19285, reg 32); r218 (5 refs / 8 live = 12500, reg 3) vs r280 (14 / 34 = 12352, reg 6); r233 (5 refs / 5 live = 20000, reg 3) vs r309 (9 / 14 = 19285, reg 32); r259 (5 refs / 5 live = 20000, reg 3) vs r309 (9 / 14 = 19285, reg 32); r262 (5 refs / 5 live = 20000, reg 3) vs r309 (9 / 14 = 19285, reg 32)
- PSP debug: no

## object/flexbridgenode  `setupGrid__15cFlexBridgeNode`  99.74%  (11 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 42 global pseudos; near-ties (within 4%): r139 (2 refs / 35 live = 571, reg 19) vs r223 (6 / 218 = 550, reg 18); r153 (3 refs / 8 live = 3750, reg 4) vs r168 (3 / 8 = 3750, reg 2); r153 (3 refs / 8 live = 3750, reg 4) vs r191 (3 / 8 = 3750, reg 3); r153 (3 refs / 8 live = 3750, reg 4) vs r199 (3 / 8 = 3750, reg 3); r153 (3 refs / 8 live = 3750, reg 4) vs r214 (3 / 8 = 3750, reg 2); r153 (3 refs / 8 live = 3750, reg 4) vs r229 (3 / 8 = 3750, reg 2)
- PSP debug: yes, frame 688 bytes, 72 stack slots written, 41 calls: cSpring::getWidth, cGraphicsMan::getGraphicsMan, cPSPGraphicsMan::CreateGridMesh, operator new[], __placement_array_new, cPSPGraphicsMan::GetMeshQuad, t3vect::operator-, t3vect::operator*, t3vect::operator+, t4Vector::t4Vector, t2vect::operator-, t2vect::operator*, t2vect::operator+, __vec_delete, t

## render/bxps2ds  `BuildChain__16cPS2DeferManagerPPUlPUiPPcT3`  99.73%  (16 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 49 global pseudos; near-ties (within 4%): r136 (26 refs / 284 live = 3661, reg 19) vs r475 (8 / 68 = 3529, reg 17); r146 (9 refs / 26 live = 10384, reg 3) vs r278 (13 / 38 = 10263, reg 4); r152 (19 refs / 25 live = 30400, reg 5) vs r411 (6 / 4 = 30000, reg 4); r225 (15 refs / 34 live = 13235, reg 7) vs r231 (15 / 34 = 13235, reg 8); r229 (7 refs / 45 live = 3111, reg 13) vs r474 (4 / 26 = 3076, reg 14); r241 (15 refs / 14 live = 32142, reg 6) vs r354 (11 / 10 = 33000, reg 3)
- PSP debug: no

## fe/ovstatehud  `onUpdate__13cOVStateHUD1P`  99.70%  (55 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 128 global pseudos; near-ties (within 4%): r124 (4 refs / 90 live = 888, reg 16) vs r287 (12 / 420 = 857, reg 54); r124 (4 refs / 90 live = 888, reg 16) vs r781 (4 / 90 = 888, reg 30); r124 (4 refs / 90 live = 888, reg 16) vs r1044 (6 / 132 = 909, reg 18); r124 (4 refs / 90 live = 888, reg 16) vs r1309 (19 / 874 = 869, reg 53); r124 (4 refs / 90 live = 888, reg 16) vs r1777 (16 / 715 = 895, reg 23); r225 (3 refs / 5 live = 6000, reg 3) vs r245 (3 / 5 = 6000, reg 4)
- PSP debug: yes, frame 1104 bytes, 59 stack slots written, 206 calls: cVisualEffectsTest::CurrElement, cVisualEffectsTest::PositionX, cVisualEffectsTest::PositionY, cVisualEffectsTest::SizeX, cVisualEffectsTest::SizeY, cVisualEffectsTest::ScaleX, cVisualEffectsTest::ScaleY, cVisualEffectsTest::Alpha, cVisualEffectsTest::Red, cVisualEffectsTest::Green, cVisualEffectsTe

## inline/ovstatehud_21CBA0  `renderBigRadio__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefb`  99.67%  (10 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 33 global pseudos; near-ties (within 4%): r116 (26 refs / 296 live = 3513, reg 18) vs r552 (8 / 70 = 3428, reg 19); r116 (26 refs / 296 live = 3513, reg 18) vs r560 (8 / 68 = 3529, reg 17); r117 (6 refs / 60 live = 2000, reg 19) vs r294 (9 / 138 = 1956, reg 53); r154 (3 refs / 43 live = 697, reg 16) vs r467 (5 / 138 = 724, reg 52); r275 (7 refs / 152 live = 921, reg 19) vs r546 (5 / 110 = 909, reg 20); r552 (8 refs / 70 live = 3428, reg 19) vs r560 (8 / 68 = 3529, reg 17)
- PSP debug: no

## camera/race/racealgorithms  `updateHalfPipeCam__21cLookAtChaseAlgorithmRC11cChaseSetupf`  99.67%  (33 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 35 global pseudos; near-ties (within 4%): r117 (8 refs / 316 live = 759, reg 18) vs r160 (2 / 27 = 740, reg 16); r161 (3 refs / 4 live = 7500, reg 32) vs r379 (3 / 4 = 7500, reg 44); r177 (3 refs / 12 live = 2500, reg 34) vs r361 (3 / 12 = 2500, reg 33); r177 (3 refs / 12 live = 2500, reg 34) vs r668 (4 / 32 = 2500, reg 36); r195 (11 refs / 22 live = 15000, reg 4) vs r655 (10 / 20 = 15000, reg 35); r326 (3 refs / 7 live = 4285, reg 34) vs r543 (3 / 7 = 4285, reg 35)
- PSP debug: yes, frame 1152 bytes, 121 stack slots written, 78 calls: t4vect::operator-, t4vect::operator~, t4vect::operator%, t4vect::normalizeInPlace, cChaseSetup::getTVel, t4vect::operator*, t4vect::operator*=, t4vect::makeLength, t4vect::projectedOnto, operator*, t4vect::z, t4vect::operator+=, t4vect::operator-=, t4vect::angleInRadians, cCubicSplineInterpolant::in

## ai/rider  `doLegIK__6cRiderRQ26cRider8tLegInfoRC5tPosef`  99.67%  (32 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 15 global pseudos; near-ties (within 4%): r116 (3 refs / 35 live = 857, reg 18) vs r282 (5 / 114 = 877, reg 54); r277 (4 refs / 190 live = 421, reg 55) vs r339 (4 / 192 = 416, reg 19)
- PSP debug: yes, frame 640 bytes, 65 stack slots written, 34 calls: cAnimModel::getSkelPose, t4vect::w, bxFailAssert, t4vect::operator-, operator*, t4vect::operator+, tquat::slerp, cAnimModel::getBoneOffset, t4vect::x, t4vect::operator*, bracket, EA::Math::fACos, t4Vector::t4Vector, tquat::setAxisAngle, tPose::xform, t4vect::operator!, t4vect::operator%, t4vect::ope

## fe/ovstatemap  `setupMenus__15cUITemplate_MAP`  99.66%  (24 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 35 global pseudos; near-ties (within 4%): r116 (66 refs / 444 live = 8918, reg 19) vs r498 (24 / 111 = 8648, reg 16); r156 (12 refs / 94 live = 3829, reg 16) vs r339 (19 / 199 = 3819, reg 23); r169 (3 refs / 198 live = 151, reg 21) vs r178 (3 / 196 = 153, reg 20); r169 (3 refs / 198 live = 151, reg 21) vs r209 (3 / 194 = 154, reg 18); r169 (3 refs / 198 live = 151, reg 21) vs r506 (3 / 206 = 145, reg 23); r169 (3 refs / 198 live = 151, reg 21) vs r507 (3 / 204 = 147, reg 22)
- PSP debug: yes, frame 736 bytes, 28 stack slots written, 63 calls: cBE::getBE, cBE::getInterface, GetHashValue32, cUIScreen::getObjectByHashName, cUIThing::setMiscData, cUITemplate_MAP::setWidgetUnHiliteColor, sprintf, cUITemplate_MAP::isSelectPeakEvent, cUITemplate_MAP::isMapEventCompleted, cUITemplate_MAP::isMapEventLocked, cBENewRaceInterface::getLocationName, c

## ai/motion/railslidemotion  `step__16cRailslideMotion`  99.65%  (34 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 71 global pseudos; near-ties (within 4%): r123 (7 refs / 7 live = 20000, reg 3) vs r315 (4 / 4 = 20000, reg 33); r123 (7 refs / 7 live = 20000, reg 3) vs r434 (4 / 4 = 20000, reg 32); r123 (7 refs / 7 live = 20000, reg 3) vs r795 (4 / 4 = 20000, reg 33); r123 (7 refs / 7 live = 20000, reg 3) vs r847 (4 / 4 = 20000, reg 32); r124 (3 refs / 5 live = 6000, reg 33) vs r240 (4 / 13 = 6153, reg 3); r124 (3 refs / 5 live = 6000, reg 33) vs r319 (4 / 13 = 6153, reg 34)
- PSP debug: yes, frame 1568 bytes, 146 stack slots written, 116 calls: cRider::getControlState, t4vect::operator~, t4vect::operator*=, cAnimModel::getSkelPose, cOverlapList::splineIntersect, tResourceID::Invalid, kph2cps, cRider::isRailBoardIntersect, t4vect::operator-, t4vect::operator*, cRider::getSide, cRider::getUp, bracket, operator*, t4vect::operator+=, t4vect::o

## realcore/file/ps2/cdvd  `CDVD_findfile`  99.62%  (5 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: not run (C file or no source found)
- PSP debug: no

## animation/animmodel  `compile__10cAnimModelb`  99.60%  (50 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 126 global pseudos; near-ties (within 4%): r139 (9 refs / 16 live = 16875, reg 4) vs r1170 (8 / 14 = 17142, reg 3); r139 (9 refs / 16 live = 16875, reg 4) vs r1205 (11 / 20 = 16500, reg 7); r145 (3 refs / 32 live = 937, reg 6) vs r922 (3 / 33 = 909, reg 7); r156 (10 refs / 7 live = 42857, reg 2) vs r944 (20 / 19 = 42105, reg 4); r158 (4 refs / 5 live = 16000, reg 3) vs r504 (14 / 27 = 15555, reg 8); r158 (4 refs / 5 live = 16000, reg 3) vs r797 (4 / 5 = 16000, reg 5)
- PSP debug: yes, frame 624 bytes, 77 stack slots written, 62 calls: operator new[], operator delete[], qsort, MEM_fill, bxFailAssert, __ashldi3, __lshrdi3, __placement_array_new, t4Matrix::operator=, cGraphicsMan::getGraphicsMan, cGraphicsMan::InitTextureFiles, INLINESHAPE_count, SHAPE_name, cGraphicsMan::GetTextureID, cGraphicsMan::ResetBlendedMatrixHistory, cPSPGr

## ai/player  `_$_7cPlayer`  99.59%  (58 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 0 global pseudos; near-ties (within 4%): none
- PSP debug: no

## ai/riderhandler  `__13cRiderHandleri`  99.51%  (43 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 141 global pseudos; near-ties (within 4%): r215 (5 refs / 69 live = 1449, reg 3) vs r276 (3 / 20 = 1500, reg 9); r215 (5 refs / 69 live = 1449, reg 3) vs r330 (3 / 20 = 1500, reg 7); r215 (5 refs / 69 live = 1449, reg 3) vs r394 (3 / 20 = 1500, reg 9); r215 (5 refs / 69 live = 1449, reg 3) vs r445 (3 / 20 = 1500, reg 9); r215 (5 refs / 69 live = 1449, reg 3) vs r493 (3 / 20 = 1500, reg 9); r215 (5 refs / 69 live = 1449, reg 3) vs r541 (3 / 20 = 1500, reg 9)
- PSP debug: yes, frame 144 bytes, 30 stack slots written, 33 calls: cRider::cRider, cGroundMotion::cGroundMotion, cAirMotion::cAirMotion, cWipeoutMotion::cWipeoutMotion, cStaticMotion::cStaticMotion, cRailslideMotion::cRailslideMotion, cHandplantMotion::cHandplantMotion, cCruiseControl::cCruiseControl, cBoardPressControl::cBoardPressControl, cPrewindControl::cPrewin

## ai/airpredictor  `simStep__13cAirPredictor`  99.50%  (11 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 16 global pseudos; near-ties (within 4%): r134 (3 refs / 58 live = 517, reg 57) vs r277 (3 / 60 = 500, reg 20); r138 (3 refs / 54 live = 555, reg 56) vs r157 (3 / 52 = 576, reg 55); r140 (5 refs / 44 live = 2272, reg 18) vs r141 (5 / 43 = 2325, reg 17); r277 (3 refs / 60 live = 500, reg 20) vs r278 (2 / 41 = 487, reg 21); r277 (3 refs / 60 live = 500, reg 20) vs r279 (2 / 41 = 487, reg 22); r278 (2 refs / 41 live = 487, reg 21) vs r279 (2 / 41 = 487, reg 22)
- PSP debug: yes, frame 640 bytes, 44 stack slots written, 25 calls: bxFailAssert, t4vect::operator!, t4vect::z, cAirPredictor::simOneTick, t4vect::operator*, t4vect::operator-, t4vect::operator*=, t4vect::operator-=, t4vect::operator+=, cWorldLine::cWorldLine, cSSXApp::getGame, cGame::getNash, cBXNash::terrainIntersect, cBXNash::staticObjectIntersect, t4vect::operat

## visualfx/dynamicsprayfx  `updateRockSpray__15cDynamicSprayFX`  99.49%  (19 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 20 global pseudos; near-ties (within 4%): r193 (5 refs / 34 live = 2941, reg 35) vs r197 (3 / 10 = 3000, reg 33)
- PSP debug: no

## util/huffread  `HUFF_decompress__FPUcT0`  99.49%  (20 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 73 global pseudos; near-ties (within 4%): r118 (7 refs / 693 live = 202, reg 23) vs r542 (6 / 609 = 197, reg 30); r122 (34 refs / 94 live = 18085, reg 8) vs r539 (12 / 20 = 18000, reg 4); r124 (222 refs / 701 live = 22168, reg 9) vs r129 (365 / 1338 = 21823, reg 10); r124 (222 refs / 701 live = 22168, reg 9) vs r267 (40 / 89 = 22471, reg 8); r124 (222 refs / 701 live = 22168, reg 9) vs r345 (10 / 13 = 23076, reg 5); r126 (290 refs / 437 live = 53089, reg 6) vs r556 (11 / 6 = 55000, reg 3)
- PSP debug: yes, frame 1424 bytes, 53 stack slots written, 0 calls: 

## camera/trigger/cameratriggerman  `checkCollisions__17cCameraTriggerManR6cRider`  99.49%  (26 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 132 global pseudos; near-ties (within 4%): r129 (18 refs / 749 live = 961, reg 22) vs r730 (3 / 32 = 937, reg 19); r173 (12 refs / 91 live = 3956, reg 21) vs r239 (4 / 21 = 3809, reg 16); r175 (2 refs / 9 live = 2222, reg 16) vs r243 (2 / 9 = 2222, reg 17); r175 (2 refs / 9 live = 2222, reg 16) vs r760 (3 / 14 = 2142, reg 17); r180 (12 refs / 36 live = 10000, reg 18) vs r185 (8 / 24 = 10000, reg 19); r180 (12 refs / 36 live = 10000, reg 18) vs r253 (8 / 24 = 10000, reg 19)
- PSP debug: yes, frame 144 bytes, 18 stack slots written, 25 calls: cRider::isLocalHuman, cRider::getViewIndex, bxFailAssert, cActiveTriggerList::clearFlags, cSSXApp::getGame, cGame::getNash, CameraCollisionCallback::CameraCollisionCallback, tBoundBox::tBoundBox, void nash::Nash::intersect<CameraCollisionCallback, tBoundBox, cActiveTriggerList::begin, cActiveTrigger

## visualfx/sunfx  `Process__8cSunHaloR9tViewInfoi`  99.48%  (20 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 17 global pseudos; near-ties (within 4%): r326 (3 refs / 3 live = 10000, reg 32) vs r328 (4 / 8 = 10000, reg 34); r326 (3 refs / 3 live = 10000, reg 32) vs r340 (4 / 8 = 10000, reg 34); r328 (4 refs / 8 live = 10000, reg 34) vs r338 (3 / 3 = 10000, reg 32); r338 (3 refs / 3 live = 10000, reg 32) vs r340 (4 / 8 = 10000, reg 34)
- PSP debug: yes, frame 272 bytes, 30 stack slots written, 28 calls: cGraphicsMan::getGraphicsMan, cRenderStateMan::SunType, cRenderStateMan::SunYawOffset, deg2rad, cRenderStateMan::SunPitchOffset, EA::Math::fSinCos, t4mat::getOffset, t4vect::operator-, t4vect::operator*, t4vect::setw, t4Vector::t4Vector, t4vect::operator*=, t4vect::operator+=, t4vect::w, bxFailAsser

## object/instancenode  `buildMeshMat__13cInstanceNodePC15tInstanceRecordiR8t4Matrix`  99.48%  (50 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 13 global pseudos; near-ties (within 4%): none
- PSP debug: yes, frame 304 bytes, 21 stack slots written, 16 calls: bxFailAssert, as4Matrix, t4Matrix::operator=, t4Vector::t4Vector, t4mat::getOffset, t4vect::scale, t4mat::setOffset, animscalemult, t4mat::operator*

## object/railmodifier  `__13cRailModifierRC12tAddRailDataP15tInstanceRecord`  99.47%  (19 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 17 global pseudos; near-ties (within 4%): r223 (3 refs / 4 live = 7500, reg 3) vs r240 (3 / 4 = 7500, reg 2)
- PSP debug: yes, frame 192 bytes, 13 stack slots written, 22 calls: cRailLink::cRailLink, cRailModifierState::cRailModifierState, t4Matrix::t4Matrix, bxFailAssert, as3Vector, t4Vector::t4Vector, tBoundBox::tBoundBox, tBoundBox::expand, cRailModifier::buildXform, cRailModifier::updateBoundBox, cObjectInterface::getNash, nash::Nash::addnode, cObjectInterface::getWorld

## render/ps2graphicsman  `ApplyDisplayMode__15cPS2GraphicsManUiUiUiUiUiUiUisssb`  99.45%  (8 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 16 global pseudos; near-ties (within 4%): r122 (3 refs / 20 live = 1500, reg 19) vs r132 (2 / 13 = 1538, reg 18); r123 (3 refs / 21 live = 1428, reg 20) vs r128 (2 / 14 = 1428, reg 21); r205 (3 refs / 10 live = 3000, reg 4) vs r289 (3 / 10 = 3000, reg 5)
- PSP debug: no

## be/bedbbolt  `compactTables__9cBEBoltDB`  99.42%  (14 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 73 global pseudos; near-ties (within 4%): r118 (33 refs / 334 live = 4940, reg 30) vs r127 (9 / 53 = 5094, reg 17); r125 (11 refs / 22 live = 15000, reg 16) vs r175 (20 / 54 = 14814, reg 17); r128 (13 refs / 30 live = 13000, reg 16) vs r460 (27 / 83 = 13012, reg 19); r129 (15 refs / 68 live = 6617, reg 19) vs r632 (15 / 70 = 6428, reg 23); r129 (15 refs / 68 live = 6617, reg 19) vs r635 (15 / 67 = 6716, reg 22); r153 (20 refs / 30 live = 26666, reg 16) vs r335 (32 / 59 = 27118, reg 18)
- PSP debug: no

## wscript/wscriptfunc  `IsGamePathFunc__FiPQ24luno9cLunoCArg`  99.34%  (13 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 10 global pseudos; near-ties (within 4%): none
- PSP debug: yes, frame 96 bytes, 15 stack slots written, 7 calls: tIsGamePathData::tIsGamePathData, MEM_copy, bxFailAssert, luno::cLunoVar::getData, isGamePath, luno::cLunoVar::cLunoVar, luno::cLunoVar::~cLunoVar

## wscript/wscriptfunc  `IsGameModeFunc__FiPQ24luno9cLunoCArg`  99.34%  (13 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 10 global pseudos; near-ties (within 4%): none
- PSP debug: yes, frame 96 bytes, 15 stack slots written, 7 calls: tIsGameModeData::tIsGameModeData, MEM_copy, bxFailAssert, luno::cLunoVar::getData, isGameMode, luno::cLunoVar::cLunoVar, luno::cLunoVar::~cLunoVar

## wscript/wscriptfunc  `IsGameEventFunc__FiPQ24luno9cLunoCArg`  99.34%  (13 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 10 global pseudos; near-ties (within 4%): none
- PSP debug: yes, frame 96 bytes, 15 stack slots written, 7 calls: tIsGameEventData::tIsGameEventData, MEM_copy, bxFailAssert, luno::cLunoVar::getData, isGameEvent, luno::cLunoVar::cLunoVar, luno::cLunoVar::~cLunoVar

## be/belibrary  `readFromData__10cBELibraryPv`  99.34%  (9 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 29 global pseudos; near-ties (within 4%): r190 (10 refs / 19 live = 15789, reg 6) vs r197 (10 / 19 = 15789, reg 3); r196 (9 refs / 40 live = 6750, reg 5) vs r199 (4 / 12 = 6666, reg 2); r196 (9 refs / 40 live = 6750, reg 5) vs r200 (4 / 12 = 6666, reg 2)
- PSP debug: yes, frame 64 bytes, 10 stack slots written, 13 calls: bxFailAssert, memcpy, cBENewRaceInterface::getThis, cBENewPlayerInterface::getThis, cBEBAGTInterface::getThis, cBEMissionInterface::getThis, cBEScoreInterface::getThis, cBEStatInterface::getThis

## sound/musicsys  `__9cMusicSysiii14eSOUNDDEF_MODE`  99.29%  (59 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 0 global pseudos; near-ties (within 4%): none
- PSP debug: no

## fe/festatecharequip  `buildItemList__17cFEStateCharEquipi`  98.98%  (28 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 22 global pseudos; near-ties (within 4%): r122 (13 refs / 130 live = 3000, reg 20) vs r213 (7 / 46 = 3043, reg 19); r122 (13 refs / 130 live = 3000, reg 20) vs r282 (7 / 45 = 3111, reg 17); r137 (7 refs / 61 live = 2295, reg 22) vs r275 (9 / 116 = 2327, reg 21); r137 (7 refs / 61 live = 2295, reg 22) vs r285 (7 / 60 = 2333, reg 19); r213 (7 refs / 46 live = 3043, reg 19) vs r282 (7 / 45 = 3111, reg 17); r275 (9 refs / 116 live = 2327, reg 21) vs r285 (7 / 60 = 2333, reg 19)
- PSP debug: no

## main/gamestate  `preloadUpdate__18cGFTrackStartState`  98.96%  (33 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 20 global pseudos; near-ties (within 4%): r161 (3 refs / 12 live = 2500, reg 16) vs r224 (6 / 47 = 2553, reg 21); r193 (7 refs / 53 live = 2641, reg 20) vs r224 (6 / 47 = 2553, reg 21)
- PSP debug: yes, frame 112 bytes, 22 stack slots written, 68 calls: cSSXScriptEngine::IsLoadTrackComplete, cSSXScriptEngine::ReadyNISList, cSSXApp::getGame, cGame::getSectionMan, bxFailAssert, cSectionMan::getLocationID, cSSXScriptEngine::GetNISListState, cGame::getAI, cAI::isReadyToPurgeComputerRiders, cAI::isReadyToPurgeComputerActors, cBE::getBE, cBE::getInterfac

## fe/ovstateeventresults  `onGainTransition__24cOVState_FINAL_STANDINGSb`  98.89%  (134 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 37 global pseudos; near-ties (within 4%): r182 (6 refs / 50 live = 2400, reg 7) vs r272 (2 / 8 = 2500, reg 5); r262 (3 refs / 5 live = 6000, reg 3) vs r359 (6 / 20 = 6000, reg 5); r288 (3 refs / 14 live = 2142, reg 3) vs r292 (3 / 14 = 2142, reg 4); r443 (12 refs / 6 live = 60000, reg 32) vs r444 (10 / 5 = 60000, reg 2); r480 (4 refs / 500 live = 160, reg 19) vs r834 (3 / 180 = 166, reg 23); r638 (5 refs / 192 live = 520, reg 17) vs r782 (5 / 188 = 531, reg 21)
- PSP debug: yes, frame 16 bytes, 3 stack slots written, 0 calls: 

## snd/cmn/sst  `SNDSTRMI_parsedata`  98.86%  (7 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 12 global pseudos; near-ties (within 4%): r163 (4 refs / 7 live = 11428, reg 3) vs r241 (9 / 24 = 11250, reg 5); r169 (7 refs / 27 live = 5185, reg 9) vs r179 (7 / 26 = 5384, reg 8); r179 (7 refs / 26 live = 5384, reg 8) vs r183 (7 / 25 = 5600, reg 7)
- PSP debug: no

## ai/motion/wipeoutmotion  `resolveItemMotion__14cWipeoutMotion`  98.85%  (23 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 11 global pseudos; near-ties (within 4%): r138 (4 refs / 11 live = 7272, reg 33) vs r207 (4 / 11 = 7272, reg 3); r138 (4 refs / 11 live = 7272, reg 33) vs r295 (4 / 11 = 7272, reg 3)
- PSP debug: no

## render/ps2graphicsman  `Init__15cPS2GraphicsMan`  98.84%  (36 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 24 global pseudos; near-ties (within 4%): r175 (7 refs / 8 live = 17500, reg 3) vs r353 (6 / 7 = 17142, reg 32); r179 (5 refs / 5 live = 20000, reg 3) vs r339 (5 / 5 = 20000, reg 2); r179 (5 refs / 5 live = 20000, reg 3) vs r352 (5 / 5 = 20000, reg 2); r188 (5 refs / 5 live = 20000, reg 3) vs r339 (5 / 5 = 20000, reg 2); r188 (5 refs / 5 live = 20000, reg 3) vs r352 (5 / 5 = 20000, reg 2); r191 (5 refs / 5 live = 20000, reg 3) vs r339 (5 / 5 = 20000, reg 2)
- PSP debug: no

## sound/ssxMusic  `UpdateMusic__9cSSXAudio`  98.80%  (27 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 22 global pseudos; near-ties (within 4%): r126 (3 refs / 8 live = 3750, reg 4) vs r170 (7 / 36 = 3888, reg 36); r130 (3 refs / 16 live = 1875, reg 6) vs r339 (2 / 11 = 1818, reg 5); r149 (6 refs / 300 live = 400, reg 19) vs r208 (3 / 74 = 405, reg 18); r174 (3 refs / 6 live = 5000, reg 32) vs r187 (4 / 16 = 5000, reg 34)
- PSP debug: no

## fe/messagecenter  `initMessageCategories__Fv`  98.68%  (7 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 2 global pseudos; near-ties (within 4%): none
- PSP debug: no

## ai/control/handplantcontrol  `update__17cHandplantControlRC13tHandplantCmd`  98.65%  (16 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 26 global pseudos; near-ties (within 4%): r123 (9 refs / 39 live = 6923, reg 4) vs r189 (8 / 35 = 6857, reg 39); r123 (9 refs / 39 live = 6923, reg 4) vs r330 (4 / 12 = 6666, reg 2); r162 (3 refs / 9 live = 3333, reg 5) vs r321 (3 / 9 = 3333, reg 3); r189 (8 refs / 35 live = 6857, reg 39) vs r330 (4 / 12 = 6666, reg 2); r192 (5 refs / 9 live = 11111, reg 35) vs r196 (5 / 9 = 11111, reg 33); r245 (3 refs / 8 live = 3750, reg 3) vs r381 (4 / 22 = 3636, reg 34)
- PSP debug: yes, frame 128 bytes, 27 stack slots written, 54 calls: cRider::getMotionState, bxFailAssert, cRider::checkForReset, cRiderAnimBase::isCurrentAnimEndFlag, cRiderMetrix::evHandplantStart, cRider::flagEventBoostPowerUp, cHandplantControl::playHandplantAnim, EA::Math::fAbs, tHandplantCmd::getHandplantBalance, cSlider::RateSlide, rateslide, cRider::doLeanPos

## render/ps2bezierman  `QueuePatches__13cPS2BezierManiiPC11tPatchEntryRPUl`  98.61%  (11 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 20 global pseudos; near-ties (within 4%): none
- PSP debug: no

## sound/ssxSFX  `Lift__9cSSXAudioP6cRider`  98.57%  (5 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 1)
- allocator: 13 global pseudos; near-ties (within 4%): none
- PSP debug: yes, frame 80 bytes, 14 stack slots written, 32 calls: cSSXAudio::ReplayMode, cRider::isLocalHuman, cRider::getViewIndex, cSSXAudio::GetFocusRider, cRider::getAudioSpeed_0_to_1, SNDSYS_entercritical, SNDover, SNDSYS_leavecritical, cBankMonitor::BANKMONITOR_StopHandle, cBE::getBE, cBE::getInterface, bxFailAssert, cBENewRaceInterface::getGamePath, cSSXAud

## fe/festatemainmenu  `onWidgetEvent__16cFEStateMainMenuP8cUIThingUi`  98.53%  (23 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 10 global pseudos; near-ties (within 4%): none
- PSP debug: no

## fe/ovstateeventresults  `onCreateScreen__30cOVState_PEAKCHALLENGE_RESULTS`  97.99%  (61 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 30 global pseudos; near-ties (within 4%): r144 (5 refs / 21 live = 4761, reg 16) vs r544 (9 / 57 = 4736, reg 17); r150 (20 refs / 472 live = 1694, reg 22) vs r265 (16 / 388 = 1649, reg 23); r150 (20 refs / 472 live = 1694, reg 22) vs r455 (5 / 59 = 1694, reg 19); r265 (16 refs / 388 live = 1649, reg 23) vs r455 (5 / 59 = 1694, reg 19); r345 (10 refs / 48 live = 6250, reg 18) vs r403 (13 / 64 = 6093, reg 16); r417 (3 refs / 60 live = 500, reg 18) vs r523 (3 / 62 = 483, reg 19)
- PSP debug: no

## ai/rider  `loadRider__6cRider`  97.85%  (150 differing rows; retail-only copies 3, unfilled delay slots 0, branch-likely mismatches 1)
- allocator: 39 global pseudos; near-ties (within 4%): r170 (6 refs / 8 live = 15000, reg 2) vs r201 (6 / 8 = 15000, reg 4); r210 (4 refs / 13 live = 6153, reg 5) vs r400 (3 / 5 = 6000, reg 3); r210 (4 refs / 13 live = 6153, reg 5) vs r952 (3 / 5 = 6000, reg 3); r242 (11 refs / 14 live = 23571, reg 16) vs r995 (7 / 6 = 23333, reg 17); r989 (2 refs / 179 live = 111, reg 19) vs r990 (2 / 180 = 111, reg 20)
- PSP debug: yes, frame 688 bytes, 80 stack slots written, 109 calls: operator new, cAirPredictor::cAirPredictor, cAnimModel::cAnimModel, cBELibrary::getCharacterID, cBELibrary::getBoardTexture, cAnimModel::init, cRider::initIsBoard, tRiderLoadList::tRiderLoadList, cRider::populateMdlLoadList, cRider::populateTexLoadList, tRiderLoadList::updateDone, tRiderLoadList::ad

## fe/festatenetchallenge  `onWidgetCreate__22cFEStateChallengePopupP8cUIThing`  97.83%  (74 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 2 global pseudos; near-ties (within 4%): none
- PSP debug: no

## realcore/file/cmn/stream  `restartstream__FP15STREAMHEADERtagi`  97.80%  (24 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 22 global pseudos; near-ties (within 4%): r119 (8 refs / 6 live = 40000, reg 4) vs r130 (6 / 3 = 40000, reg 2); r136 (3 refs / 26 live = 1153, reg 5) vs r295 (2 / 18 = 1111, reg 6); r158 (5 refs / 17 live = 5882, reg 7) vs r259 (3 / 5 = 6000, reg 3); r225 (4 refs / 9 live = 8888, reg 5) vs r229 (4 / 9 = 8888, reg 3)
- PSP debug: yes, frame 96 bytes, 14 stack slots written, 12 calls: MUTEX_lock, inbetween, freerequest, MUTEX_unlock, MEM_copy, REAL_abortmessage, readcallback, PRINT_string, FILESYS_read, FILESYS_callbackop

## visualfx/boardwakefx  `update__12cBoardWakeFX`  97.80%  (64 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 50 global pseudos; near-ties (within 4%): r146 (8 refs / 37 live = 6486, reg 6) vs r362 (7 / 22 = 6363, reg 5); r149 (3 refs / 146 live = 205, reg 12) vs r153 (3 / 142 = 211, reg 11); r149 (3 refs / 146 live = 205, reg 12) vs r171 (3 / 144 = 208, reg 40); r153 (3 refs / 142 live = 211, reg 11) vs r171 (3 / 144 = 208, reg 40); r153 (3 refs / 142 live = 211, reg 11) vs r209 (3 / 138 = 217, reg 10); r161 (9 refs / 148 live = 1824, reg 37) vs r479 (4 / 44 = 1818, reg 36)
- PSP debug: yes, frame 1216 bytes, 156 stack slots written, 79 calls: cSSXApp::getGame, cGame::getSurfPropCache, cRiderState::getSurfaceType, cSurfPropCache::getSurfData, t4vect::operator*, t4vect::operator+=, t4vect::operator+, t4vect::z, EA::Math::fAbs, cRider::isBoard, cAnimModel::getSkelMatricesScaled, t4mat::getXAxis, t4vect::operator-, t4vect::operator%, kph2cps

## visualfx/dynamicsprayfx  `updateChunkySpray__15cDynamicSprayFX`  97.73%  (112 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 67 global pseudos; near-ties (within 4%): r116 (78 refs / 510 live = 9176, reg 17) vs r985 (7 / 15 = 9333, reg 16); r149 (5 refs / 236 live = 423, reg 58) vs r166 (5 / 234 = 427, reg 57); r149 (5 refs / 236 live = 423, reg 58) vs r169 (5 / 230 = 434, reg 56); r155 (13 refs / 121 live = 3223, reg 19) vs r160 (13 / 120 = 3250, reg 18); r155 (13 refs / 121 live = 3223, reg 19) vs r162 (13 / 119 = 3277, reg 16); r160 (13 refs / 120 live = 3250, reg 18) vs r162 (13 / 119 = 3277, reg 16)
- PSP debug: no

## fe/ovstatemap  `onWidgetEvent__15cUITemplate_MAPP8cUIThingUi`  97.65%  (86 differing rows; retail-only copies 3, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 43 global pseudos; near-ties (within 4%): r138 (3 refs / 4 live = 7500, reg 3) vs r505 (3 / 4 = 7500, reg 2); r156 (4 refs / 20 live = 4000, reg 4) vs r207 (2 / 5 = 4000, reg 2); r156 (4 refs / 20 live = 4000, reg 4) vs r208 (2 / 5 = 4000, reg 2); r156 (4 refs / 20 live = 4000, reg 4) vs r628 (2 / 5 = 4000, reg 2); r156 (4 refs / 20 live = 4000, reg 4) vs r629 (2 / 5 = 4000, reg 2); r160 (3 refs / 6 live = 5000, reg 3) vs r173 (3 / 6 = 5000, reg 5)
- PSP debug: yes, frame 560 bytes, 64 stack slots written, 180 calls: cBE::getBE, cBE::getInterface, cUIState::getEngine, cUIEngine::getSoundInterface, cUIThing::getMiscData, cBENewPlayerInterface::isFirstTimeOnTrack, cUITemplate_MAP::isSelectPeakEvent, cUITemplate_MAP::setShowInfo, cUITemplate_MAP::setupPeakInfo, cUITemplate_MAP::setupMenuFocus, cUITemplate_MAP::setu

## intersect/riderspheretree  `sphTreeRLE__FPUcT0ii`  97.65%  (41 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 12 global pseudos; near-ties (within 4%): r126 (17 refs / 33 live = 20606, reg 4) vs r132 (10 / 15 = 20000, reg 5)
- PSP debug: no

## visualfx/avalanche  `getFrameData__20tActiveAvalancheNodef`  97.63%  (152 differing rows; retail-only copies 2, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 42 global pseudos; near-ties (within 4%): r124 (10 refs / 421 live = 712, reg 54) vs r155 (12 / 524 = 687, reg 55); r159 (13 refs / 60 live = 6500, reg 33) vs r681 (6 / 19 = 6315, reg 35); r159 (13 refs / 60 live = 6500, reg 33) vs r695 (6 / 18 = 6666, reg 37); r165 (15 refs / 23 live = 19565, reg 5) vs r374 (12 / 18 = 20000, reg 37); r165 (15 refs / 23 live = 19565, reg 5) vs r381 (12 / 19 = 18947, reg 38); r179 (10 refs / 520 live = 576, reg 56) vs r206 (10 / 518 = 579, reg 21)
- PSP debug: yes, frame 496 bytes, 41 stack slots written, 30 calls: tActiveAvalancheNode::calculateScale, t4Matrix::operator=, cAvalanche::UpdateTimeStep, t4Vector::t4Vector, t4vect::operator+, cAvalanche::PatchColourScale2, t4vect::operator*, cBaseClass_DynamicEmitter::getBaseEmitter, cDynamicColourEmitter::update, t4vect::operator+=, t3Vector::t3Vector, t3vect::op

## fe/festatecharequip  `__17cFEStateCharEquipP9cUIEnginecbT3`  97.60%  (20 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 0 global pseudos; near-ties (within 4%): none
- PSP debug: no

## animation/animmodel  `getFrameRoot__10cAnimModelRC15tAnimBlendFramei`  97.27%  (86 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 23 global pseudos; near-ties (within 4%): r119 (5 refs / 33 live = 3030, reg 7) vs r130 (4 / 27 = 2962, reg 10); r143 (9 refs / 10 live = 27000, reg 9) vs r195 (8 / 9 = 26666, reg 7); r339 (20 refs / 47 live = 17021, reg 3) vs r398 (6 / 7 = 17142, reg 32)
- PSP debug: yes, frame 272 bytes, 29 stack slots written, 26 calls: cAnimDataBase::getAnimDataBase, cAnimDataBase::getNumFrameParts, cAnimDataBase::getFramePartID, bxFailAssert, cAnimDataBase::getFramePartData, t4Vector::t4Vector, as4Vector, t4vect::scale, tPose::xform, DecodeQuat, tquat::operator[], tQuaternion::tQuaternion, tquat::operator*

## render/ps2glow  `BuildDepthFogTable__15cPS2GraphicsManPci`  97.23%  (83 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 59 global pseudos; near-ties (within 4%): r174 (3 refs / 50 live = 600, reg 4) vs r470 (5 / 172 = 581, reg 5); r184 (3 refs / 14 live = 2142, reg 3) vs r438 (3 / 14 = 2142, reg 5); r282 (3 refs / 62 live = 483, reg 10) vs r295 (3 / 60 = 500, reg 9); r310 (3 refs / 112 live = 267, reg 5) vs r319 (3 / 114 = 263, reg 45); r310 (3 refs / 112 live = 267, reg 5) vs r330 (3 / 110 = 272, reg 44); r310 (3 refs / 112 live = 267, reg 5) vs r332 (3 / 108 = 277, reg 43)
- PSP debug: no

## render/ps2bezierman  `DrawPatches__13cPS2BezierMan`  97.18%  (104 differing rows; retail-only copies 3, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 33 global pseudos; near-ties (within 4%): none
- PSP debug: no

## visualfx/splashfx  `update__14cSplashManager`  97.15%  (65 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 21 global pseudos; near-ties (within 4%): r116 (29 refs / 234 live = 4957, reg 7) vs r541 (3 / 6 = 5000, reg 39); r248 (4 refs / 50 live = 1600, reg 33) vs r395 (3 / 18 = 1666, reg 2); r305 (6 refs / 45 live = 2666, reg 38) vs r390 (4 / 30 = 2666, reg 36)
- PSP debug: yes, frame 160 bytes, 26 stack slots written, 31 calls: cSplashToggles::Enable, cSSXApp::getGame, cGame::getNumGameView, cGame::getGameView, cSimpleCamera::getPosition, t4vect::operator-, t4vect::operator~, cps2kph, cSplashManager::AddSplashes, tDrop::active, bxFailAssert, tDrop::update, frand, cSplashToggles::NumIceCrystals, cSplashToggles::PercentageIc

## util/menu  `render__14cGraphMenuItemRC5tRect`  97.05%  (75 differing rows; retail-only copies 3, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 29 global pseudos; near-ties (within 4%): r116 (38 refs / 219 live = 8675, reg 18) vs r455 (9 / 30 = 9000, reg 17); r126 (6 refs / 18 live = 6666, reg 32) vs r411 (5 / 15 = 6666, reg 4); r234 (3 refs / 20 live = 1500, reg 6) vs r431 (2 / 13 = 1538, reg 8); r249 (3 refs / 18 live = 1666, reg 5) vs r427 (3 / 18 = 1666, reg 34); r270 (13 refs / 79 live = 4936, reg 19) vs r458 (9 / 53 = 5094, reg 17)
- PSP debug: no

## fe/hudradar  `renderProgress__13cHUDRiderPartP6cRider`  97.04%  (113 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 97 global pseudos; near-ties (within 4%): r116 (39 refs / 760 live = 2565, reg 17) vs r855 (13 / 149 = 2617, reg 16); r117 (4 refs / 10 live = 8000, reg 5) vs r545 (10 / 36 = 8333, reg 39); r117 (4 refs / 10 live = 8000, reg 5) vs r832 (7 / 18 = 7777, reg 4); r117 (4 refs / 10 live = 8000, reg 5) vs r916 (16 / 83 = 7710, reg 11); r117 (4 refs / 10 live = 8000, reg 5) vs r922 (14 / 53 = 7924, reg 38); r117 (4 refs / 10 live = 8000, reg 5) vs r1053 (16 / 81 = 7901, reg 10)
- PSP debug: no

## bx/math3d  `fATan__Q22EA4Mathf`  96.84%  (16 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 3 global pseudos; near-ties (within 4%): none
- PSP debug: yes, frame 32 bytes, 2 stack slots written, 2 calls: atanf

## main/inputsync  `preupdate__10cInputSync`  96.83%  (34 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 43 global pseudos; near-ties (within 4%): r137 (8 refs / 7 live = 34285, reg 3) vs r165 (19 / 23 = 33043, reg 7); r137 (8 refs / 7 live = 34285, reg 3) vs r210 (19 / 23 = 33043, reg 7); r165 (19 refs / 23 live = 33043, reg 7) vs r207 (13 / 12 = 32500, reg 5); r177 (7 refs / 66 live = 2121, reg 9) vs r180 (7 / 64 = 2187, reg 8); r177 (7 refs / 66 live = 2121, reg 9) vs r225 (7 / 64 = 2187, reg 8); r180 (7 refs / 64 live = 2187, reg 8) vs r222 (7 / 66 = 2121, reg 9)
- PSP debug: yes, frame 3440 bytes, 21 stack slots written, 27 calls: GameComm, cGameComm::networkGameStartup, cGameComm::preupdateDisconnectedPlayers, cGameComm::syncInputEnabled, cGameComm::GetPlayerID, cGameComm::getPauseMenuImminent, cGameComm::isPauseMenu, cInputSync::processLocalInput, cGameComm::isServer, cInputSync::receiveClientInput, cInputSync::receiveServe

## object/railmodifier  `buildXform__13cRailModifier`  96.61%  (45 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 14 global pseudos; near-ties (within 4%): r169 (3 refs / 76 live = 394, reg 13) vs r216 (3 / 78 = 384, reg 14); r178 (5 refs / 82 live = 1219, reg 8) vs r284 (6 / 100 = 1200, reg 9)
- PSP debug: yes, frame 304 bytes, 21 stack slots written, 22 calls: bxFailAssert, as4Matrix, t4Matrix::operator=, t4Vector::t4Vector, t4mat::getOffset, t4vect::scale, t4mat::setOffset, animscalemult, t4mat::operator*, t4mat::transposeInverse, operator new, cRailSpaceNode::cRailSpaceNode, cObjectInterface::getWorld, cWorld::getSplineResource

## fe/festatenetmainmenu  `onWidgetEvent__13cFEStateStatsP8cUIThingUi`  96.58%  (76 differing rows; retail-only copies 4, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 5 global pseudos; near-ties (within 4%): none
- PSP debug: no

## lib/path/pathnode  `PATHI_queuenode__FP9PATHTRACK`  96.56%  (65 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 31 global pseudos; near-ties (within 4%): r117 (7 refs / 366 live = 382, reg 20) vs r118 (5 / 266 = 375, reg 16); r123 (10 refs / 264 live = 1136, reg 18) vs r126 (14 / 378 = 1111, reg 19); r254 (7 refs / 35 live = 4000, reg 6) vs r288 (4 / 20 = 4000, reg 8); r315 (3 refs / 3 live = 10000, reg 2) vs r646 (7 / 14 = 10000, reg 4); r470 (3 refs / 12 live = 2500, reg 8) vs r647 (5 / 41 = 2439, reg 7)
- PSP debug: no

## bx/blockman  `init__9cBlockManiPC14tBlockPoolDesci`  96.47%  (13 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 0 global pseudos; near-ties (within 4%): none
- PSP debug: no

## lib/path/pathaction  `PATHI_serviceaction__FP9PATHEVENTP10PATHACTION`  96.43%  (153 differing rows; retail-only copies 4, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 70 global pseudos; near-ties (within 4%): r127 (112 refs / 347 live = 19365, reg 18) vs r227 (39 / 101 = 19306, reg 16); r128 (6 refs / 10 live = 12000, reg 5) vs r130 (6 / 10 = 12000, reg 6); r154 (12 refs / 36 live = 10000, reg 7) vs r535 (6 / 12 = 10000, reg 4); r161 (8 refs / 29 live = 8275, reg 8) vs r169 (6 / 15 = 8000, reg 5); r230 (16 refs / 26 live = 24615, reg 4) vs r606 (6 / 5 = 24000, reg 3); r230 (16 refs / 26 live = 24615, reg 4) vs r934 (6 / 5 = 24000, reg 3)
- PSP debug: no

## bx/math3d  `fASin__Q22EA4Mathf`  96.31%  (18 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 1 global pseudos; near-ties (within 4%): none
- PSP debug: yes, frame 32 bytes, 2 stack slots written, 4 calls: asinf

## fe/festatenetconfig  `readNetSettings__17cFEStateNetConfig`  96.25%  (23 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 12 global pseudos; near-ties (within 4%): none
- PSP debug: no

## dirtysock/tags  `TagFieldSetString`  96.14%  (16 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: not run (C file or no source found)
- PSP debug: no

## snd/mix/sfrsf  `SFILTER_rsf__FPviT0T0i`  96.04%  (33 differing rows; retail-only copies 2, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 0 global pseudos; near-ties (within 4%): none
- PSP debug: yes, frame 96 bytes, 13 stack slots written, 2 calls: psprsf, MIXI_verifyfloats

## object/crowdman3d  `removeSection__13tCrowd3DBlockUi`  95.76%  (10 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 3 global pseudos; near-ties (within 4%): none
- PSP debug: no

## fe/festatenetaccount  `challengePlayer__11cFEStateNetPCcP8cUIStateUii`  95.61%  (18 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 5 global pseudos; near-ties (within 4%): none
- PSP debug: no

## camera/camera  `avoidGround__7cCamera`  95.58%  (41 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 17 global pseudos; near-ties (within 4%): r128 (5 refs / 182 live = 549, reg 56) vs r255 (3 / 54 = 555, reg 55)
- PSP debug: yes, frame 1632 bytes, 121 stack slots written, 52 calls: cSSXApp::getGame, cGame::getNash, operator*, t4vect::operator+, t4vect::operator-, t4vect::operator~, t4vect::z, EA::Math::fSqrt, t4vect::operator%, t4vect::operator*, t4vect::makeLength, cWorldLine::cWorldLine, cBXNash::terrainIntersect, t4vect::operator+=, cChaseCameraController::shouldDoExtraGrou

## snd/mix/sfxrevc  `SNDMIXI_restorefx2__Fv`  95.38%  (11 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 10 global pseudos; near-ties (within 4%): r134 (6 refs / 4 live = 30000, reg 4) vs r136 (6 / 4 = 30000, reg 2); r134 (6 refs / 4 live = 30000, reg 4) vs r182 (6 / 4 = 30000, reg 3); r136 (6 refs / 4 live = 30000, reg 2) vs r182 (6 / 4 = 30000, reg 3)
- PSP debug: no

## main/gamerender  `render__5cGame`  95.23%  (382 differing rows; retail-only copies 0, unfilled delay slots 1, branch-likely mismatches 0)
- allocator: 68 global pseudos; near-ties (within 4%): r148 (2 refs / 18 live = 1111, reg 17) vs r1137 (7 / 130 = 1076, reg 54); r509 (18 refs / 296 live = 2432, reg 53) vs r511 (31 / 514 = 2412, reg 19); r515 (11 refs / 512 live = 644, reg 30) vs r517 (11 / 511 = 645, reg 23); r515 (11 refs / 512 live = 644, reg 30) vs r519 (11 / 510 = 647, reg 22); r515 (11 refs / 512 live = 644, reg 30) vs r959 (11 / 509 = 648, reg 21); r515 (11 refs / 512 live = 644, reg 30) vs r1023 (2 / 30 = 666, reg 16)
- PSP debug: yes, frame ? bytes, 39 stack slots written, 220 calls: cGame::cacheModelsAndPatches, cGraphicsMan::getGraphicsMan, cPSPGraphicsMan::ResetSubList, cGraphicsMan::RenderFullScreenEffects, cAppMan::getAppMan, cAppMan::getTick, cScopeTimer::cScopeTimer, cFadeScreen::drawFade, cPSPGraphicsMan::DrawFrame, cScopeTimer::~cScopeTimer, cVidEngine::IsVideoEnginePla

## camera/camera  `updateCamMat__7cCamera`  95.23%  (150 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 0 global pseudos; near-ties (within 4%): none
- PSP debug: yes, frame 704 bytes, 57 stack slots written, 56 calls: tPose::setIdentity, cCameraController::getAlgorithmList, cCameraAlgoList::begin, cCameraAlgoList::length, cCameraAlgorithm::getType, cCamera::getCurrentController, bxFailAssert, operator*, t4vect::operator+, cCameraAlgoListNode::getNext, t4vect::w, cLookAtChaseAlgorithm::calcPitchHeading, cLookAtCha

## lib/spch/spchevnt  `iSPCH_AddEvent`  95.23%  (27 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: not run (C file or no source found)
- PSP debug: no

## lib/spch/spchpick  `iSPCH_ChooseSamples`  94.89%  (62 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: not run (C file or no source found)
- PSP debug: no

## snd/cmn/smidi  `SNDI_midiparsenoteon__FiP11SNDMIDICHANii`  94.54%  (21 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 12 global pseudos; near-ties (within 4%): r134 (3 refs / 7 live = 4285, reg 4) vs r135 (3 / 7 = 4285, reg 5)
- PSP debug: no

## fe/festatenetchallenge  `setRankedSettings__22cFEStateChallengePopupb`  94.50%  (7 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 2 global pseudos; near-ties (within 4%): none
- PSP debug: no

## luno/lunotable  `set__Q24luno10cLunoTableRCQ24luno8cLunoVarT1`  94.21%  (125 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 31 global pseudos; near-ties (within 4%): r116 (2 refs / 5 live = 4000, reg 4) vs r120 (4 / 20 = 4000, reg 7); r140 (3 refs / 20 live = 1500, reg 17) vs r228 (3 / 20 = 1500, reg 18); r161 (4 refs / 25 live = 3200, reg 17) vs r367 (4 / 25 = 3200, reg 18); r164 (3 refs / 22 live = 1363, reg 18) vs r370 (3 / 22 = 1363, reg 21)
- PSP debug: yes, frame 80 bytes, 12 stack slots written, 23 calls: luno::cLunoVar::isNil, luno::cLunoVar::asIndex, bxFailAssert, luno::cLunoTableEntry::isNil, luno::cLunoTableEntry::getNext, luno::cLunoTableEntry::setIndex, luno::cLunoTableEntry::setValue, luno::cLunoTableEntry::getIndex, luno::cLunoVar::operator==, luno::cLunoTableEntry::setNext, operator new, lun

## ui/uilistbox  `render2D__10cUIListBoxff`  94.20%  (40 differing rows; retail-only copies 1, unfilled delay slots 1, branch-likely mismatches 0)
- allocator: 24 global pseudos; near-ties (within 4%): r117 (3 refs / 122 live = 245, reg 52) vs r118 (3 / 122 = 245, reg 53); r224 (3 refs / 15 live = 2000, reg 37) vs r309 (5 / 50 = 2000, reg 35); r224 (3 refs / 15 live = 2000, reg 37) vs r333 (5 / 48 = 2083, reg 7); r224 (3 refs / 15 live = 2000, reg 37) vs r543 (6 / 58 = 2068, reg 6); r309 (5 refs / 50 live = 2000, reg 35) vs r333 (5 / 48 = 2083, reg 7); r309 (5 refs / 50 live = 2000, reg 35) vs r543 (6 / 58 = 2068, reg 6)
- PSP debug: yes, frame 496 bytes, 21 stack slots written, 62 calls: cUIListBox::getFont, t3vect::x, t3vect::y, t2Vector::t2Vector, cFont::setScale, cUIThing::isStatic, cUIListBox::getUseStaticColour, cFont::setColor, cUIListBox::hasShadow, cUIThing::getColour, cFont::setShadowColor, cFont::setShadowOffset, cFont::clearShadowOffset, cUIThing::getDrawLayer, cGraphicsM

## render/ps2graphicsman  `GetTexel__15cPS2GraphicsManUiff13eGMFilterMode`  94.04%  (108 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 37 global pseudos; near-ties (within 4%): r119 (8 refs / 31 live = 7741, reg 44) vs r120 (8 / 32 = 7500, reg 45); r119 (8 refs / 31 live = 7741, reg 44) vs r205 (3 / 4 = 7500, reg 32); r119 (8 refs / 31 live = 7741, reg 44) vs r227 (3 / 4 = 7500, reg 32); r119 (8 refs / 31 live = 7741, reg 44) vs r249 (3 / 4 = 7500, reg 32); r119 (8 refs / 31 live = 7741, reg 44) vs r261 (3 / 4 = 7500, reg 3); r119 (8 refs / 31 live = 7741, reg 44) vs r273 (3 / 4 = 7500, reg 3)
- PSP debug: no

## snd/ps2/snddrv  `SNDPLATFORM_memalloc`  93.88%  (24 differing rows; retail-only copies 2, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 15 global pseudos; near-ties (within 4%): r122 (12 refs / 9 live = 40000, reg 6) vs r124 (9 / 7 = 38571, reg 7); r262 (4 refs / 164 live = 487, reg 22) vs r264 (3 / 60 = 500, reg 21)
- PSP debug: no

## visualfx/renderstateman  `update__15cRenderStateMan19eRenderStateQueryIdfff`  93.33%  (163 differing rows; retail-only copies 4, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 60 global pseudos; near-ties (within 4%): r117 (3 refs / 17 live = 1764, reg 54) vs r316 (4 / 44 = 1818, reg 53); r118 (3 refs / 16 live = 1875, reg 53) vs r192 (7 / 73 = 1917, reg 16); r167 (5 refs / 14 live = 7142, reg 6) vs r314 (6 / 17 = 7058, reg 35); r215 (3 refs / 10 live = 3000, reg 3) vs r304 (7 / 46 = 3043, reg 8); r215 (3 refs / 10 live = 3000, reg 3) vs r391 (3 / 10 = 3000, reg 35); r215 (3 refs / 10 live = 3000, reg 3) vs r409 (3 / 10 = 3000, reg 4)
- PSP debug: yes, frame 688 bytes, 58 stack slots written, 66 calls: cRenderStateMan::isInNIS, cSSXApp::getGame, cGame::getSectionMan, cSectionMan::getLocationID, cSectionMan::getWorldSectionIDFromBELocationID, cGame::getWorld, cWorld::isSectionActive, cWorldPainterMan::setCurrSection, cGame::getAI, cAI::getRider, bxFailAssert, cRider::isInTunnel, cRider::getPatchRID

## sound/ssxSFX  `LoadTriggerBank__9cSSXAudioPcRi`  93.22%  (9 differing rows; retail-only copies 2, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 6 global pseudos; near-ties (within 4%): none
- PSP debug: no

## main/memcard  `SetState__17cMCOverlayManager22tMCOverlayManagerState`  93.17%  (93 differing rows; retail-only copies 2, unfilled delay slots 1, branch-likely mismatches 0)
- allocator: 5 global pseudos; near-ties (within 4%): none
- PSP debug: yes, frame 2112 bytes, 11 stack slots written, 16 calls: _consoleout, cMCOverlayManager::SetAction, cMCOverlayManager::checkDevice, cMCOverlayManager::GatherDeviceInfo, cMCOverlayManager::setTitleString, bxFailAssert, cMCOverlayManager::getFileName, strcpy

## lib/path/pathinit  `PATH_createstream__FiPciPviiT1i`  92.91%  (58 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 35 global pseudos; near-ties (within 4%): r117 (7 refs / 153 live = 915, reg 21) vs r125 (3 / 32 = 937, reg 20); r118 (3 refs / 66 live = 454, reg 23) vs r344 (2 / 44 = 454, reg 18); r118 (3 refs / 66 live = 454, reg 23) vs r351 (2 / 45 = 444, reg 20); r127 (19 refs / 25 live = 30400, reg 6) vs r271 (6 / 4 = 30000, reg 2); r174 (3 refs / 16 live = 1875, reg 7) vs r255 (3 / 16 = 1875, reg 3); r269 (3 refs / 25 live = 1200, reg 5) vs r280 (3 / 24 = 1250, reg 4)
- PSP debug: no

## ai/rider  `OnEndObjectUse__6cRideri`  92.79%  (21 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 12 global pseudos; near-ties (within 4%): r151 (3 refs / 7 live = 4285, reg 19) vs r189 (7 / 32 = 4375, reg 17)
- PSP debug: yes, frame 48 bytes, 8 stack slots written, 8 calls: cScriptObjRider::OnEndObjectUse, cRider::initAlways, cScriptEntity::GetPlayer, GetSSXActorHeader, bxFailAssert, cAudioInterface::bxAudio, cBankMonitor::BANKMONITOR_StopHandle

## tagfile/tagfile  `_TagFileAddTagToMap`  91.34%  (12 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: not run (C file or no source found)
- PSP debug: no

## fe/festaterewards  `updateMarkers__20cFEStateMountainRoom`  91.34%  (60 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 19 global pseudos; near-ties (within 4%): r138 (4 refs / 2 live = 40000, reg 66) vs r139 (4 / 2 = 40000, reg 65); r138 (4 refs / 2 live = 40000, reg 66) vs r140 (4 / 2 = 40000, reg 64); r139 (4 refs / 2 live = 40000, reg 65) vs r140 (4 / 2 = 40000, reg 64); r419 (18 refs / 230 live = 3130, reg 30) vs r422 (18 / 229 = 3144, reg 23); r419 (18 refs / 230 live = 3130, reg 30) vs r425 (18 / 228 = 3157, reg 22); r419 (18 refs / 230 live = 3130, reg 30) vs r428 (18 / 227 = 3171, reg 21)
- PSP debug: no

## fe/all_in_one_fe2  `func_002127E8__Fii`  91.33%  (4064 differing rows; retail-only copies 26, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 0 global pseudos; near-ties (within 4%): none
- PSP debug: no

## main/gamerender  `renderVideo__5cGame`  90.89%  (117 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 15 global pseudos; near-ties (within 4%): r219 (3 refs / 180 live = 166, reg 21) vs r240 (3 / 178 = 168, reg 20); r313 (2 refs / 34 live = 588, reg 18) vs r374 (4 / 140 = 571, reg 55)
- PSP debug: yes, frame 224 bytes, 21 stack slots written, 63 calls: cGameViewMan::getNumView, cGameViewMan::setCurrentViewNum, cGameViewMan::getCurrentView, cGameViewMan::getViewRect, cPSPGraphicsMan::SetViewportWindow, cSimpleCamera::getFOV, cSimpleCamera::getNear, cSimpleCamera::getFar, cPSPGraphicsMan::SetViewportPerspective, cSimpleCamera::getCamMat, cPSPGraphic

## snd/mix/smixlowp  `MIX_setlowpass`  90.41%  (14 differing rows; retail-only copies 0, unfilled delay slots 1, branch-likely mismatches 0)
- allocator: 5 global pseudos; near-ties (within 4%): none
- PSP debug: yes, frame 48 bytes, 7 stack slots written, 8 calls: iSNDabortmsg, SNDMEMI_allocd, SFILTER_createLPFRC, SFILTER_add, SNDI_ftoiround, SFILTER_modifyLPFRC, SFILTER_remove, SNDMEMI_free

## realcore/file/ps2/cdvd  `CDVD_readstep`  88.86%  (56 differing rows; retail-only copies 2, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: not run (C file or no source found)
- PSP debug: no

## fe/festatebigradio  `updatePlayListCheckMarks__19cFEStateRequestLine`  88.76%  (26 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 7 global pseudos; near-ties (within 4%): none
- PSP debug: yes, frame 48 bytes, 8 stack slots written, 5 calls: cFEStateRequestLine::isSongSelected, cUIIcon::setElement, cFEStateRequestLine::isSongOwned

## animation/animmodel  `blend__10cAnimModeliPC15tAnimBlendFrameb`  88.70%  (347 differing rows; retail-only copies 7, unfilled delay slots 0, branch-likely mismatches 1)
- allocator: 99 global pseudos; near-ties (within 4%): r116 (78 refs / 659 live = 7101, reg 21) vs r439 (50 / 341 = 7331, reg 20); r116 (78 refs / 659 live = 7101, reg 21) vs r983 (12 / 51 = 7058, reg 22); r143 (11 refs / 6 live = 55000, reg 3) vs r250 (9 / 5 = 54000, reg 4); r158 (11 refs / 14 live = 23571, reg 3) vs r864 (12 / 15 = 24000, reg 6); r158 (11 refs / 14 live = 23571, reg 3) vs r904 (8 / 10 = 24000, reg 6); r236 (8 refs / 8 live = 30000, reg 4) vs r246 (6 / 4 = 30000, reg 5)
- PSP debug: yes, frame 18480 bytes, 70 stack slots written, 38 calls: cAnimDataBase::getAnimDataBase, bxFailAssert, MEM_fill, cAnimDataBase::getNumFrameParts, cAnimDataBase::getFramePartID, MEM_copy, cAnimDataBase::getFramePartData, __ashldi3, t4vect::x, t4vect::y, t4vect::z, t4vect::w, as4Vector, t4vect::scale, tPose::xform, OffsetBlend, DecodeQuat, tquat::operator[]

## shape/cmn/shpgetoffset  `SHAPEI_pixeloffset16`  87.35%  (9 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 9 global pseudos; near-ties (within 4%): r121 (3 refs / 13 live = 2307, reg 9) vs r127 (3 / 13 = 2307, reg 10)
- PSP debug: no

## realcore/file/ps2/cdvd  `CDVD_scandir`  86.29%  (54 differing rows; retail-only copies 1, unfilled delay slots 1, branch-likely mismatches 0)
- allocator: not run (C file or no source found)
- PSP debug: no

## av/cmn/avsubtitle  `Init__Q24RCMP17AV_SUBTITLE_ARRAYPvUi`  86.10%  (510 differing rows; retail-only copies 3, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 11 global pseudos; near-ties (within 4%): r116 (16 refs / 60 live = 10666, reg 18) vs r122 (7 / 13 = 10769, reg 17); r118 (3 refs / 59 live = 508, reg 30) vs r119 (3 / 58 = 517, reg 23)
- PSP debug: no

## luno/lunovm  `execute__Q24luno7cLunoVMRCQ24luno9cLunoFuncRQ24luno8cLunoVar`  85.74%  (837 differing rows; retail-only copies 12, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 258 global pseudos; near-ties (within 4%): r129 (43 refs / 4146 live = 518, reg 30) vs r1980 (6 / 231 = 519, reg 20); r140 (6 refs / 15 live = 8000, reg 16) vs r218 (4 / 10 = 8000, reg 17); r140 (6 refs / 15 live = 8000, reg 16) vs r947 (10 / 36 = 8333, reg 17); r140 (6 refs / 15 live = 8000, reg 16) vs r1689 (6 / 15 = 8000, reg 19); r156 (9 refs / 9 live = 30000, reg 2) vs r195 (6 / 4 = 30000, reg 3); r156 (9 refs / 9 live = 30000, reg 2) vs r379 (6 / 4 = 30000, reg 3)
- PSP debug: yes, frame 336 bytes, 41 stack slots written, 106 calls: luno::cLunoFunc::getChunk, luno::cLunoFunc::getFuncNum, operator new[], __placement_array_new, bxFailAssert, luno::cLunoVar::operator=, luno::cLunoVar::isTrue, luno::cLunoVar::isFalse, luno::cLunoVar::operator!, luno::cLunoVar::~cLunoVar, luno::cLunoVar::operator-, luno::cLunoVar::operator==, luno::

## render/ps2graphicsman  `BuildPacket__12cPS2GridMeshiiP10tGridStripPc`  85.38%  (129 differing rows; retail-only copies 5, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 38 global pseudos; near-ties (within 4%): r159 (13 refs / 400 live = 975, reg 15) vs r293 (4 / 85 = 941, reg 9); r163 (9 refs / 199 live = 1356, reg 13) vs r337 (5 / 75 = 1333, reg 14); r209 (11 refs / 26 live = 12692, reg 5) vs r216 (5 / 8 = 12500, reg 4); r209 (11 refs / 26 live = 12692, reg 5) vs r429 (11 / 25 = 13200, reg 8); r421 (3 refs / 202 live = 148, reg 23) vs r427 (3 / 201 = 149, reg 22); r428 (11 refs / 52 live = 6346, reg 10) vs r525 (5 / 16 = 6250, reg 11)
- PSP debug: no

## fe/ovstatehud  `onRender2D__13cOVStateHUD1P`  84.63%  (2305 differing rows; retail-only copies 67, unfilled delay slots 3, branch-likely mismatches 0)
- allocator: 176 global pseudos; near-ties (within 4%): r116 (602 refs / 3979 live = 13616, reg 22) vs r934 (12 / 26 = 13846, reg 17); r116 (602 refs / 3979 live = 13616, reg 22) vs r4174 (14 / 30 = 14000, reg 16); r260 (2 refs / 30 live = 666, reg 16) vs r4148 (28 / 1664 = 673, reg 17); r276 (5 refs / 5 live = 20000, reg 2) vs r2441 (15 / 22 = 20454, reg 4); r276 (5 refs / 5 live = 20000, reg 2) vs r2740 (15 / 23 = 19565, reg 8); r276 (5 refs / 5 live = 20000, reg 2) vs r3304 (6 / 6 = 20000, reg 6)
- PSP debug: yes, frame 4880 bytes, 380 stack slots written, 564 calls: cVisualEffectsTest::HUDEnable, sprintf, t2Vector::t2Vector, tARGB::tARGB, cRenderToggles::DisableHUD, cBE::getBE, cBE::getInterface, cGraphicsMan::PushDrawState, cGraphicsMan::SetDefaultDrawState, cGraphicsMan::SetFog, cGraphicsMan::SetPixelTest, cGraphicsMan::SetBlendMode, cSSXApp::getGame, cGame::

## sound/ssxMusic  `ResetMusicLevel__9cSSXAudioP6cRider`  84.29%  (5 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 3 global pseudos; near-ties (within 4%): none
- PSP debug: no

## render/ps2graphicsman  `EnumerateDisplayModes__15cPS2GraphicsMan`  83.87%  (32 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 11 global pseudos; near-ties (within 4%): r116 (7 refs / 44 live = 3181, reg 19) vs r241 (9 / 82 = 3292, reg 18); r198 (3 refs / 74 live = 405, reg 52) vs r236 (3 / 72 = 416, reg 30); r234 (3 refs / 70 live = 428, reg 23) vs r236 (3 / 72 = 416, reg 30)
- PSP debug: no

## bx/dynamicmem_tail  `func_00320550__Fii`  80.66%  (189 differing rows; retail-only copies 2, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 0 global pseudos; near-ties (within 4%): none
- PSP debug: no

## dirtysock/lobbysort  `LobbyMSort`  80.08%  (179 differing rows; retail-only copies 3, unfilled delay slots 1, branch-likely mismatches 0)
- allocator: not run (C file or no source found)
- PSP debug: no

## render/ps2glow  `WriteFogDraw__15cPS2GraphicsManiiPPc`  77.70%  (157 differing rows; retail-only copies 2, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 17 global pseudos; near-ties (within 4%): r121 (5 refs / 132 live = 757, reg 21) vs r126 (5 / 130 = 769, reg 30); r294 (7 refs / 26 live = 5384, reg 7) vs r450 (7 / 27 = 5185, reg 8); r308 (5 refs / 50 live = 2000, reg 13) vs r318 (5 / 48 = 2083, reg 12); r315 (3 refs / 35 live = 857, reg 17) vs r338 (3 / 36 = 833, reg 16); r440 (7 refs / 29 live = 4827, reg 10) vs r447 (7 / 28 = 5000, reg 9); r447 (7 refs / 28 live = 5000, reg 9) vs r450 (7 / 27 = 5185, reg 8)
- PSP debug: no

## main/crowdman2d  `renderFlashes__11cCrowdMan2d`  75.22%  (91 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 7 global pseudos; near-ties (within 4%): r119 (6 refs / 156 live = 769, reg 19) vs r140 (7 / 186 = 752, reg 20); r158 (3 refs / 198 live = 151, reg 22) vs r187 (3 / 194 = 154, reg 21)
- PSP debug: no

## render/ps2screentint  `DrawScreenTintPass__15cPS2GraphicsManiPPc`  74.68%  (237 differing rows; retail-only copies 2, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 28 global pseudos; near-ties (within 4%): r130 (7 refs / 215 live = 651, reg 21) vs r165 (6 / 185 = 648, reg 22); r130 (7 refs / 215 live = 651, reg 21) vs r173 (6 / 188 = 638, reg 23); r165 (6 refs / 185 live = 648, reg 22) vs r173 (6 / 188 = 638, reg 23); r335 (5 refs / 54 live = 1851, reg 13) vs r345 (5 / 52 = 1923, reg 12); r342 (3 refs / 36 live = 833, reg 17) vs r354 (3 / 35 = 857, reg 16); r345 (5 refs / 52 live = 1923, reg 12) vs r347 (5 / 50 = 2000, reg 11)
- PSP debug: no

## lib/spch/spchpick  `iSPCH_ChooseSentence`  74.30%  (134 differing rows; retail-only copies 2, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: not run (C file or no source found)
- PSP debug: no

## snd/cmn/satospkr  `SNDI_precalcaztospkrvol__Fv`  72.86%  (120 differing rows; retail-only copies 0, unfilled delay slots 1, branch-likely mismatches 0)
- allocator: 51 global pseudos; near-ties (within 4%): r116 (13 refs / 68 live = 5735, reg 19) vs r449 (9 / 46 = 5869, reg 18); r155 (5 refs / 20 live = 5000, reg 5) vs r247 (6 / 24 = 5000, reg 33); r155 (5 refs / 20 live = 5000, reg 5) vs r305 (6 / 24 = 5000, reg 33); r155 (5 refs / 20 live = 5000, reg 5) vs r385 (3 / 6 = 5000, reg 4); r178 (10 refs / 18 live = 16666, reg 5) vs r272 (6 / 7 = 17142, reg 6); r190 (6 refs / 36 live = 3333, reg 34) vs r195 (6 / 36 = 3333, reg 35)
- PSP debug: yes, frame 48 bytes, 5 stack slots written, 16 calls: SNDSYS_entercritical, SNDMEMI_allocd, SNDSYS_leavecritical, Snd::Util::Az65536To360, SNDI_equalpower, SNDI_ftoiround

## render/vifpacket  `func_00393048__Fii`  61.87%  (926 differing rows; retail-only copies 18, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 0 global pseudos; near-ties (within 4%): none
- PSP debug: no

## render/irradiance  `Rotate__11cIrradianceRC8t3Matrixii`  57.06%  (265 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 9 global pseudos; near-ties (within 4%): r116 (19 refs / 176 live = 4318, reg 12) vs r158 (19 / 171 = 4444, reg 59); r158 (19 refs / 171 live = 4444, reg 59) vs r187 (19 / 168 = 4523, reg 60)
- PSP debug: no

## render/irradiance  `AddDirectional__11cIrradianceffffRC8t3Vector`  54.19%  (138 differing rows; retail-only copies 1, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 22 global pseudos; near-ties (within 4%): r117 (3 refs / 95 live = 315, reg 44) vs r122 (3 / 94 = 319, reg 51); r117 (3 refs / 95 live = 315, reg 44) vs r125 (3 / 92 = 326, reg 50); r119 (9 refs / 105 live = 2571, reg 46) vs r120 (9 / 107 = 2523, reg 47); r122 (3 refs / 94 live = 319, reg 51) vs r125 (3 / 92 = 326, reg 50); r130 (9 refs / 174 live = 1551, reg 10) vs r307 (7 / 89 = 1573, reg 9); r137 (3 refs / 194 live = 154, reg 60) vs r139 (3 / 192 = 156, reg 59)
- PSP debug: no

## be/all_in_one_be  `func_0015B028`  50.02%  (689 differing rows; retail-only copies 6, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 0 global pseudos; near-ties (within 4%): none
- PSP debug: no

## util/all_in_one_util  `func_002D2988__Fii`  46.14%  (1043 differing rows; retail-only copies 21, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 0 global pseudos; near-ties (within 4%): none
- PSP debug: no

## fe/festatenetcreate  `onWidgetPair__17cFEStateLobbyMenuP7cUIPairUi`  22.68%  (22 differing rows; retail-only copies 0, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 5 global pseudos; near-ties (within 4%): none
- PSP debug: no

## snd/ps2/snddrv  `SNDPLATFORM_set3dpos__Fi`  21.48%  (330 differing rows; retail-only copies 4, unfilled delay slots 0, branch-likely mismatches 0)
- allocator: 34 global pseudos; near-ties (within 4%): r118 (6 refs / 44 live = 2727, reg 7) vs r150 (4 / 30 = 2666, reg 5); r127 (14 refs / 55 live = 7636, reg 16) vs r608 (20 / 105 = 7619, reg 17); r156 (5 refs / 28 live = 3571, reg 32) vs r488 (5 / 28 = 3571, reg 8); r252 (11 refs / 60 live = 5500, reg 5) vs r462 (5 / 18 = 5555, reg 33); r273 (3 refs / 4 live = 7500, reg 4) vs r495 (5 / 13 = 7692, reg 6)
- PSP debug: no
