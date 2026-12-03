#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "main/gamemodeman.h"
#include "main/bxloadindicator.h"
#include "replay/replay.h"
#include "scripter/ssxscriptengine.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/func_002341D0", gainFocus__18cGFEventStartStatei);
#ifdef SKIP_ASM
// Sets up the event: the computer riders' characters, then (startup 2) the start sequence for a restart, or
// (startup 1) the normal one unless the event is a halfpipe.
void cGFEventStartState::gainFocus(int startupFlag)
{
    int i = 0;
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    mpGame->getAI()->setAIState(AIS_PreRace);
    SSXApp->getGame()->getLoadIndicator()->Hide(cBXLoadIndicator::keLoadIndicator_Section);
    cBE::setState(0);
    cGameModeMan* gameMode = SSXApp->GameModeMan;
    mpGame->getReplay()->reset();
    int numAI = gameMode->iNumberAI - gameMode->iSimAI;
    int first = mpGame->getAI()->NumberOfPlayersAllocated;
    race->setNumberAI(numAI);
    race->submit();
    for (; i < numAI; i++) {
        players->setRiderCharID(i + first, gameMode->iCharacters[i + first]);
        players->setRiderCheatCharID(i + first, gameMode->iCheatCharacters[i + first]);
    }
    players->submit();
    switch (startupFlag) {
    case 0:
        break;
    case 2:
        ScriptEngine->ResetNISList(keNISList_Main);
        ScriptEngine->AppendStartSequence(static_cast<eNISStartSituation>(1));
        ScriptEngine->ReadyNISList(keNISList_Main);
        break;
    case 1: {
        bool halfpipe = race->getGameMode() == kGAMEMODE_HALFPIPE;
        if (!halfpipe) {
            ScriptEngine->ResetNISList(keNISList_Main);
            ScriptEngine->AppendStartSequence(static_cast<eNISStartSituation>(0));
            ScriptEngine->ReadyNISList(keNISList_Main);
        }
        break;
    }
    }
    mSubState = 0;
}
#endif
