#include "common.h"
#include <string.h>
#include "be/be.h"
#include "be/belibrary.h"
#include "be/beintplayer.h"
#include "be/beintnewrace.h"
#include "be/beintscore.h"
#include "main/gamemodeman.h"

INCLUDE_ASM("_Unknown/cGMPointHandler_init", init__15cGMPointHandler);

#ifdef SKIP_ASM
void cGMPointHandler::init()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    D_004A2C70->iHeatNum = 1;
    D_004A2C70->iCurrentGameEvent = race->getGameEvent();
    D_004A2C70->iNumberAI = 0;
    D_004A2C70->iSimAI = 0;
    switch (D_004A2C70->iCurrentGameEvent) {
    case 9:
        D_004A2C70->iLocation = 14;
        D_004A2C70->iNextLocation = 5;
        break;
    case 10:
        D_004A2C70->iLocation = 15;
        D_004A2C70->iNextLocation = 6;
        break;
    case 11:
        D_004A2C70->iLocation = 16;
        D_004A2C70->iNextLocation = 4;
        break;
    }
    unsigned int medal = score->getBestMedalOnTrack(0, static_cast<eBELocationID>(D_004A2C70->iLocation),
                                                    static_cast<eBEGameEvent>(D_004A2C70->iCurrentGameEvent));
    mCurrentDifficulty = 0;
    if (medal < 3) {
        mCurrentDifficulty = 2;
    } else if (medal == 3) {
        mCurrentDifficulty = 1;
    }
    uiScoreToBeat =
        race->getPeakGoal(static_cast<eBEGameEvent>(D_004A2C70->iCurrentGameEvent), mCurrentDifficulty) * 100;
    D_004A2C70->uiPointTarget = uiScoreToBeat;
    D_004A2C70->uiTimeLimit =
        race->getPeakTimeLimit(static_cast<eBEGameEvent>(D_004A2C70->iCurrentGameEvent), mCurrentDifficulty) * 60;
    D_004A2C70->iNextHeat = 2;
    D_004A2C70->iRestoreHeat = D_004A2C70->iNextHeat;
    cleanRiderRanksPoints();
    memset(D_004A2C70->iCharacters, -1, sizeof(D_004A2C70->iCharacters));
    D_004A2C70->iCharacters[players->getHumanRider(false)] = players->getRiderCharID(players->getHumanRider(false));
    D_004A2C70->bIsEventDone = false;
    D_004A2C70->Unknown84 = 0;
    D_004A2C70->bIsTimedEvent = true;
    D_004A2C70->bHasPointTarget = true;
    D_004A2C70->Unknown90 = 0;
    D_004A2C70->Unknown94 = 0;
    D_004A2C70->bIsLastHeat = false;
    D_004A2C70->bAreResultsLocked = false;
    uiTrackProgress = 0;
}
#endif
