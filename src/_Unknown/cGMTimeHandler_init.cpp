#include "common.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "be/beintscore.h"
#include "main/gamemodeman.h"
#include <string.h>

INCLUDE_ASM("_Unknown/cGMTimeHandler_init", init__14cGMTimeHandler);
#ifdef SKIP_ASM
void cGMTimeHandler::init()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    D_004A2C70->iHeatNum = 1;
    D_004A2C70->iCurrentGameEvent = race->getGameEvent();
    D_004A2C70->iNumberAI = 0;
    D_004A2C70->iSimAI = 0;
    D_004A2C70->bHasPointTarget = false;
    switch (D_004A2C70->iCurrentGameEvent) {
    case 6:
        D_004A2C70->iLocation = 0xE;
        D_004A2C70->iNextLocation = 0;
        break;
    case 7:
        D_004A2C70->iLocation = 0xF;
        D_004A2C70->iNextLocation = 3;
        break;
    case 8:
        D_004A2C70->iLocation = 0x10;
        D_004A2C70->iNextLocation = 4;
        break;
    }
    int medal = score->getBestMedalOnTrack(0, static_cast<eBELocationID>(D_004A2C70->iLocation),
                                           static_cast<eBEGameEvent>(D_004A2C70->iCurrentGameEvent));
    mCurrentDifficulty = 0;
    if (medal == 1 || medal == 2) {
        mCurrentDifficulty = 2;
    } else if (medal == 3) {
        mCurrentDifficulty = 1;
    }
    uiTimeToBeat = race->getPeakGoal(static_cast<eBEGameEvent>(D_004A2C70->iCurrentGameEvent), mCurrentDifficulty) * 60;
    D_004A2C70->bIsTimedEvent = true;
    D_004A2C70->uiTimeLimit = uiTimeToBeat;
    D_004A2C70->uiPointTarget = uiTimeToBeat;
    D_004A2C70->iNextHeat = 2;
    D_004A2C70->iRestoreHeat = 2;
    unknownSlot5();
    memset(D_004A2C70->iCharacters, -1, sizeof(D_004A2C70->iCharacters));
    int human = player->getHumanRider(false);
    D_004A2C70->iCharacters[human] = player->getRiderCharID(player->getHumanRider(false));
    D_004A2C70->bIsEventDone = false;
    D_004A2C70->Unknown84 = 0;
    D_004A2C70->Unknown90 = 0;
    D_004A2C70->Unknown94 = 0;
    D_004A2C70->bIsLastHeat = false;
    D_004A2C70->bAreResultsLocked = false;
    uiTrackProgress = 0;
}
#endif
