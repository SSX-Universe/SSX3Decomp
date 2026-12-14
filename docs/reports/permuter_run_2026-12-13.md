# Random permuter run, 2026-12-13 to 2026-12-14

`~/ssx3-manager-tools/perm/randperm.py` (local, not in the repo) ran unattended for about 24 hours on 44 partials: the
ones at 98.5% or above with real instruction differences, plus the eight stack-slot-only ones. About 370,000
variants were compiled; no model usage while it ran. Scores are differing instruction rows against retail
(relocations and some immediates masked), before and after. The best variant of each function is kept outside the
repo in `~/ssx3-perm/<symbol>/best.cpp`.

## Results

- **cPS2GraphicsMan::DrawCharModel**: matched and landed (d2a7e07b). Sixteen locals declared at function scope in a
  found order plus three small statement moves; logged for the cleanup pass.
- **cPS2DeferManager::BuildChain**: matches, not landed. It needs two chained redundant temporaries (GCSE hash order).
  Decision (user): keep as a lead; land with the temporaries at the end if no clean form turns up.
  Variant: `~/ssx3-perm/BuildChain__16cPS2DeferManagerPPUlPUiPPcT3/MIN.cpp`.
- **cPS2BezierMan::QueuePatches**: 6 rows down to 1, from moving declarations to function scope and `shadowMask` as int.
  The closest lead; worth a hand finish.
- **cBEBoltDB::compactTables**: 18 down to 7, the same way (declarations hoisted to function scope).

What worked was almost always declaration placement: hoisting block-scope locals to function scope and their order,
which changes pseudo numbering and so stack-slot and register order. Operand swaps and type changes rarely helped.
Functions that did not move at all are mostly the GCSE hash-order cases (instruction count before GCSE), which
text mutations reach only by adding redundant code.

| Function | Rows before | Best | |
|---|---|---|---|
| `BuildChain__16cPS2DeferManagerPPUlPUiPPcT3` | 9 | 0 | match |
| `DrawCharModel__15cPS2GraphicsManPC15tMdfModelHeaderPCcfbi` | 5 | 0 | match |
| `AddTexture__10cPS2TexManPCcT1UiUiUi14eGMTexelFormat13eGMClutFormatT114` | 50 | 23 | -27 |
| `compile__10cAnimModelb` | 50 | 30 | -20 |
| `buildItemList__17cFEStateCharEquipi` | 27 | 16 | -11 |
| `compactTables__9cBEBoltDB` | 18 | 7 | -11 |
| `onGainTransition__24cOVState_FINAL_STANDINGSb` | 45 | 36 | -9 |
| `checkCollisions__17cCameraTriggerManR6cRider` | 29 | 22 | -7 |
| `HUFF_decompress__FPUcT0` | 22 | 16 | -6 |
| `QueuePatches__13cPS2BezierManiiPC11tPatchEntryRPUl` | 6 | 1 | -5 |
| `Init__15cPS2GraphicsMan` | 22 | 18 | -4 |
| `Process__8cSunHaloR9tViewInfoi` | 15 | 11 | -4 |
| `UpdateMusic__9cSSXAudio` | 16 | 14 | -2 |
| `resolveItemMotion__14cWipeoutMotion` | 10 | 9 | -1 |
| `setupGrid__15cFlexBridgeNode` | 13 | 12 | -1 |
| `ApplyDisplayMode__15cPS2GraphicsManUiUiUiUiUiUiUisssb` | 5 | 5 |  |
| `DrawSpecularPass__13cPS2BezierManPC17tBezierCacheEntryPC12tPatchRecord` | 11 | 11 |  |
| `IsGameEventFunc__FiPQ24luno9cLunoCArg` | 7 | 7 |  |
| `IsGameModeFunc__FiPQ24luno9cLunoCArg` | 7 | 7 |  |
| `IsGamePathFunc__FiPQ24luno9cLunoCArg` | 7 | 7 |  |
| `Lift__9cSSXAudioP6cRider` | 6 | 6 |  |
| `SNDSTRMI_parsedata` | 6 | 6 |  |
| `__13cRailModifierRC12tAddRailDataP15tInstanceRecord` | 18 | 18 |  |
| `__9cMusicSysiii14eSOUNDDEF_MODE` | 4 | 4 |  |
| `buildMeshMat__13cInstanceNodePC15tInstanceRecordiR8t4Matrix` | 54 | 54 |  |
| `doLegIK__6cRiderRQ26cRider8tLegInfoRC5tPosef` | 29 | 29 |  |
| `getpatchesandinstances__12cOverlapListRC9tBoundBox` | 12 | 12 |  |
| `gettyped__12cOverlapListRC9tBoundBox` | 14 | 14 |  |
| `iSNDcalcvol__Fi` | 2 | 2 |  |
| `initMessageCategories__Fv` | 2 | 2 |  |
| `onUpdate__13cOVStateHUD1P` | 4 | 4 |  |
| `preloadUpdate__18cGFTrackStartState` | 3 | 3 |  |
| `renderBigRadio__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefb` | 2 | 2 |  |
| `renderLines__20tActiveAvalancheNode` | 30 | 30 |  |
| `resolveInstanceChain__16cPS2ChunkResolveP15tInstanceRecordP12tModelRec` | 7 | 7 |  |
| `run__Q24luno7cLunoVMRCQ24luno9cLunoFuncRCQ24luno10cLunoTableRCQ24luno8` | 1 | 1 |  |
| `run__Q24luno7cLunoVMRCQ24luno9cLunoFuncRCQ24luno10cLunoTableRQ24luno8c` | 1 | 1 |  |
| `sampleZBuffer__13cPS2LensFxManR10cLightHaloRf` | 10 | 10 |  |
| `setupMenus__15cUITemplate_MAP` | 23 | 23 |  |
| `simStep__13cAirPredictor` | 0 | 0 |  |
| `step__16cRailslideMotion` | 9 | 9 |  |
| `updateHalfPipeCam__21cLookAtChaseAlgorithmRC11cChaseSetupf` | 25 | 25 |  |
| `updateRockSpray__15cDynamicSprayFX` | 8 | 8 |  |
| `update__17cHandplantControlRC13tHandplantCmd` | 9 | 9 |  |
