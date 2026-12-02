#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "scripter/ssxscriptengine.h"
#include "ai/ai.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "replay/replay.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"

INCLUDE_ASM("_Unknown/func_00234E20", gainFocus__14cGFRidingStatei);
#ifdef SKIP_ASM
void cGFRidingState::gainFocus(int startupFlag)
{
    mpGame->getAI()->setAIState(AIS_Race);
    if (static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGameMode()
        != kGAMEMODE_HALFPIPE) {
        mpGame->getAI()->ComputerRidersActive = true;
        mpGame->getAI()->ComputerActorsActive = false;
    }
    cBE::setState(1);
    tReplayState state = mpGame->getReplay()->State;
    bool playingBack = state != kGameRecording && state < kPreRace;
    if (!playingBack) {
        mpGame->getUI()->getStateStack()->purgeNormalStates();
    }
}
#endif
