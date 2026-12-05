#include "common.h"
#include "main/game.h"
#include "main/inputsync.h"
#include "main/crowdman2d.h"
#include "object/crowdman3d.h"
#include "object/objnode.h"
#include "object/particlenode.h"
#include "ai/ai.h"
#include "camera/camera.h"
#include "replay/replay.h"
#include "replay/playbackman.h"
#include "scripter/ssxscriptengine.h"
#include "sound/icepick/worldsound.h"
#include "wscript/wscriptman.h"

INCLUDE_ASM("_Unknown/func_00244E60", updateAI__5cGame);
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
