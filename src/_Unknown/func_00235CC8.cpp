#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "main/sectionman.h"
#include "scripter/ssxscriptengine.h"
#include "visualfx/transitionman.h"
#include "camera/camera.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "ai/ai.h"
#include "ai/player.h"
#include "main/gamestate.h"
#include "ai/player.h"
#include "be/beintnewrace.h"

INCLUDE_ASM("_Unknown/func_00235CC8", update__16cGFNextHeatState);
#ifdef SKIP_ASM
// 0: once the last heat's computer riders can go, sets up the next heat's; 1: loads them, then streams in the
// start (the other stream focus); 2: with the transport sequence playing, waits for that area to stream in and
// the transport to finish; 3: next state.
void cGFNextHeatState::update()
{
    WaitTicks++;
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cGame* game = SSXApp->getGame();
    cWorld* world = game->getWorld();
    eStreamFocusID focus =
        static_cast<eStreamFocusID>(static_cast<int>(game->getViewMan()->getView(0)->StreamFocusID == 0));
    switch (CurrentNextHeatState) {
    case 0:
        if (game->getAI()->isReadyToPurgeComputerRiders()) {
            SSXApp->getGame()->getAI()->cleanupAfterRace();
            if (race->getAIRiders_Num() >= 2) {
                SSXApp->getGame()->getAI()->cleanupActors();
            }
            SSXApp->getGame()->getAI()->initAIRiders();
            CurrentNextHeatState = 1;
        }
        break;
    case 1:
        if (game->getAI()->isAILoadedAndReady()) {
            SSXApp->getGame()->getAI()->resolveRace();
            mpGame->getAI()->ComputerRidersActive = true;
            world->enableStreamFocus(focus, true);
            t4Vector pos = SSXApp->getGame()->getAI()->getPlayer(0)->getEventStartPos();
            world->setStreamFocus(focus, pos, 45000.0f);
            CurrentNextHeatState = 2;
        } else {
            SSXApp->getGame()->getAI()->loadRiders();
        }
        break;
    case 2:
        if (PlayTransport) {
            t4Vector pos;
            float radius;
            world->m_pWorldCache->m_WorldView.getTestFocus(focus, pos, radius);
            if (radius < 20000.0f) {
                break;
            }
            if (WaitTicks < 120) {
                break;
            }
            if (ScriptEngine->GetNISListState(static_cast<eNISList>(0)) == 1) {
                break;
            }
            cTransitionMan* transitions = SSXApp->getGame()->getTransitionMan(0);
            if (ScriptEngine->IsActiveNISInTransition()) {
                break;
            }
            if (transitions->unknownSlot8() || transitions->IsTransitionActive()) {
                break;
            }
            ScriptEngine->EndTransportSequence();
        }
        CurrentNextHeatState = 3;
        break;
    case 3:
        gotoNextState();
        break;
    }
}
#endif
