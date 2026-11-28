#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "ai/ai.h"
#include "be/be.h"
#include "be/belibrary.h"
#include "be/beintnewrace.h"
#include "be/beintnetwork.h"
#include "network/gamecomm.h"
#include "replay/replay.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/cGFGateState_gainFocus", gainFocus__12cGFGateStatei);
#ifdef SKIP_ASM
// The game (a small-data pointer; see docs/unnamed_symbols.md).
extern cGame* D_004A2C68;

// Sets up the race at the start gate, then counts it down (some game modes skip the countdown).
void cGFGateState::gainFocus(int)
{
    D_004A2C68->getAI()->ComputerActorsActive = false;
    if (cGameComm::instance != 0) {
        cGameComm::instance->gameStartGate();
    }
    cBE::setState(0);
    SSXApp->getBE()->getInterface(kInt_Network);
    if (cBENetworkInterface::networkOpt.bIsNetworkGame) {
        D_004A2C68->resetWorld();
    }
    D_004A2C68->getReplay()->reset();
    D_004A2C68->getReplay()->startRace();
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    eBEGameMode mode = race->getGameMode();
    if (mode == kGAMEMODE_HALFPIPE || mode == kGAMEMODE_FREERIDE || mode == kGAMEMODE_TIMECHALLENGE) {
        gotoNextState();
    } else {
        D_004A2C68->getAI()->setAIState(AIS_Countdown);
        cAudioInterface::bxAudio()->CountdownStart();
        cAudioInterface::bxAudio()->CountdownBeep(3);
        runScript(GetHashValue32("StartlightBegin"));
        D_004A2C68->getUI()->getStateStack()->purgeNormalStates();
    }
}
#endif
