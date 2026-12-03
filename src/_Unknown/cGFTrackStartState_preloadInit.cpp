#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "main/sectionman.h"
#include "replay/replay.h"
#include "scripter/ssxscriptengine.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "ai/ai.h"
#include "ai/player.h"

INCLUDE_ASM("_Unknown/cGFTrackStartState_preloadInit", preloadInit__18cGFTrackStartState);
#ifdef SKIP_ASM
// Starts loading the track's scripts and readies the computer riders to be purged. On the world circuit, the
// first visit to one of the three big challenge peaks (locations 14-16) plays the first-time video instead of a
// start sequence.
void cGFTrackStartState::preloadInit()
{
    mPreLoadTicks = 0;
    mpGame->getReplay()->reset();
    ScriptEngine->ResetNISList(keNISList_Main);
    ScriptEngine->PurgeTrack();
    ScriptEngine->AsyncLoadTrack();
    cBE::getBE()->getInterface(kInt_Newrace);
    mPlayFirstTimeBCVideo = false;
    char path = cBENewRaceInterface::newRace.cGamePath;
    mpGame->getAI()->prepareToPurgeComputerRiders();
    mpGame->getAI()->prepareToPurgeComputerActors();
    if (path == kGAMEPATH_WORLDCIRCUIT) {
        eBELocationID location = SSXApp->getGame()->getSectionMan()->mBELocationID;
        if (static_cast<unsigned int>(location - 14) < 3) {
            cBENewPlayerInterface* players =
                static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
            if (players->isFirstTimeOnTrack(mpGame->getAI()->getPlayer(0)->getAIIndex(), location)) {
                cSSXAudio* audio = cAudioInterface::bxAudio();
                audio->Unknown5790 = 0;
                audio->Unknown578C = 1;
                audio->Unknown6254 = 1;
                mPlayFirstTimeBCVideo = true;
            }
        }
    } else {
        ScriptEngine->AppendStartSequence(static_cast<eNISStartSituation>(0));
    }
    mPreLoadState = 0;
}
#endif
