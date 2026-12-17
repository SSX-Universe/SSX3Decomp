// Out-of-line copies of the inlines in game.h, memcard.h, gamemodeman.h, input.h, gameobjnodes.h, streampause.h,
// gamecomm.h (see docs/decomp_workflow.md, "Inline copies"). In retail they follow inline/gamestate_243C80.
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
#include "main/sectionman.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "render/graphicsman.h"
#include "eamath.h"
#include "camera/cameracontroller.h"
#include "scripter/ssxscriptengine.h"
#include "synctask.h"
#include "visualfx/renderstateman.h"
#include "visualfx/lensfx.h"
#include "visualfx/fogparticleman.h"
#include "camera/trigger/cameratriggerman.h"
#include "world/streamman.h"
#include "intersect/bxnash.h"
#include "sound/icepick/worldsound.h"
#include "util/surfprop.h"
#include "object/skybox.h"
#include "bx/bigfile.h"
#include "bx/bxstring.h"
#include "be/belibrary.h"
#include "be/beintnewrace.h"
#include "main/loadscreens.h"
#include "bx/memman.h"
#include "main/ssxapp.h"
#include "ai/rider.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "object/objnode.h"
#include "ai/ai.h"
#include "ai/focusbox.h"
#include "main/gamestate.h"
#include "world/wscriptcache.h"
#include "wscript/wscriptman.h"
#include "camera/camera.h"
#include "util/menu.h"
#include "replay/replay.h"
#include "replay/playbackman.h"
#include "visualfx/avalanche.h"
#include "fe/felocale.h"
#include "fe/ovstates.h"
#include "main/bxloadindicator.h"
#include "ui/uiengine.h"
#include "ui/uistate.h"
#include "ui/uistatestack.h"
#include "bx/hashname.h"
#include "argb.h"
#include "render/bezierman.h"
#include "sound/icepick/worldtriggermanager.h"
#include "render/depthfog.h"
#include "render/screentint.h"
#include "visualfx/lightglow.h"
#include "object/railmannode.h"
#include "object/particlenode.h"
#include "object/crowdman3d.h"
#include "movie/movieplayer.h"
#include "be/beintplayer.h"
#include "be/be.h"
#include "be/beintnetwork.h"
#include "object/flagnode.h"
#include "visualfx/snowfall.h"
#include "replay/frameptr.h"
#include "ai/player.h"
#include "main/crowdman2d.h"
#include "render/irradiance.h"
#include "bx/appman.h"
#include "path/pathsys.h"
#include "fe/feasyncfile.h"
#include "main/inputsync.h"
#include "visualfx/cutscenetransitionman.h"
#include "visualfx/fxloader.h"
#include "visualfx/worldlightman.h"
#include "main/occlude.h"
#include "render/font.h"
#include "network/commsystem.h"
#include "netconn.h"
#include "input/padcache.h"
#include "ui/uiinput.h"
#include "visualfx/transitionman.h"
#include "visualfx/splashfx.h"
#include "fe/feinput.h"
#include "fe/fesound.h"
#include "fe/ovstatehud.h"
#include "be/beintbolt.h"
#include "be/beintsavefile.h"
#include "thread.h"
#include "filesys.h"
#include "shape.h"
#include "main/gamemode.h"
#include "bx/bxutil.h"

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

INCLUDE_ASM("inline/game_244240", updateDebug__5cGame);
#ifdef SKIP_ASM
// Updates the debug tools in the PSP debug build; empty in retail.
void cGame::updateDebug() {}
#endif

INCLUDE_ASM("inline/game_244240", updateStreamLoading__5cGame);
#ifdef SKIP_ASM
// Streams the world in, holding the game state while the streamer is behind; true while streaming has the
// bandwidth limited.
bool cGame::updateStreamLoading()
{
    if (!ViewMan->isStreamReady() || !SectionMan->isStreamReady()) {
        World->limitBandWidth(false);
        World->update();
        ViewMan->updateAll();
        if (!SectionMan->isStreamReady()) {
            updateState();
            SectionMan->update();
        }
        if (!IsStreamPaused && !ViewMan->isStreamReady()) {
            m_bFlushStreamer = true;
        }
        IsStreamPaused = true;
        if (m_bFlushStreamer) {
            cGraphicsMan::TheGraphicsMan->FlushRenderer();
            ViewMan->updateStreamFocus();
            World->flushInActivePages();
            m_bFlushStreamer = false;
        }
        return false;
    }
    World->limitBandWidth(true);
    IsStreamPaused = false;
    m_bFlushStreamer = false;
    World->update();
    SectionMan->update();
    return true;
}
#endif

INCLUDE_ASM("inline/game_244240", updateUI__5cGame);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in main/game.cpp.
// The overlays, mission menu commands, debug menu and pause menu; false when one of them takes the frame.
bool cGame::updateUI()
{
    cOVStateManager::update();
    if (!MenuSys->isActive()) {
        cWScriptMan* scriptMan = WScriptMan;
        if (scriptMan->MissionMenuQueue.Current != scriptMan->MissionMenuQueue.Next) {
            tMissionMenuQueueEntry* entry = scriptMan->MissionMenuQueue.getEntry();
            if (entry->Cmd == 8) {
                cOVStateManager::triggerOverlay(kOVSTATE_BIGCHALLENGE_START);
                cPauseState::push(kPauseState_Mission);
                cAudioInterface::bxAudio()->PlayIconSound(keIcon_Mission, 0, 1.0f);
                return false;
            }
            if (entry->Cmd == 9) {
                WScriptMan->doMissionCmd(entry->MissionId, 5, entry->Being);
                if (!UI->mStateStack.findState(GetHashValue32("90bc_fail"))) {
                    cOVStateManager::triggerOverlay(kOVSTATE_BIGCHALLENGE_FAIL);
                    cPauseState::push(kPauseState_Mission);
                    UI->update();
                } else {
                    cWScriptMan::TheWScriptMan->MissionMenuQueue.getNextEntry();
                }
                return false;
            }
        }
    }
    if (~gNetworkErrorMessage) {
        cOVStateManager::triggerOverlay(kOVSTATE_MESSAGECENTER);
        cPauseState::push(kPauseState_NetworkError);
        gNetworkErrorMessage = 0xFFFFFFFF;
        cAudioInterface::bxAudio()->StopRiderSounds();
        return false;
    }
    if (MenuSys->isActive()) {
        UI->update();
        MenuSys->input();
        return false;
    }
    if (activatePauseMenu(false) && !Replay->isPlayback() && !PlaybackMan->isPreview()
        && cOVStateManager::allowPauseMenu()) {
        PadCache->clearAllVibrations();
        cOVStateManager::openPauseMenu();
        cPauseState::push(kPauseState_Menu);
        UI->mpInput->setPadNum(PauseOwner);
        cAudioInterface::bxAudio()->PauseAudio();
        cAudioInterface::bxAudio()->PlayPauseSound();
        return false;
    }
    bool wasPaused = cPauseState::isPaused(1);
    UI->update();
    if (cOVStateManager::pauseOverlayActive()) {
        return false;
    }
    PlaybackMan->update();
    if (MenuSys->isActive()) {
        return false;
    }
    if (wasPaused && !cPauseState::isPaused(1)) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("inline/game_244240", updateAI__5cGame);
#ifdef SKIP_ASM
// One game tick: the game state, the replay and the scripts, then (unless the AI is paused) the object buckets,
// the AI, the world scripts, the crowds and the particles, then the views and the world sounds around each camera.
void cGame::updateAI()
{
    if (InputSync == 0 || InputSync->aiinputready()) {
        if (mCurrentStateID == 3) {
            updateState();
            TheBucketMan.mergeBucket(1);
        } else {
            updateState();
        }
        if (!cPauseState::isPaused(1)) {
            Replay->update();
        }
        if (!Replay->isPauseAI() && !cPauseState::isPaused(8)) {
            ScriptEngine->Update();
        }
    }
    bool paused = cPauseState::isPaused(1) || Replay->isPauseAI();
    if (!paused) {
        if ((InputSync != 0 && !InputSync->aiupdate()) || PlaybackMan->isPauseAI()) {
            paused = true;
        }
    }
    if (!paused) {
        if (cPauseState::isActive(2)) {
            TheBucketMan.updateBucket(1);
        }
        TheBucketMan.updateBucket(5);
        TheBucketMan.updateBucket(6);
        if (cPauseState::isActive(2)) {
            TheBucketMan.applyBucket(1);
        }
        AI->update();
        if (cPauseState::isActive(0x10)) {
            TheBucketMan.updateBucket(2);
        }
        if (cPauseState::isActive(4)) {
            TheBucketMan.updateBucket(3);
        }
        WScriptMan->update();
        Unknown38->update();
        Unknown3C->update();
        MultiParticleMan->update();
        TheBucketMan.mergeBucket(1);
    } else {
        TheBucketMan.updateBucket(5);
        if (cPauseState::isActive(4)) {
            TheBucketMan.updateBucket(3);
        }
    }
    TheBucketMan.updateBucket(4);
    // Not in the PSP build: the views stay put while an input replay plays back.
    if (!(Replay->isPlayback() && Replay->isPlaybackInput())) {
        ViewMan->updateAll();
    }
    mUpdateTick++;
    for (unsigned int i = 0; i < ViewMan->getNumView(); i++) {
        WorldSound->TriggerWorldAudio(ViewMan->getView(i)->getPosition(), i);
    }
}
#endif

INCLUDE_ASM("inline/game_244240", preUpdateOnline__5cGame);
#ifdef SKIP_ASM
void cGame::preUpdateOnline()
{
    if (cGameComm::mGameComm) {
        cGameComm::mGameComm->update();
    }
}
#endif

INCLUDE_ASM("inline/game_244240", idleNetConn__Fv);
#ifdef SKIP_ASM

// Idles the network connection while a comm system exists.
void idleNetConn()
{
    if (cCommSystem::mCommSystem) {
        NetConnIdle();
    }
}
#endif

INCLUDE_ASM("inline/game_244240", updateScreenFade__5cGame);
#ifdef SKIP_ASM
// Runs the fade; while a module is loading the fade may end, and the game isn't ready yet.
bool cGame::updateScreenFade()
{
    cFadeScreen::update();
    if (SSXApp->isLoading()) {
        IsEnding = true; // cFadeScreen::allowFade in the PSP build
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("inline/game_244240", updateVibration__5cGame);
#ifdef SKIP_ASM
// Lets every rider update its pad rumble (cRider::vibrationUpdate; the human player's rider does the work).
void cGame::updateVibration()
{
    int i = 0;
    if (0 < AI->NumberOfRidersAllocated) {
        do {
            AI->Riders[i++]->vibrationUpdate();
        } while (i < AI->NumberOfRidersAllocated);
    }
}
#endif
