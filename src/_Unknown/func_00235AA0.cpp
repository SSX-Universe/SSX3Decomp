#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "main/gamemodeman.h"
#include "main/bxloadindicator.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "ai/ai.h"
#include "wscript/wscriptman.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("_Unknown/func_00235AA0", gainFocus__16cGFNextHeatStatei);
#ifdef SKIP_ASM
// Restarts the heat. Modes with no next heat (game modes 5 and 6, or any game path but the first) go straight to
// state 3; otherwise the AI riders of the next heat are set up and its start sequence is queued.
void cGFNextHeatState::gainFocus(int startupFlag)
{
    cBE::setState(0);
    cWScriptMan::TheWScriptMan->failActiveLocalMission();
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cGameModeMan* modes = SSXApp->getGameManager();
    modes->restartHeat();
    SSXApp->getGame()->partialRestart();
    if (race->getGameMode() == 5 || race->getGameMode() == 6 || race->getGamePath() != 0) {
        CurrentNextHeatState = 3;
        return;
    }
    int numAI = modes->iNumberAI - modes->iSimAI;
    int numPlayers = mpGame->getAI()->getNumPlayers();
    race->setNumberAI(numAI);
    race->submit();
    for (int i = 0; i < numAI; i++) {
        players->setRiderCharID(i + numPlayers, modes->iCharacters[i + numPlayers]);
        players->setRiderCheatCharID(i + numPlayers, modes->iCheatCharacters[i + numPlayers]);
    }
    players->submit();
    SSXApp->getGame()->getAI()->prepareToPurgeComputerRiders();
    if (numAI >= 2) {
        SSXApp->getGame()->getAI()->prepareToPurgeComputerActors();
    }
    PlayTransport = false;
    if (race->getGameMode() == 0) {
        PlayTransport = true;
        ScriptEngine->PlayTransportSequence(true, false);
    }
    ScriptEngine->ResetNISList(static_cast<eNISList>(0));
    ScriptEngine->AppendStartSequence(static_cast<eNISStartSituation>(modes->bIsLastHeat ? 3 : 2));
    ScriptEngine->ReadyNISList(static_cast<eNISList>(0));
    SSXApp->getGame()->getLoadIndicator()->Show(cBXLoadIndicator::keLoadIndicator_NextHeat);
    WaitTicks = 0;
    CurrentNextHeatState = 0;
}
#endif
