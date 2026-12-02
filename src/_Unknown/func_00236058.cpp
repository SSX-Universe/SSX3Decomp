#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "main/gamemodeman.h"
#include "wscript/wscriptman.h"
#include "be/be.h"
#include "be/beintmission.h"
#include "ai/ai.h"
#include "ai/player.h"
#include "visualfx/transitionman.h"
#include "visualfx/transitions.h"

INCLUDE_ASM("_Unknown/func_00236058", gainFocus__23cGFSessionTeleportStatei);
#ifdef SKIP_ASM
// Fails the running mission, restarts the session and puts the player at its start point behind a white fade.
void cGFSessionTeleportState::gainFocus(int startupFlag)
{
    cGameModeMan* gameMode = SSXApp->GameModeMan;
    cWScriptMan::TheWScriptMan->failActiveLocalMission();
    gameMode->initGameMode(12);
    cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    SSXApp->getGame()->partialRestart();
    SSXApp->getGame()->getAI()->getPlayer(0)->putAtStartpoint(mission->Unknown10, kPATH_START_Session);
    SSXApp->getGame()->getAI()->getPlayer(0)->cleanupAfterPutAt(true);
    cTransitionMan* transitions = SSXApp->getGame()->getTransitionMan(0);
    transitions->StartTransition(eTransitionInitiator_Rider, 0, new cFade_TObj(tARGB(1.0f, 1.0f, 1.0f, 1.0f)), 0.0f,
                                 0.0f, 1.0f, false, 0);
}
#endif
