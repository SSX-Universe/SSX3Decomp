#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "replay/replay.h"
#include "scripter/ssxscriptengine.h"
#include "wscript/wscriptman.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintaggression.h"
#include "camera/camera.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/func_00234750", loseFocus__18cGFEventStartState);
#ifdef SKIP_ASM
// Starts the event proper: the AI riders (races) or freeride, how riders are ranked, the missions, and the
// aggression regression on the world circuit; in one view the other stream focus is switched off.
void cGFEventStartState::loseFocus()
{
    ScriptEngine->ResetNISList(keNISList_AuxTransition);
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    eBEGameMode mode = race->getGameMode();
    if (mode == kGAMEMODE_RACE) {
        mpGame->getAI()->initAIRiders();
        mpGame->getAI()->resolveRace();
    } else {
        mpGame->getAI()->initFreeride();
        mpGame->getReplay()->startRace();
    }
    if (mode != kGAMEMODE_HALFPIPE) {
        mpGame->getAI()->restart(AIS_PreRace);
        mpGame->getAI()->ComputerRidersActive = true;
    }
    mpGame->getAI()->setRaceRankType(AI_RR_None);
    if (mode == kGAMEMODE_FREERIDE || mode == kGAMEMODE_RACE) {
        mpGame->getAI()->setRaceRankType(AI_RR_DistToFinish);
    } else if (mode != kGAMEMODE_HALFPIPE) {
        mpGame->getAI()->setRaceRankType(AI_RR_TotalPoints);
    }
    cWScriptMan::TheWScriptMan->purgeMissions();
    cWScriptMan::TheWScriptMan->setupMissions();
    mpGame->getAI()->ComputerActorsActive = false;
    mpGame->getAI()->setAIState(AIS_PreRace);
    cBE::setState(1);
    mpGame->getAI()->updateAnimation();
    if (cBENewRaceInterface::newRace.cGamePath != kGAMEPATH_WORLDCIRCUIT) {
        cBEAggressionInterface::getThis()->regressAggression();
    }
    mHasTransitionNIS = false;
    cGameViewMan* views = SSXApp->getGame()->getViewMan();
    if (views->getNumView() == 1) {
        SSXApp->getGame()->getWorld()->enableStreamFocus(
            static_cast<eStreamFocusID>(static_cast<int>(views->getView(0)->StreamFocusID == 0)), false);
    }
}
#endif
