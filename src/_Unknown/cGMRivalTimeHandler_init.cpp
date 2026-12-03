#include "common.h"
#include <string.h>
#include "be/belibrary.h"
#include "be/beintplayer.h"
#include "be/beintnewrace.h"
#include "main/gamemodeman.h"

INCLUDE_ASM("_Unknown/cGMRivalTimeHandler_init", init__19cGMRivalTimeHandler);
#ifdef SKIP_ASM
void cGMRivalTimeHandler::init()
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    D_004A2C70->iHeatNum = 1;
    D_004A2C70->iNumberAI = 1;
    D_004A2C70->iSimAI = 0;
    D_004A2C70->iLocation = -1;
    D_004A2C70->iNextLocation = -1;
    D_004A2C70->iNextHeat = 1;
    D_004A2C70->iRestoreHeat = D_004A2C70->iNextHeat;
    D_004A2C70->uiTimeLimit = 0;
    D_004A2C70->uiPointTarget = 0;
    D_004A2C70->bIsEventDone = false;
    D_004A2C70->Unknown84 = 0;
    D_004A2C70->bIsTimedEvent = false;
    D_004A2C70->bHasPointTarget = false;
    D_004A2C70->Unknown90 = 0;
    D_004A2C70->Unknown94 = 0;
    D_004A2C70->bIsLastHeat = true;
    D_004A2C70->bAreResultsLocked = false;
    unknownSlot5(); // the slot after cleanRiderRanksPoints (the point handler calls that one)
    if (race->getGamePath() == 2) {
        D_004A2C70->iNumberAI = 0;
        int first = players->getHumanRider(false);
        int second = players->getHumanRider(true);
        D_004A2C70->iCharacters[first] = players->getRiderCharID(first);
        D_004A2C70->iCheatCharacters[first] = players->getRiderCheatCharID(first);
        D_004A2C70->iCharacters[second] = players->getRiderCharID(second);
        D_004A2C70->iCheatCharacters[second] = players->getRiderCheatCharID(second);
    } else {
        memset(D_004A2C70->iCharacters, -1, sizeof(D_004A2C70->iCharacters));
        D_004A2C70->iCharacters[players->getHumanRider(false)] = players->getRiderCharID(players->getHumanRider(false));
        D_004A2C70->iCharacters[players->getHumanRider(false) + 1] = race->getRival();
        D_004A2C70->iCheatCharacters[players->getHumanRider(false) + 1] = 0;
    }
}
#endif
