#include "common.h"
#include "main/game.h"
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
#include "_Unknown/cSurfPropCache.h"
#include "object/skybox.h"
#include "bx/bigfile.h"
#include "bx/bxstring.h"
#include "be/belibrary.h"
#include "be/beintnewrace.h"
#include "main/loadscreens.h"
#include "network/gamecomm.h"
#include "bx/memman.h"
#include "main/ssxapp.h"
#include "main/gamemodeman.h"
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
#include "main/streampause.h"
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
#include "input/input.h"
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
#include "main/gameobjnodes.h"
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

INCLUDE_ASM("_Unknown/cGame_244A40", updateStreamLoading__5cGame);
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

INCLUDE_ASM("_Unknown/cGame_244A40", updateUI__5cGame);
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
                cOVStateManager::triggerOverlay(static_cast<tOVStateEnum>(0x1D));
                cPauseState::push(kPauseState_Mission);
                cAudioInterface::bxAudio()->PlayIconSound(static_cast<eIconType>(4), 0, 1.0f);
                return false;
            }
            if (entry->Cmd == 9) {
                WScriptMan->doMissionCmd(entry->MissionId, 5, entry->Being);
                if (!UI->mStateStack.findState(GetHashValue32("90bc_fail"))) {
                    cOVStateManager::triggerOverlay(static_cast<tOVStateEnum>(0x1E));
                    cPauseState::push(kPauseState_Mission);
                    UI->update();
                } else {
                    cWScriptMan::TheWScriptMan->MissionMenuQueue.getNextEntry();
                }
                return false;
            }
        }
    }
    if (~D_004A20CC) {
        cOVStateManager::triggerOverlay(static_cast<tOVStateEnum>(0x22));
        cPauseState::push(kPauseState_NetworkError);
        D_004A20CC = 0xFFFFFFFF;
        cAudioInterface::bxAudio()->func_0029ED18();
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
        cOVStateManager::func_0020CA10();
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

INCLUDE_ASM("_Unknown/cGame_244A40", updateAI__5cGame);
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
        Unknown38->func_002294C8();
        Unknown3C->func_003440C8();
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
    bool inputPlayback = Replay->isPlayback() && Replay->State == kPlaybackInput;
    if (!inputPlayback) {
        ViewMan->updateAll();
    }
    mUpdateTick++;
    for (unsigned int i = 0; i < ViewMan->getNumView(); i++) {
        WorldSound->TriggerWorldAudio(ViewMan->getView(i)->getPosition(), i);
    }
}
#endif

INCLUDE_ASM("_Unknown/cGame_244A40", preUpdateOnline__5cGame);
#ifdef SKIP_ASM
void cGame::preUpdateOnline()
{
    if (cGameComm::mGameComm) {
        cGameComm::mGameComm->update();
    }
}
#endif
