#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "scripter/ssxscriptengine.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_002368A0", gainFocus__19cGFSectionLoadStatei);
#ifdef SKIP_ASM
void cGFSectionLoadState::gainFocus(int startupFlag)
{
    cBE::setState(0);
    mpGame->getReplay()->reset();
    cBE::getBE()->getInterface(kInt_Newrace);
    if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_WORLDCIRCUIT) {
        cBENewPlayerInterface* player
            = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        for (int i = 0; i < cBENewRaceInterface::newRace.iNumberRiders; i++) {
            player->setIsFirstTimeWC(i, false);
        }
    }
    mSubState = 0;
}
#endif
