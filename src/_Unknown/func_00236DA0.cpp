#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "scripter/ssxscriptengine.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "fe/ovstates.h"

INCLUDE_ASM("_Unknown/func_00236DA0", gainFocus__17cGFPostEventStatei);
#ifdef SKIP_ASM
void cGFPostEventState::gainFocus(int startupFlag)
{
    cBE::getBE()->getInterface(kInt_Newrace);
    if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_WORLDCIRCUIT) {
        cBENewPlayerInterface* player
            = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        for (int i = 0; i < cBENewRaceInterface::newRace.iNumberRiders; i++) {
            player->setIsFirstTimeWC(i, false);
        }
    }
    ScriptEngine->ResetNISList(keNISList_Main);
    mOverlayDone = false;
    cOVStateManager::gotoOverlay(kGFSM_PostEvent);
}
#endif
