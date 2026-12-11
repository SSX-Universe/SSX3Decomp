// Out-of-line copies of the inlines in game.h, memcard.h, gamemodeman.h, input.h, gameobjnodes.h, streampause.h,
// gamecomm.h (see docs/decomp_workflow.md, "Inline copies"). In retail they follow _Unknown/func_00244238.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "game.h"
#pragma implementation "memcard.h"
#pragma implementation "gamemodeman.h"
#pragma implementation "input.h"
#pragma implementation "gameobjnodes.h"
#pragma implementation "streampause.h"
#pragma implementation "gamecomm.h"
#endif
#include "util/bxustr.h"
#include "main/game.h"
#include "main/memcard.h"
#include "main/gamemodeman.h"
#include "input/input.h"
#include "main/gameobjnodes.h"
#include "main/streampause.h"
#include "network/gamecomm.h"

INCLUDE_ASM("inline/game_244240", set__11cPauseState11tPauseState);

INCLUDE_ASM("inline/game_244240", getCurrentState__5cGame);

INCLUDE_ASM("inline/game_244240", getPreviousState__5cGame);

INCLUDE_ASM("inline/game_244240", getCurrentStateInstance__5cGame);

INCLUDE_ASM("inline/game_244240", getNash__5cGame);

INCLUDE_ASM("inline/game_244240", getWorld__5cGame);

INCLUDE_ASM("inline/game_244240", getDebugFont__5cGame);

INCLUDE_ASM("inline/game_244240", getMenuSys__5cGame);

INCLUDE_ASM("inline/game_244240", getAI__5cGame);

INCLUDE_ASM("inline/game_244240", getUI__5cGame);

INCLUDE_ASM("inline/game_244240", getReplay__5cGame);

INCLUDE_ASM("inline/game_244240", getFXLoader__5cGame);

INCLUDE_ASM("inline/game_244240", getSurfPropCache__5cGame);

INCLUDE_ASM("inline/game_244240", getWorldSound__5cGame);

INCLUDE_ASM("inline/game_244240", getAIVisualEffectsObjNode__5cGame);

INCLUDE_ASM("inline/game_244240", getVisualEffectsObjNode__5cGame);

INCLUDE_ASM("inline/game_244240", getCutSceneTransitionman__5cGame);

INCLUDE_ASM("inline/game_244240", getFlagManager__5cGame);

INCLUDE_ASM("inline/game_244240", getSnowFall__5cGame);

INCLUDE_ASM("inline/game_244240", getPlaybackMan__5cGame);

INCLUDE_ASM("inline/game_244240", getSectionMan__5cGame);

INCLUDE_ASM("inline/game_244240", getInputSync__5cGame);

INCLUDE_ASM("inline/game_244240", getSkyBox__5cGame);

INCLUDE_ASM("inline/game_244240", getCrowdMan2d__C5cGame);

INCLUDE_ASM("inline/game_244240", getCrowdMan3d__C5cGame);

INCLUDE_ASM("inline/game_244240", getMultiParticleMan__C5cGame);

INCLUDE_ASM("inline/game_244240", getInstanceMan__C5cGame);

INCLUDE_ASM("inline/game_244240", getOcclusionMan__C5cGame);

INCLUDE_ASM("inline/game_244240", getWorldLightMan__C5cGame);

INCLUDE_ASM("inline/game_244240", getLoadIndicator__C5cGame);

INCLUDE_ASM("inline/game_244240", getControllerUnplugged__5cGame);

INCLUDE_ASM("inline/game_244240", getViewMan__5cGame);

INCLUDE_ASM("inline/game_244240", getGameView__5cGameUi);

INCLUDE_ASM("inline/game_244240", getNumGameView__5cGame);

INCLUDE_ASM("inline/game_244240", getCurrentRenderView__5cGame);

INCLUDE_ASM("inline/game_244240", getCurrentRenderViewNum__5cGame);

INCLUDE_ASM("inline/game_244240", _$_19cGenericStreamPause);

INCLUDE_ASM("inline/game_244240", StreamFocusRender__19cGenericStreamPauseb);

INCLUDE_ASM("inline/game_244240", Flush__19cGenericStreamPause);

INCLUDE_ASM("inline/game_244240", setPad__6cInputP9cInputPad);

INCLUDE_ASM("inline/game_244240", setMap__6cInputP9cInputMap);

INCLUDE_ASM("inline/game_244240", _$_21cVisualEffectsObjNode);

INCLUDE_ASM("inline/game_244240", update__21cVisualEffectsObjNode);

INCLUDE_ASM("inline/game_244240", render__21cVisualEffectsObjNode);

INCLUDE_ASM("inline/game_244240", __16cGameModeHandler);

INCLUDE_ASM("inline/game_244240", _$_16cGameModeHandler);

INCLUDE_ASM("inline/game_244240", setManager__16cGameModeHandlerP12cGameModeMan);

INCLUDE_ASM("inline/game_244240", init__16cGameModeHandler);

INCLUDE_ASM("inline/game_244240", riderCheckpointHit__16cGameModeHandlerii);

INCLUDE_ASM("inline/game_244240", riderGateHit__16cGameModeHandlerii);

INCLUDE_ASM("inline/game_244240", raceFinish__16cGameModeHandleri);

INCLUDE_ASM("inline/game_244240", getHeatScore__16cGameModeHandlerii);

INCLUDE_ASM("inline/game_244240", writeToReplayFrame__16cGameModeHandlerP15cReplayFramePtr);

INCLUDE_ASM("inline/game_244240", readFromReplayFrame__16cGameModeHandlerP15cReplayFramePtr);

INCLUDE_ASM("inline/game_244240", _$_19cGMFreestyleHandler);

INCLUDE_ASM("inline/game_244240", _$_14cGMRaceHandler);

INCLUDE_ASM("inline/game_244240", _$_16cGMMPRaceHandler);

INCLUDE_ASM("inline/game_244240", _$_17cGMMPSlopeHandler);

INCLUDE_ASM("inline/game_244240", writeToReplayFrame__17cGMMPSlopeHandlerP15cReplayFramePtr);

INCLUDE_ASM("inline/game_244240", readFromReplayFrame__17cGMMPSlopeHandlerP15cReplayFramePtr);

INCLUDE_ASM("inline/game_244240", _$_18cGMFreerideHandler);

INCLUDE_ASM("inline/game_244240", _$_14cGMTimeHandler);

INCLUDE_ASM("inline/game_244240", _$_19cGMRivalTimeHandler);

INCLUDE_ASM("inline/game_244240", _$_20cGMRivalPointHandler);

INCLUDE_ASM("inline/game_244240", _$_15cGMPointHandler);

INCLUDE_ASM("inline/game_244240", _$_15cGMDebugHandler);

INCLUDE_ASM("inline/game_244240", getMemCard__C17cMCOverlayManager);

INCLUDE_ASM("inline/game_244240", GetState__17cMCOverlayManager);

INCLUDE_ASM("inline/game_244240", isInSaveOperation__17cMCOverlayManager);

INCLUDE_ASM("inline/game_244240", isInDeleteOperation__17cMCOverlayManager);

INCLUDE_ASM("inline/game_244240", isInLoadOperation__17cMCOverlayManager);

INCLUDE_ASM("inline/game_244240", isCardStatusErrorUnacknowledged__17cMCOverlayManager);

INCLUDE_ASM("inline/game_244240", isCardStatusError__17cMCOverlayManager);

INCLUDE_ASM("inline/game_244240", getCardStatus__17cMCOverlayManager);

INCLUDE_ASM("inline/game_244240", forceCardStatusAck__17cMCOverlayManager);

INCLUDE_ASM("inline/game_244240", getLastDeviceIndex__17cMCOverlayManager);

INCLUDE_ASM("inline/game_244240", setNewFileName__17cMCOverlayManagerPCUs);

INCLUDE_ASM("inline/game_244240", setNewFileName__17cMCOverlayManagerPCc);

INCLUDE_ASM("inline/game_244240", getNewFileName__17cMCOverlayManager);

INCLUDE_ASM("inline/game_244240", PollForFullCard__17cMCOverlayManagerb);

INCLUDE_ASM("inline/game_244240", PollForUnformatted__17cMCOverlayManagerb);

INCLUDE_ASM("inline/game_244240", PollForNoCard__17cMCOverlayManagerb);

INCLUDE_ASM("inline/game_244240", ShowCardChangeNotify__17cMCOverlayManagerb);

INCLUDE_ASM("inline/game_244240", RetryToInit__17cMCOverlayManagerb);

INCLUDE_ASM("inline/game_244240", CallbackMemcard__17cMCOverlayManager);

INCLUDE_ASM("inline/game_244240", CallbackFalse__17cMCOverlayManager);

INCLUDE_ASM("inline/game_244240", CallbackTrue__17cMCOverlayManager);

INCLUDE_ASM("inline/game_244240", Callbackpdate__17cMCOverlayManageri);

INCLUDE_ASM("inline/game_244240", stopSyncInput__9cGameComm);

INCLUDE_ASM("inline/game_244240", updateStreamFocus__5cGame);

INCLUDE_ASM("inline/game_244240", _$_23cAIVisualEffectsObjNode);

INCLUDE_ASM("inline/game_244240", update__23cAIVisualEffectsObjNode);

INCLUDE_ASM("inline/game_244240", render__23cAIVisualEffectsObjNode);

INCLUDE_ASM("inline/game_244240", _$_16cSSXStatsObjNode);

INCLUDE_ASM("inline/game_244240", update__16cSSXStatsObjNode);

INCLUDE_ASM("inline/game_244240", render__16cSSXStatsObjNode);
