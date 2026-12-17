#include "common.h"
#include "be/beintscore.h"
#include "be/be.h"
#include "string.h"
#include "main/gamemodeman.h"
#include "main/gamemode.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "ai/ai.h"
#include "ai/player.h"
#include "ai/rider.h"
#include "ai/ridermetrix.h"
#include "be/beintnewrace.h"
#include "be/beintnetwork.h"
#include "replay/frameptr.h"
#include <string.h>
#include "be/belibrary.h"
#include "be/beintplayer.h"

INCLUDE_ASM("main/gamemodehandler", purge__16cGameModeHandler);
#ifdef SKIP_ASM
// Resets the game mode manager's event state.
void cGameModeHandler::purge()
{
    cGameModeMan* manager = cGameModeHandler::pManager;
    manager->Unknown84 = 1;
    manager->iCurrModeHandler = -1;
    manager->iLocation = -1;
    manager->iNextLocation = -1;
    manager->iCurrentGameEvent = -1;
    manager->bIsLastHeat = false;
    manager->iHeatNum = 0;
    manager->iNextHeat = 0;
    manager->iRestoreHeat = 0;
    manager->iNumberAI = 0;
    manager->iSimAI = 0;
    manager->uiTimeLimit = 0;
    manager->uiPointTarget = 0;
    manager->bIsEventDone = false;
    manager->bIsTimedEvent = false;
    manager->bHasPointTarget = false;
    manager->Unknown90 = 0;
    manager->Unknown94 = 0;
    memset(manager->iCharacters, 0, sizeof(manager->iCharacters));
    memset(cGameModeHandler::pManager->iCheatCharacters, 0, sizeof(cGameModeHandler::pManager->iCheatCharacters));
    cleanRiderRanksTime();
}
#endif

INCLUDE_ASM("main/gamemodehandler", cleanRiderRanksPoints__16cGameModeHandler);
#ifdef SKIP_ASM
void cGameModeHandler::cleanRiderRanksPoints()
{
    memset(cGameModeMan::iRanking, 9, sizeof(cGameModeMan::iRanking));
    memset(cGameModeMan::iCharRank, 0, sizeof(cGameModeMan::iCharRank));
    memset(cGameModeMan::uiFinalScores, 0, sizeof(cGameModeMan::uiFinalScores));
    memset(cGameModeMan::bDidNotFinish, 0, sizeof(cGameModeMan::bDidNotFinish));
    memset(cGameModeMan::bGiveUp, 0, sizeof(cGameModeMan::bGiveUp));
}
#endif

INCLUDE_ASM("main/gamemodehandler", cleanRiderRanksTime__16cGameModeHandler);
#ifdef SKIP_ASM
void cGameModeHandler::cleanRiderRanksTime()
{
    memset(cGameModeMan::iRanking, 9, sizeof(cGameModeMan::iRanking));
    memset(cGameModeMan::iCharRank, 0, sizeof(cGameModeMan::iCharRank));
    memset(cGameModeMan::uiFinalScores, 9, sizeof(cGameModeMan::uiFinalScores));
    memset(cGameModeMan::bDidNotFinish, 0, sizeof(cGameModeMan::bDidNotFinish));
    memset(cGameModeMan::bGiveUp, 0, sizeof(cGameModeMan::bGiveUp));
}
#endif

INCLUDE_ASM("main/gamemodehandler", init__19cGMFreestyleHandler);
#ifdef SKIP_ASM
// Sets up a freestyle event's heat: the manager's heat state, then the final scores so far (the third heat's,
// the first two heats' sum, or the first heat's) sorted into the standings.
void cGMFreestyleHandler::init()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    eBEGamePath gamePath = race->getGamePath();
    cGameModeHandler::pManager->bHasPointTarget = false;
    cGameModeHandler::pManager->uiPointTarget = 0;
    if (gamePath != kGAMEPATH_WORLDCIRCUIT) {
        cGameModeHandler::pManager->iNumberAI = 5;
        if (cGameModeHandler::pManager->iCurrentGameEvent == kGAMEEVENT_SLOPESTYLE) {
            cGameModeHandler::pManager->iSimAI = 4;
        } else {
            cGameModeHandler::pManager->iSimAI = 5;
        }
        cGameModeHandler::pManager->iNextLocation = -1;
        cGameModeHandler::pManager->Unknown90 = 0;
        if (cGameModeHandler::pManager->iCurrentGameEvent == kGAMEEVENT_SLOPESTYLE) {
            cGameModeHandler::pManager->Unknown94 = 1;
        } else {
            cGameModeHandler::pManager->Unknown94 = 0;
        }
        memset(uiScore, 0, sizeof(uiScore));
        cleanRiderRanksPoints();
        if (cGameModeHandler::pManager->Unknown84 == 1) {
            pickEventRiders();
        }
        cGameModeHandler::pManager->iNextHeat = 3;
        cGameModeHandler::pManager->iRestoreHeat = 3;
        fillScoreTable();
    }
    cGameModeHandler::pManager->uiTimeLimit = race->getTimeLimit(cGameModeHandler::pManager->iHeatNum) * 60;
    if (cGameModeHandler::pManager->iCurrentGameEvent == kGAMEEVENT_SUPERPIPE) {
        cGameModeHandler::pManager->Unknown94 = 0;
    } else {
        cGameModeHandler::pManager->Unknown94 = 1;
    }
    cGameModeHandler::pManager->iHeatNum = cGameModeHandler::pManager->iNextHeat;
    int i;
    switch (cGameModeHandler::pManager->iNextHeat) {
    case 0:
    case 1:
        // The local is an equivalent form that gives retail's store order.
        {
            int number = 5;
            cGameModeHandler::pManager->iNextLocation = -1;
            cGameModeHandler::pManager->iHeatNum = 1;
            cGameModeHandler::pManager->iNextHeat = 1;
            cGameModeHandler::pManager->iRestoreHeat = 1;
            cGameModeHandler::pManager->iNumberAI = number;
            cGameModeHandler::pManager->iSimAI = number;
        }
        cGameModeHandler::pManager->bIsTimedEvent = true;
        cGameModeHandler::pManager->Unknown90 = 0;
        cGameModeHandler::pManager->bAreResultsLocked = false;
        cGameModeHandler::pManager->bIsLastHeat = false;
        cGameModeHandler::pManager->bIsEventDone = false;
        uiScore[0][0] = 0;
        uiScore[1][0] = 0;
        uiScore[2][0] = 0;
        if (cGameModeHandler::pManager->Unknown84 == 1) {
            memset(uiScore, 0, sizeof(uiScore));
            cleanRiderRanksPoints();
            pickEventRiders();
            fillScoreTable();
        }
        cGameModeMan::uiFinalScores[0] = 0;
        for (i = 1; i < cGameModeHandler::pManager->iNumberAI + 1; i++) {
            cGameModeMan::uiFinalScores[i] = uiScore[2][i];
        }
        cGameModeHandler::pManager->sortScores(cGameModeHandler::pManager->iNumberAI + 1);
        SSXApp->getGame()->getAI()->PodiumActorList[0] =
            static_cast<eBECharacters>(cGameModeHandler::pManager->iCharacters[cGameModeMan::iCharRank[0]]);
        SSXApp->getGame()->getAI()->PodiumActorList[1] =
            static_cast<eBECharacters>(cGameModeHandler::pManager->iCharacters[cGameModeMan::iCharRank[1]]);
        for (i = 1; i < cGameModeHandler::pManager->iNumberAI + 1; i++) {
            cGameModeMan::uiFinalScores[i] = uiScore[0][i];
        }
        cGameModeHandler::pManager->sortScores(cGameModeHandler::pManager->iNumberAI + 1);
        cGameModeHandler::pManager->Unknown84 = 0;
        break;
    case 2:
        cGameModeHandler::pManager->bAreResultsLocked = false;
        cGameModeHandler::pManager->iNextHeat = 1;
        cGameModeHandler::pManager->iRestoreHeat = 1;
        cGameModeHandler::pManager->bIsLastHeat = false;
        cGameModeMan::uiFinalScores[0] = 0;
        for (i = 1; i < cGameModeHandler::pManager->iNumberAI + 1; i++) {
            cGameModeMan::uiFinalScores[i] = uiScore[1][i] + uiScore[0][i];
        }
        cGameModeHandler::pManager->sortScores(cGameModeHandler::pManager->iNumberAI + 1);
        break;
    case 3:
        cGameModeHandler::pManager->iNextHeat = 3;
        cGameModeHandler::pManager->bIsLastHeat = true;
        cGameModeHandler::pManager->bIsTimedEvent = true;
        cGameModeHandler::pManager->iRestoreHeat = 3;
        cGameModeHandler::pManager->bAreResultsLocked = false;
        cGameModeHandler::pManager->Unknown84 = 0;
        cGameModeMan::uiFinalScores[0] = 0;
        for (i = 1; i < cGameModeHandler::pManager->iNumberAI + 1; i++) {
            cGameModeMan::uiFinalScores[i] = uiScore[2][i];
        }
        cGameModeHandler::pManager->sortScores(cGameModeHandler::pManager->iNumberAI + 1);
        break;
    }
}
#endif

INCLUDE_ASM("main/gamemodehandler", raceFinish__19cGMFreestyleHandleri);
#ifdef SKIP_ASM
// Records the rider's score for the heat; once the race is over, builds the standings for the heat and picks
// the next one. The player's place sets the boost bar the next heat starts with.
void cGMFreestyleHandler::raceFinish(int aiIndex)
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    eBEGamePath gamePath = race->getGamePath();
    int human = players->getHumanRider(false);
    tRiderStats stats = SSXApp->Game->getAI()->getRider(aiIndex)->RiderMetrix->getTotals();
    if (SSXApp->Game->getAI()->getRider(aiIndex)->getDidNotFinish()) {
        uiScore[cGameModeHandler::pManager->iHeatNum - 1][aiIndex] = 0;
        cGameModeMan::bDidNotFinish[aiIndex] = 1;
    } else {
        uiScore[cGameModeHandler::pManager->iHeatNum - 1][aiIndex] = stats.TotalPoints;
        cGameModeMan::bDidNotFinish[aiIndex] = 0;
    }
    if (SSXApp->Game->getAI()->isRaceFinished()) {
        switch (cGameModeHandler::pManager->iHeatNum) {
        case 1:
            cGameModeHandler::pManager->iRestoreHeat = cGameModeHandler::pManager->iNextHeat;
            for (int i = 0; i < cGameModeHandler::pManager->iNumberAI + 1; i++) {
                cGameModeMan::uiFinalScores[i] = uiScore[0][i] + uiScore[1][i];
            }
            cGameModeHandler::pManager->sortScores(cGameModeHandler::pManager->iNumberAI + 1);
            if (cGameModeMan::iRanking[aiIndex] < 3) {
                cGameModeHandler::pManager->iNextHeat = 3;
            } else {
                cGameModeHandler::pManager->iNextHeat = cGameModeHandler::pManager->iHeatNum + 1;
            }
            for (int i = 0; i < cGameModeHandler::pManager->iNumberAI + 1; i++) {
                cGameModeMan::uiFinalScores[i] = uiScore[0][i];
            }
            if (cGameModeMan::iRanking[aiIndex] >= 3) {
                cGameModeHandler::pManager->sortScores(cGameModeHandler::pManager->iNumberAI + 1);
                if (cGameModeMan::iRanking[aiIndex] >= 3) {
                    SSXApp->Game->getAI()->getRider(aiIndex)->ShouldCelebrateAtFinish = 0;
                    break;
                }
            }
            SSXApp->Game->getAI()->getRider(aiIndex)->ShouldCelebrateAtFinish = 1;
            break;
        case 2:
            for (int i = 0; i < cGameModeHandler::pManager->iNumberAI + 1; i++) {
                cGameModeMan::uiFinalScores[i] = uiScore[0][i] + uiScore[1][i];
            }
            cGameModeHandler::pManager->sortScores(cGameModeHandler::pManager->iNumberAI + 1);
            for (int i = 0; i < cGameModeHandler::pManager->iNumberAI + 1; i++) {
                cGameModeMan::uiFinalScores[i] = uiScore[1][i];
            }
            cGameModeHandler::pManager->iRestoreHeat = cGameModeHandler::pManager->iNextHeat;
            if (cGameModeMan::iRanking[aiIndex] < 3) {
                cGameModeHandler::pManager->iNextHeat = 3;
                SSXApp->Game->getAI()->getRider(aiIndex)->ShouldCelebrateAtFinish = 1;
                if (gamePath == kGAMEPATH_WORLDCIRCUIT && cGameModeMan::iRanking[aiIndex] == 0) {
                    players->raiseDifficulty(0);
                }
            } else {
                cGameModeHandler::pManager->iNextHeat = 1;
                SSXApp->Game->getAI()->getRider(aiIndex)->ShouldCelebrateAtFinish = 0;
                if (gamePath == kGAMEPATH_WORLDCIRCUIT) {
                    players->lowerDifficulty(0);
                }
            }
            break;
        case 3: {
            cGameModeHandler::pManager->bAreResultsLocked = true;
            int computers = SSXApp->Game->getAI()->NumberOfComputersAllocated;
            for (int i = 0; i < computers + 1; i++) {
                if (!SSXApp->Game->getAI()->getRider(i)->isPastFinishLine()) {
                    uiScore[2][i] = SSXApp->Game->getAI()->getRider(i)->estimateFinishScore();
                }
            }
            for (int i = 0; i < cGameModeHandler::pManager->iNumberAI + 1; i++) {
                cGameModeMan::uiFinalScores[i] = uiScore[2][i];
            }
            cGameModeHandler::pManager->sortScores(cGameModeHandler::pManager->iNumberAI + 1);
            cGameModeHandler::pManager->iRestoreHeat = cGameModeHandler::pManager->iNextHeat;
            bool failed = cGameModeMan::iRanking[aiIndex] >= 3;
            if (gamePath == kGAMEPATH_WORLDCIRCUIT) {
                if (!failed) {
                    cGameModeHandler::pManager->iRestoreHeat = cGameModeHandler::pManager->iNextHeat = 0;
                } else {
                    cGameModeHandler::pManager->iNextHeat = 3;
                }
            } else {
                cGameModeHandler::pManager->iNextHeat = 3;
            }
            if (failed) {
                SSXApp->Game->getAI()->getRider(aiIndex)->ShouldCelebrateAtFinish = 0;
                if (gamePath == kGAMEPATH_WORLDCIRCUIT) {
                    players->lowerDifficulty(0);
                }
            } else {
                SSXApp->Game->getAI()->getRider(aiIndex)->ShouldCelebrateAtFinish = 1;
                if (gamePath == kGAMEPATH_WORLDCIRCUIT) {
                    players->raiseDifficulty(0);
                }
            }
            break;
        }
        }
        if (cGameModeMan::iRanking[human] == 0) {
            SSXApp->Game->getAI()->Players[0]->BoostPowerBar = 0.7f;
        } else if (cGameModeMan::iRanking[human] == 1) {
            SSXApp->Game->getAI()->Players[0]->BoostPowerBar = 0.35f;
        } else {
            SSXApp->Game->getAI()->Players[0]->BoostPowerBar = 0.0f;
        }
    }
}
#endif

INCLUDE_ASM("main/gamemodehandler", riderCheckpointHit__19cGMFreestyleHandlerii);
#ifdef SKIP_ASM
// In timed freestyle events a checkpoint adds checkpoint seconds to the time limit; false once the limit has
// run out. The PSP reads the AI tick first too (and asserts it is not negative).
bool cGMFreestyleHandler::riderCheckpointHit(int iRider, int iSecsAdded)
{
    cGameModeMan* gm = cGameModeHandler::pManager;
    if (gm->iCurrentGameEvent == kGAMEEVENT_SLOPESTYLE) {
        int tick = SSXApp->getGame()->getAI()->getAITick();
        gm->uiTimeLimit += iSecsAdded * 60;
        if (gm->uiTimeLimit < tick) {
            return false;
        }
        return true;
    }
    return true;
}
#endif

INCLUDE_ASM("main/gamemodehandler", pickEventRiders__19cGMFreestyleHandler);
#ifdef SKIP_ASM
// A new freestyle event's riders: the player, the rival and then the other characters in a random order.
void cGMFreestyleHandler::pickEventRiders()
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    int human = players->getHumanRider(false);
    int humanChar = players->getRiderCharID(human);
    int rivalChar = race->getRival();
    int roster[10];
    int count = 0;
    for (int i = 0; i < 10; i++) {
        if (i != humanChar && i != rivalChar) {
            roster[count] = i;
            count++;
        }
    }
    mixArray(roster, count);
    cGameModeHandler::pManager->iCharacters[0] = humanChar;
    cGameModeHandler::pManager->iCheatCharacters[0] = players->getRiderCheatCharID(human);
    cGameModeHandler::pManager->iCharacters[1] = rivalChar;
    cGameModeHandler::pManager->iCheatCharacters[1] = 0;
    for (int j = 0; j < count && j + 2 < 10; j++) {
        cGameModeHandler::pManager->iCharacters[j + 2] = roster[j];
        cGameModeHandler::pManager->iCheatCharacters[j + 2] = 0;
    }
    if (race->getGamePath() != kGAMEPATH_WORLDCIRCUIT) {
        cGameModeHandler::pManager->iCharacters[1] = roster[count - 1];
    }
}
#endif

INCLUDE_ASM("main/gamemodehandler", fillScoreTable__19cGMFreestyleHandler);
#ifdef SKIP_ASM
// Starts the heats' scores: the humans' are cleared, the computer riders get posted scores for each heat
// (outside the world circuit, the first heat's score for all three).
void cGMFreestyleHandler::fillScoreTable()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int simAI = cGameModeHandler::pManager->iSimAI;
    int others = cGameModeHandler::pManager->iNumberAI - simAI;
    int rider = 0;
    for (int i = 0; i < others + 1; i++, rider++) {
        cGameModeMan::iRanking[i] = 5 - i;
        for (int heat = 2; heat >= 0; heat--) {
            uiScore[heat][i] = 0;
        }
        cGameModeMan::uiFinalScores[i] = uiScore[0][i];
    }
    int humans = others + 1;
    for (int j = 0; j < simAI; j++, rider++) {
        for (int heat = 0; heat < 3; heat++) {
            bool copy = race->getGamePath() != kGAMEPATH_WORLDCIRCUIT && heat != 0;
            if (copy) {
                uiScore[heat][rider] = uiScore[0][rider];
            } else {
                uiScore[heat][rider] = race->getSimThreshold(heat + 1, j, players->getDifficultyLevel(false));
            }
        }
        cGameModeMan::uiFinalScores[rider] = uiScore[0][rider];
        cGameModeMan::iRanking[rider] = j;
    }
    cGameModeHandler::pManager->sortScores(humans + simAI);
}
#endif

INCLUDE_ASM("main/gamemodehandler", getHeatScore__19cGMFreestyleHandlerii);
#ifdef SKIP_ASM
// Heats that haven't been run yet score 0.
int cGMFreestyleHandler::getHeatScore(int iRider, int iHeat)
{
    if (cGameModeHandler::pManager->iHeatNum < iHeat) {
        return 0;
    }
    return uiScore[iHeat][iRider];
}
#endif

INCLUDE_ASM("main/gamemodehandler", writeToReplayFrame__19cGMFreestyleHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGMFreestyleHandler::writeToReplayFrame(cReplayFramePtr* data)
{
    data->write(reinterpret_cast<const char*>(uiScore), 0xA0);
}
#endif

INCLUDE_ASM("main/gamemodehandler", readFromReplayFrame__19cGMFreestyleHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGMFreestyleHandler::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(uiScore), 0xA0);
}
#endif

INCLUDE_ASM("main/gamemodehandler", init__17cGMMPSlopeHandler);
#ifdef SKIP_ASM
void cGMMPSlopeHandler::init()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cGameModeHandler::pManager->bIsEventDone = false;
    cGameModeHandler::pManager->Unknown84 = 0;
    cGameModeHandler::pManager->Unknown94 = 0;
    cGameModeHandler::pManager->Unknown90 = 0;
    cGameModeHandler::pManager->bAreResultsLocked = false;
    cGameModeHandler::pManager->iNumberAI = 0;
    cGameModeHandler::pManager->iSimAI = 0;
    cGameModeHandler::pManager->bIsLastHeat = true;
    cGameModeHandler::pManager->iLocation = -1;
    cGameModeHandler::pManager->iNextLocation = -1;
    cGameModeHandler::pManager->iHeatNum = 3;
    cGameModeHandler::pManager->iNextHeat = 3;
    cGameModeHandler::pManager->iRestoreHeat = 3;
    cGameModeHandler::pManager->bIsTimedEvent = true;
    cGameModeHandler::pManager->uiTimeLimit = race->getTimeLimit(3) * 60;
    cGameModeHandler::pManager->uiPointTarget = 0;
    cGameModeHandler::pManager->bHasPointTarget = false;
    memset(cGameModeHandler::pManager->iCharacters, -1, sizeof(cGameModeHandler::pManager->iCharacters));
    cleanRiderRanksPoints();
    cGameModeHandler::pManager->iCharacters[0] = players->getPlayerCharID(0);
    cGameModeHandler::pManager->iCharacters[1] = players->getPlayerCharID(1);
    cGameModeHandler::pManager->iCheatCharacters[0] = players->getPlayerCheatCharID(0);
    cGameModeHandler::pManager->iCheatCharacters[1] = players->getPlayerCheatCharID(1);
    LastCheckpointHit[0] = 0;
    LastCheckpointHit[1] = 0;
}
#endif

INCLUDE_ASM("main/gamemodehandler", raceFinish__17cGMMPSlopeHandleri);
#ifdef SKIP_ASM
void cGMMPSlopeHandler::raceFinish(int aiIndex)
{
    cAI* ai = SSXApp->Game->getAI();
    tRiderStats stats = ai->getRider(aiIndex)->RiderMetrix->getTotals();
    bool didNotFinish = SSXApp->Game->getAI()->getRider(aiIndex)->getDidNotFinish();
    if (didNotFinish) {
        cGameModeMan::uiFinalScores[aiIndex] = 0;
        cGameModeMan::bDidNotFinish[aiIndex] = 1;
    } else {
        cGameModeMan::uiFinalScores[aiIndex] = stats.TotalPoints;
        cGameModeMan::bDidNotFinish[aiIndex] = 0;
    }
    if (ai->isRaceFinished()) {
        cGameModeHandler::pManager->Unknown84 = 1;
        cGameModeHandler::pManager->bAreResultsLocked = true;
        cGameModeHandler::pManager->sortScores(2);
        if (cGameModeMan::iRanking[aiIndex] > 0) {
            SSXApp->Game->getAI()->getRider(aiIndex)->ShouldCelebrateAtFinish = 0;
        }
    }
}
#endif

INCLUDE_ASM("main/gamemodehandler", riderCheckpointHit__17cGMMPSlopeHandlerii);
#ifdef SKIP_ASM
// The player who moves ahead scores the checkpoint; in the timed event it also adds checkpoint seconds.
bool cGMMPSlopeHandler::riderCheckpointHit(int aiIndex, int checkpoint)
{
    short hits = ++LastCheckpointHit[aiIndex];
    int other = 0;
    if (aiIndex == 0) {
        other = 1;
    }
    if (LastCheckpointHit[other] >= hits) {
        return false;
    }
    if (cGameModeHandler::pManager->iCurrentGameEvent == kGAMEEVENT_SLOPESTYLE) {
        if (cGameModeHandler::pManager->uiTimeLimit < static_cast<unsigned int>(SSXApp->Game->getAI()->getAITick())) {
            return false;
        }
        cGameModeHandler::pManager->uiTimeLimit += checkpoint * 60;
        return true;
    }
    return true;
}
#endif

INCLUDE_ASM("main/gamemodehandler", init__14cGMRaceHandler);
#ifdef SKIP_ASM
inline void cGMRaceHandler::addQualifiers(int* slots, int human)
{
    for (int i = 0; i < 3; i++) {
        int rider = cGameModeMan::iCharRank[i];
        if (rider != human) {
            int id = cGameModeHandler::pManager->iCheatCharacters[rider];
            if (!id) {
                *slots = cGameModeHandler::pManager->iCharacters[rider];
            } else {
                *slots = id;
            }
            slots++;
        }
    }
}

// Rounds 1 to 3 are the qualifier, the semifinal and the final.
void cGMRaceHandler::init()
{
    cGameModeHandler::pManager->bAreResultsLocked = false;
    cGameModeHandler::pManager->iHeatNum = cGameModeHandler::pManager->iNextHeat;
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    int singleEvent = race->getGamePath();
    if (singleEvent != kGAMEPATH_WORLDCIRCUIT && cGameModeHandler::pManager->iHeatNum != 3) {
        cGameModeHandler::pManager->iHeatNum = 3;
        bHeat3Ready = 0;
    }
    cGameModeHandler::pManager->uiPointTarget = 0;
    cGameModeHandler::pManager->bHasPointTarget = false;
    switch (cGameModeHandler::pManager->iHeatNum) {
    case 0:
    case 1:
        cGameModeHandler::pManager->bIsLastHeat = false;
        cGameModeHandler::pManager->iHeatNum = 1;
        cGameModeHandler::pManager->iSimAI = 0;
        cGameModeHandler::pManager->iNumberAI = 5;
        if (cGameModeHandler::pManager->Unknown84 == 1) {
            buildHeatRosters();
            setHeatRoster();
        }
        memset(uiTime, 9, sizeof(uiTime));
        cleanRiderRanksTime();
        cGameModeHandler::pManager->iNextLocation = -1;
        cGameModeHandler::pManager->iNextHeat = 1;
        cGameModeHandler::pManager->iRestoreHeat = 1;
        cGameModeHandler::pManager->uiTimeLimit = 0;
        cGameModeHandler::pManager->bIsEventDone = false;
        cGameModeHandler::pManager->Unknown84 = 0;
        cGameModeHandler::pManager->bIsTimedEvent = false;
        cGameModeHandler::pManager->Unknown90 = 1;
        cGameModeHandler::pManager->Unknown94 = 0;
        bHeat2Ready = 0;
        bHeat3Ready = 0;
        break;
    case 2:
        cGameModeHandler::pManager->bIsLastHeat = false;
        cGameModeHandler::pManager->iNumberAI = 5;
        cGameModeHandler::pManager->iSimAI = 0;
        if (bHeat2Ready == 0) {
            int human = players->getHumanRider(false);
            iHeatRoster[1][0] = players->getRiderCharID(human);
            addQualifiers(&iHeatRoster[1][1], human);
            setHeatRoster();
        }
        cGameModeHandler::pManager->iNextLocation = -1;
        cGameModeHandler::pManager->iNextHeat = 2;
        cGameModeHandler::pManager->iRestoreHeat = 2;
        memset(cGameModeMan::uiFinalScores, 9, sizeof(cGameModeMan::uiFinalScores));
        memset(cGameModeMan::iRanking, 0, 40);
        memset(uiTime[1], 9, sizeof(uiTime[1]));
        cGameModeHandler::pManager->uiTimeLimit = 0;
        cGameModeHandler::pManager->bIsEventDone = false;
        cGameModeHandler::pManager->Unknown84 = 0;
        cGameModeHandler::pManager->bIsTimedEvent = false;
        cGameModeHandler::pManager->Unknown90 = 0;
        cGameModeHandler::pManager->Unknown94 = 0;
        bHeat2Ready = 1;
        bHeat3Ready = 0;
        break;
    case 3:
        cGameModeHandler::pManager->iNumberAI = 5;
        cGameModeHandler::pManager->iSimAI = 0;
        cGameModeHandler::pManager->bIsLastHeat = true;
        if (bHeat3Ready == 0) {
            if (singleEvent != kGAMEPATH_WORLDCIRCUIT) {
                buildHeatRosters();
                cGameModeHandler::pManager->iHeatNum = 1;
                setHeatRoster();
                cGameModeHandler::pManager->iHeatNum = 3;
                memset(uiTime, 9, sizeof(uiTime));
                cleanRiderRanksTime();
            } else {
                int human = players->getHumanRider(false);
                iHeatRoster[2][0] = players->getRiderCharID(human);
                iHeatRoster[2][1] = race->getRival();
                addQualifiers(&iHeatRoster[2][2], human);
                setHeatRoster();
            }
        }
        cGameModeHandler::pManager->iNextLocation = -1;
        cGameModeHandler::pManager->iNextHeat = 3;
        cGameModeHandler::pManager->iRestoreHeat = 3;
        memset(cGameModeMan::uiFinalScores, 9, sizeof(cGameModeMan::uiFinalScores));
        memset(cGameModeMan::iRanking, 9, 40);
        memset(uiTime[2], 9, sizeof(uiTime[2]));
        cGameModeHandler::pManager->uiTimeLimit = 0;
        cGameModeHandler::pManager->bIsEventDone = false;
        cGameModeHandler::pManager->Unknown84 = 0;
        cGameModeHandler::pManager->bIsTimedEvent = false;
        cGameModeHandler::pManager->Unknown90 = 0;
        cGameModeHandler::pManager->Unknown94 = 0;
        bHeat3Ready = 1;
        bHeat2Ready = 0;
        break;
    }
}
#endif

INCLUDE_ASM("main/gamemodehandler", buildHeatRosters__14cGMRaceHandler);
#ifdef SKIP_ASM
void cGMRaceHandler::buildHeatRosters()
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    int playerChar = players->getRiderCharID(players->getHumanRider(false));
    int rivalChar = race->getRival();
    int roster[10];
    roster[0] = GMrand() % 7 + 10;
    unsigned int roll = GMrand() % 6;
    roster[1] = roll + 10;
    if (roster[1] >= roster[0]) {
        roster[1] = roll + 11;
    }
    int count = 0;
    for (int i = 0; i < 10; i++) {
        if (i != playerChar && i != rivalChar) {
            roster[count + 2] = i;
            count++;
        }
        if (count + 2 >= 10) {
            break;
        }
    }
    mixArray(roster, 10);
    iHeatRoster[0][0] = playerChar;
    iHeatRoster[0][1] = roster[0];
    iHeatRoster[0][2] = roster[1];
    iHeatRoster[0][3] = roster[2];
    iHeatRoster[0][4] = roster[3];
    iHeatRoster[0][5] = roster[4];
    iHeatRoster[1][3] = roster[5];
    iHeatRoster[1][4] = roster[6];
    iHeatRoster[1][5] = roster[7];
    iHeatRoster[2][4] = roster[8];
    iHeatRoster[2][5] = roster[9];
}
#endif

INCLUDE_ASM("main/gamemodehandler", setHeatRoster__14cGMRaceHandler);
#ifdef SKIP_ASM
void cGMRaceHandler::setHeatRoster()
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int human = players->getHumanRider(false);
    int humanChar = players->getRiderCharID(human);
    int humanCheat = players->getRiderCheatCharID(human);
    int heat = (cGameModeHandler::pManager->iHeatNum - 1) >? 0; // g++ max operator
    for (int i = 0; i < 6; i++) {
        int character = iHeatRoster[heat][i];
        if (character >= 10) {
            cGameModeHandler::pManager->iCheatCharacters[i] = character;
            character = humanChar;
        } else {
            cGameModeHandler::pManager->iCheatCharacters[i] = 0;
        }
        cGameModeHandler::pManager->iCharacters[i] = character;
        if (i == human) {
            cGameModeHandler::pManager->iCheatCharacters[i] = humanCheat;
        }
    }
}
#endif

INCLUDE_ASM("main/gamemodehandler", raceFinish__14cGMRaceHandleri);
#ifdef SKIP_ASM
// Records the rider's time for this heat. When the player finishes, the riders still racing get estimated
// times, the order is worked out and the next heat is chosen: the first three go on, the others repeat the heat.
void cGMRaceHandler::raceFinish(int aiIndex)
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    int human = players->getHumanRider(false);
    int heat = cGameModeHandler::pManager->iHeatNum - 1;
    cAI* ai = SSXApp->Game->getAI();

    if (!ai->isRaceFinished() || !SSXApp->Game->getAI()->getRider(aiIndex)->isComputer()) {
        unsigned int tick = ai->getRider(aiIndex)->FinishTick;
        if (SSXApp->Game->getAI()->getRider(aiIndex)->getDidNotFinish()) {
            uiTime[heat][aiIndex] = 360000;
            cGameModeMan::bDidNotFinish[aiIndex] = 1;
        } else {
            uiTime[heat][aiIndex] = tick;
            cGameModeMan::bDidNotFinish[aiIndex] = 0;
        }
    }
    if (ai->isRaceFinished() && SSXApp->Game->getAI()->getRider(aiIndex)->isHuman()) {
        for (int i = 0; i < cGameModeHandler::pManager->iNumberAI + 1; i++) {
            if (!ai->getRider(i)->isPastFinishLine()) {
                uiTime[heat][i] = ai->getRider(i)->estimateFinishTick();
            }
            cGameModeMan::uiFinalScores[i] = uiTime[heat][i];
        }
        cGameModeHandler::pManager->sortTimes(10);
        cGameModeHandler::pManager->iRestoreHeat = cGameModeHandler::pManager->iNextHeat;
        if (cGameModeMan::iRanking[human] < 3) {
            cGameModeHandler::pManager->iNextHeat = cGameModeHandler::pManager->iHeatNum + 1;
            SSXApp->Game->getAI()->getRider(aiIndex)->ShouldCelebrateAtFinish = 1;
            if (cGameModeHandler::pManager->iHeatNum == 3) {
                cGameModeHandler::pManager->Unknown84 = 1;
                cGameModeHandler::pManager->iNextHeat = 3;
            }
            if (race->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
                if (cGameModeMan::iRanking[human] == 0) {
                    if ((cGameModeHandler::pManager->iHeatNum < 2 &&
                         cGameModeMan::uiFinalScores[1] - cGameModeMan::uiFinalScores[0] > 600) ||
                        (cGameModeHandler::pManager->iHeatNum == 2 &&
                         cGameModeMan::uiFinalScores[1] - cGameModeMan::uiFinalScores[0] > 300) ||
                        (cGameModeHandler::pManager->iHeatNum == 3 &&
                         cGameModeMan::uiFinalScores[1] - cGameModeMan::uiFinalScores[0] > 180)) {
                        players->raiseDifficulty(1);
                    }
                }
                if (cGameModeHandler::pManager->iHeatNum == 3) {
                    cGameModeHandler::pManager->iRestoreHeat = cGameModeHandler::pManager->iNextHeat = 0;
                }
            }
        } else {
            cGameModeHandler::pManager->iNextHeat = cGameModeHandler::pManager->iHeatNum;
            bHeat3Ready = bHeat2Ready = 1;
            SSXApp->Game->getAI()->getRider(aiIndex)->ShouldCelebrateAtFinish = 0;
            if (race->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
                if (cGameModeHandler::pManager->iHeatNum < 2 ||
                    (cGameModeHandler::pManager->iHeatNum == 2 && cGameModeMan::iRanking[human] >= 4) ||
                    (cGameModeHandler::pManager->iHeatNum == 3 && cGameModeMan::iRanking[human] == 5)) {
                    players->lowerDifficulty(1);
                }
            }
        }
        if (cGameModeHandler::pManager->iHeatNum == 3) {
            cGameModeHandler::pManager->bAreResultsLocked = true;
        }
        // The player's place sets the boost bar the next heat starts with.
        if (cGameModeMan::iRanking[human] == 0) {
            SSXApp->Game->getAI()->Players[0]->BoostPowerBar = 0.7f;
        } else if (cGameModeMan::iRanking[human] == 1) {
            SSXApp->Game->getAI()->Players[0]->BoostPowerBar = 0.35f;
        } else {
            SSXApp->Game->getAI()->Players[0]->BoostPowerBar = 0.0f;
        }
    }
}
#endif

INCLUDE_ASM("main/gamemodehandler", riderGateHit__14cGMRaceHandlerii);
#ifdef SKIP_ASM
void cGMRaceHandler::riderGateHit(int aiIndex, int gate)
{
}
#endif

INCLUDE_ASM("main/gamemodehandler", writeToReplayFrame__14cGMRaceHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
// Saves the whole object, vtable pointer included.
void cGMRaceHandler::writeToReplayFrame(cReplayFramePtr* data)
{
    data->write((const char*)this, sizeof(cGMRaceHandler));
}
#endif

INCLUDE_ASM("main/gamemodehandler", readFromReplayFrame__14cGMRaceHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGMRaceHandler::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read((char*)this, sizeof(cGMRaceHandler));
}
#endif

INCLUDE_ASM("main/gamemodehandler", init__16cGMMPRaceHandler);
#ifdef SKIP_ASM
void cGMMPRaceHandler::init()
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cGameModeHandler::pManager->iCurrentGamePath = 2;
    cGameModeHandler::pManager->Unknown94 = 0;
    cGameModeHandler::pManager->Unknown90 = 0;
    cGameModeHandler::pManager->bAreResultsLocked = false;
    cGameModeHandler::pManager->bIsLastHeat = true;
    cGameModeHandler::pManager->bIsTimedEvent = false;
    cGameModeHandler::pManager->iCurrentGameEvent = kGAMEEVENT_RACE;
    cGameModeHandler::pManager->iHeatNum = 3;
    cGameModeHandler::pManager->iNextHeat = 3;
    cGameModeHandler::pManager->iRestoreHeat = 3;
    cGameModeHandler::pManager->iNextLocation = -1;
    cGameModeHandler::pManager->iNumberAI = 4;
    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
    if (network->getIsNetworkGame()) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        cGameModeHandler::pManager->iNumberAI = race->getAIRiders_Num();
    }
    cGameModeHandler::pManager->iSimAI = 0;
    cGameModeHandler::pManager->bIsEventDone = false;
    cGameModeHandler::pManager->uiTimeLimit = 0;
    cGameModeHandler::pManager->uiPointTarget = 0;
    cGameModeHandler::pManager->bHasPointTarget = false;
    memset(uiTime, 9, sizeof(uiTime));
    cleanRiderRanksTime();
    cGameModeHandler::pManager->iCharacters[0] = players->getPlayerCharID(0);
    cGameModeHandler::pManager->iCharacters[1] = players->getPlayerCharID(1);
    cGameModeHandler::pManager->iCheatCharacters[0] = players->getPlayerCheatCharID(0);
    cGameModeHandler::pManager->iCheatCharacters[1] = players->getPlayerCheatCharID(1);
    if (cGameModeHandler::pManager->Unknown84 == 1) {
        generateAIRiders();
    }
    cGameModeHandler::pManager->Unknown84 = 0;
}
#endif

INCLUDE_ASM("main/gamemodehandler", raceFinish__13cGMCommonBasei);
#ifdef SKIP_ASM
// A rider who didn't finish gets 100 minutes (in ticks). Once the race is over, the riders still on the course
// get estimated times.
void cGMCommonBase::raceFinish(int iRider)
{
    cAI* ai = SSXApp->Game->getAI();
    if (!ai->isRaceFinished() || !ai->getRider(iRider)->isComputer()) {
        if (SSXApp->Game->getAI()->getRider(iRider)->getDidNotFinish()) {
            cGameModeMan::uiFinalScores[iRider] = uiTime[iRider] = 360000;
            cGameModeMan::bDidNotFinish[iRider] = 1;
        } else {
            int finishTick = ai->getRider(iRider)->FinishTick;
            uiTime[iRider] = finishTick;
            cGameModeMan::uiFinalScores[iRider] = finishTick;
            cGameModeMan::bDidNotFinish[iRider] = 0;
        }
    }
    if (ai->isRaceFinished()) {
        for (int i = 0; i < cGameModeHandler::pManager->iNumberAI + 2; i++) {
            bool finished = ai->getRider(i)->PostFinishSec >= 0.0f;
            if (!finished && i != iRider) {
                uiTime[i] = ai->getRider(i)->estimateFinishTick();
            }
            cGameModeMan::uiFinalScores[i] = uiTime[i];
        }
        cGameModeHandler::pManager->sortTimes(10);
        if (cGameModeMan::iRanking[iRider] >= 3) {
            SSXApp->Game->getAI()->getRider(iRider)->ShouldCelebrateAtFinish = 0;
        }
        cGameModeHandler::pManager->bAreResultsLocked = true;
    }
}
#endif

INCLUDE_ASM("main/gamemodehandler", writeToReplayFrame__16cGMMPRaceHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
// Saves the whole object, vtable pointer included.
void cGMMPRaceHandler::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(this), sizeof(cGMMPRaceHandler));
}
#endif

INCLUDE_ASM("main/gamemodehandler", readFromReplayFrame__16cGMMPRaceHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGMMPRaceHandler::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(this), sizeof(cGMMPRaceHandler));
}
#endif

INCLUDE_ASM("main/gamemodehandler", generateAIRiders__16cGMMPRaceHandler);
#ifdef SKIP_ASM
void cGMMPRaceHandler::generateAIRiders()
{
    int order[10];
    int i;
    for (i = 0; i < 10; i++) {
        order[i] = i;
    }
    mixArray(order, 10);
    int slot = 2;
    for (i = 0; i < 10; i++) {
        if (order[i] != cGameModeHandler::pManager->iCharacters[0] && order[i] != cGameModeHandler::pManager->iCharacters[1]) {
            if (slot >= 10) {
                break;
            }
            cGameModeHandler::pManager->iCharacters[slot] = order[i];
            cGameModeHandler::pManager->iCheatCharacters[slot] = 0;
            slot++;
        }
    }
}
#endif

INCLUDE_ASM("main/gamemodehandler", init__18cGMFreerideHandler);
#ifdef SKIP_ASM
void cGMFreerideHandler::init()
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cGameModeHandler::pManager->iHeatNum = 1;
    cGameModeHandler::pManager->bIsLastHeat = true;
    cGameModeHandler::pManager->iNumberAI = 0;
    cGameModeHandler::pManager->iSimAI = 0;
    memset(cGameModeHandler::pManager->iCharacters, -1, sizeof(cGameModeHandler::pManager->iCharacters));
    cGameModeHandler::pManager->iCharacters[players->getHumanRider(false)] = players->getRiderCharID(players->getHumanRider(false));
    cleanRiderRanksPoints();
    cGameModeHandler::pManager->iNextLocation = -1;
    cGameModeHandler::pManager->iNextHeat = 1;
    cGameModeHandler::pManager->iRestoreHeat = cGameModeHandler::pManager->iNextHeat;
    cGameModeHandler::pManager->uiTimeLimit = 0;
    cGameModeHandler::pManager->uiPointTarget = 0;
    cGameModeHandler::pManager->bIsEventDone = false;
    cGameModeHandler::pManager->Unknown84 = 0;
    cGameModeHandler::pManager->bIsTimedEvent = false;
    cGameModeHandler::pManager->bHasPointTarget = false;
    cGameModeHandler::pManager->Unknown90 = 0;
    cGameModeHandler::pManager->Unknown94 = 0;
    cGameModeHandler::pManager->bAreResultsLocked = true;
}
#endif

INCLUDE_ASM("main/gamemodehandler", init__14cGMTimeHandler);
#ifdef SKIP_ASM
void cGMTimeHandler::init()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    cGameModeHandler::pManager->iHeatNum = 1;
    cGameModeHandler::pManager->iCurrentGameEvent = race->getGameEvent();
    cGameModeHandler::pManager->iNumberAI = 0;
    cGameModeHandler::pManager->iSimAI = 0;
    cGameModeHandler::pManager->bHasPointTarget = false;
    switch (cGameModeHandler::pManager->iCurrentGameEvent) {
    case kGAMEEVENT_TIME_PEAK1:
        cGameModeHandler::pManager->iLocation = kLOCATION_ABC1;
        cGameModeHandler::pManager->iNextLocation = kLOCATION_ARA1;
        break;
    case kGAMEEVENT_TIME_PEAK2:
        cGameModeHandler::pManager->iLocation = kLOCATION_DBC2;
        cGameModeHandler::pManager->iNextLocation = kLOCATION_DRA4;
        break;
    case kGAMEEVENT_TIME_PEAK3:
        cGameModeHandler::pManager->iLocation = kLOCATION_EBC3;
        cGameModeHandler::pManager->iNextLocation = kLOCATION_ERA5;
        break;
    }
    int medal = score->getBestMedalOnTrack(0, static_cast<eBELocationID>(cGameModeHandler::pManager->iLocation),
                                           static_cast<eBEGameEvent>(cGameModeHandler::pManager->iCurrentGameEvent));
    mCurrentDifficulty = 0;
    if (medal == 1 || medal == 2) {
        mCurrentDifficulty = 2;
    } else if (medal == 3) {
        mCurrentDifficulty = 1;
    }
    uiTimeToBeat = race->getPeakGoal(static_cast<eBEGameEvent>(cGameModeHandler::pManager->iCurrentGameEvent), mCurrentDifficulty) * 60;
    cGameModeHandler::pManager->bIsTimedEvent = true;
    cGameModeHandler::pManager->uiTimeLimit = uiTimeToBeat;
    cGameModeHandler::pManager->uiPointTarget = uiTimeToBeat;
    cGameModeHandler::pManager->iNextHeat = 2;
    cGameModeHandler::pManager->iRestoreHeat = 2;
    cleanRiderRanksTime();
    memset(cGameModeHandler::pManager->iCharacters, -1, sizeof(cGameModeHandler::pManager->iCharacters));
    int human = player->getHumanRider(false);
    cGameModeHandler::pManager->iCharacters[human] = player->getRiderCharID(player->getHumanRider(false));
    cGameModeHandler::pManager->bIsEventDone = false;
    cGameModeHandler::pManager->Unknown84 = 0;
    cGameModeHandler::pManager->Unknown90 = 0;
    cGameModeHandler::pManager->Unknown94 = 0;
    cGameModeHandler::pManager->bIsLastHeat = false;
    cGameModeHandler::pManager->bAreResultsLocked = false;
    uiTrackProgress = 0;
}
#endif

INCLUDE_ASM("main/gamemodehandler", raceFinish__14cGMTimeHandleri);
#ifdef SKIP_ASM
// 1 for a rider who didn't finish.
// A finisher's medal: 0, 1 or 2.

void cGMTimeHandler::raceFinish(int iRider)
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cGameModeMan::uiFinalScores[iRider] = SSXApp->getGame()->getAI()->getRider(iRider)->FinishTick;
    cGameModeHandler::pManager->bAreResultsLocked = true;
    if (SSXApp->getGame()->getAI()->getRider(iRider)->DidNotFinish) {
        cGameModeMan::uiFinalScores[iRider] = 360000;
        SSXApp->getGame()->getAI()->getRider(iRider)->ShouldCelebrateAtFinish = 0;
        cGameModeHandler::pManager->iNextHeat = 1;
        cGameModeMan::bDidNotFinish[iRider] = 1;
    } else if (cGameModeMan::uiFinalScores[iRider] > uiTimeToBeat) {
        SSXApp->getGame()->getAI()->getRider(iRider)->ShouldCelebrateAtFinish = 0;
        cGameModeHandler::pManager->iNextHeat = 1;
        cGameModeMan::bDidNotFinish[iRider] = 0;
    } else {
        SSXApp->getGame()->getAI()->getRider(iRider)->ShouldCelebrateAtFinish = 1;
        cGameModeHandler::pManager->Unknown84 = 1;
        unsigned int gold = race->getPeakGoal(static_cast<eBEGameEvent>(cGameModeHandler::pManager->iCurrentGameEvent), 2) * 60;
        unsigned int silver = race->getPeakGoal(static_cast<eBEGameEvent>(cGameModeHandler::pManager->iCurrentGameEvent), 1) * 60;
        if (cGameModeMan::uiFinalScores[iRider] <= gold) {
            cGameModeMan::iRanking[iRider] = 0;
        } else if (cGameModeMan::uiFinalScores[iRider] <= silver) {
            cGameModeMan::iRanking[iRider] = 1;
        } else {
            cGameModeMan::iRanking[iRider] = 2;
        }
    }
}
#endif

INCLUDE_ASM("main/gamemodehandler", riderCheckpointHit__14cGMTimeHandlerii);
#ifdef SKIP_ASM
// Locations 17-21 have split points. The two-step test is what retail needs (a single range test folds).
static inline bool isFrom17(int location) { return location >= kLOCATION_HUB_A; }
static inline bool isBefore22(int location) { return location < kLOCATION_DEBUG; }
static inline bool hasSplitPoints(int location)
{
    return isFrom17(location) && isBefore22(location);
}

bool cGMTimeHandler::riderCheckpointHit(int iRider, int iSecsAdded)
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (hasSplitPoints(race->getLocationID())) {
        int splitTime = race->getPeakSplitTimePoints(static_cast<eBEGameEvent>(race->getGameEvent()),
                                                     mCurrentDifficulty, uiTrackProgress);
        int elapsed = SSXApp->getGame()->getAI()->getRaceTimeElapsed();
        if (splitTime != 0) {
            SSXApp->getGame()->getAI()->getRider(0)->getMetrix()->evSplitTime(elapsed - splitTime);
        }
        uiTrackProgress++;
    }
    return true;
}
#endif

INCLUDE_ASM("main/gamemodehandler", init__19cGMRivalTimeHandler);
#ifdef SKIP_ASM
void cGMRivalTimeHandler::init()
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cGameModeHandler::pManager->iHeatNum = 1;
    cGameModeHandler::pManager->iNumberAI = 1;
    cGameModeHandler::pManager->iSimAI = 0;
    cGameModeHandler::pManager->iLocation = -1;
    cGameModeHandler::pManager->iNextLocation = -1;
    cGameModeHandler::pManager->iNextHeat = 1;
    cGameModeHandler::pManager->iRestoreHeat = cGameModeHandler::pManager->iNextHeat;
    cGameModeHandler::pManager->uiTimeLimit = 0;
    cGameModeHandler::pManager->uiPointTarget = 0;
    cGameModeHandler::pManager->bIsEventDone = false;
    cGameModeHandler::pManager->Unknown84 = 0;
    cGameModeHandler::pManager->bIsTimedEvent = false;
    cGameModeHandler::pManager->bHasPointTarget = false;
    cGameModeHandler::pManager->Unknown90 = 0;
    cGameModeHandler::pManager->Unknown94 = 0;
    cGameModeHandler::pManager->bIsLastHeat = true;
    cGameModeHandler::pManager->bAreResultsLocked = false;
    cleanRiderRanksTime(); // the slot after cleanRiderRanksPoints (the point handler calls that one)
    if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
        cGameModeHandler::pManager->iNumberAI = 0;
        int first = players->getHumanRider(false);
        int second = players->getHumanRider(true);
        cGameModeHandler::pManager->iCharacters[first] = players->getRiderCharID(first);
        cGameModeHandler::pManager->iCheatCharacters[first] = players->getRiderCheatCharID(first);
        cGameModeHandler::pManager->iCharacters[second] = players->getRiderCharID(second);
        cGameModeHandler::pManager->iCheatCharacters[second] = players->getRiderCheatCharID(second);
    } else {
        memset(cGameModeHandler::pManager->iCharacters, -1, sizeof(cGameModeHandler::pManager->iCharacters));
        cGameModeHandler::pManager->iCharacters[players->getHumanRider(false)] = players->getRiderCharID(players->getHumanRider(false));
        cGameModeHandler::pManager->iCharacters[players->getHumanRider(false) + 1] = race->getRival();
        cGameModeHandler::pManager->iCheatCharacters[players->getHumanRider(false) + 1] = 0;
    }
}
#endif

INCLUDE_ASM("main/gamemodehandler", raceFinish__19cGMRivalTimeHandleri);
#ifdef SKIP_ASM
// 1 for a rider who didn't finish.
// A finisher's medal: 0, 1 or 2.

// Records the rider's time (360000 for a rider who didn't finish), then, once the race is over and a human has
// finished, sorts the times and decides whether the rider celebrates.
void cGMRivalTimeHandler::raceFinish(int iRider)
{
    if (!SSXApp->getGame()->getAI()->isRaceFinished() || !SSXApp->getGame()->getAI()->getRider(iRider)->isComputer()) {
        if (SSXApp->getGame()->getAI()->getRider(iRider)->DidNotFinish) {
            cGameModeMan::uiFinalScores[iRider] = 360000;
            cGameModeMan::bDidNotFinish[iRider] = 1;
        } else {
            cGameModeMan::uiFinalScores[iRider] = SSXApp->getGame()->getAI()->getRider(iRider)->FinishTick;
            cGameModeMan::bDidNotFinish[iRider] = 0;
        }
    }
    if (SSXApp->getGame()->getAI()->isRaceFinished() && SSXApp->getGame()->getAI()->getRider(iRider)->isHuman()) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
            cGameModeHandler::pManager->sortTimes(10);
            cGameModeHandler::pManager->bAreResultsLocked = true;
            int winner = 1;
            if (cGameModeMan::uiFinalScores[0] < cGameModeMan::uiFinalScores[1]) {
                winner = 0;
            }
            if (iRider != winner) {
                SSXApp->getGame()->getAI()->getRider(iRider)->ShouldCelebrateAtFinish = 0;
            }
        } else {
            for (int i = 0; i < cGameModeHandler::pManager->iNumberAI + 1; i++) {
                if (!SSXApp->getGame()->getAI()->getRider(i)->isPastFinishLine()) {
                    cGameModeMan::uiFinalScores[i] = SSXApp->getGame()->getAI()->getRider(i)->estimateFinishTick();
                }
            }
            int human = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                            ->getHumanRider(false);
            cGameModeHandler::pManager->bAreResultsLocked = true;
            cGameModeHandler::pManager->sortTimes(10);
            if (cGameModeMan::iRanking[human] == 0 && !SSXApp->getGame()->getAI()->getRider(iRider)->DidNotFinish) {
                SSXApp->getGame()->getAI()->getRider(iRider)->ShouldCelebrateAtFinish = 1;
                cGameModeHandler::pManager->Unknown84 = 1;
                cGameModeHandler::pManager->iRestoreHeat = cGameModeHandler::pManager->iNextHeat;
                cGameModeHandler::pManager->iNextHeat = 0;
            } else {
                SSXApp->getGame()->getAI()->getRider(iRider)->ShouldCelebrateAtFinish = 0;
            }
        }
    }
}
#endif

INCLUDE_ASM("main/gamemodehandler", init__20cGMRivalPointHandler);
#ifdef SKIP_ASM
void cGMRivalPointHandler::init()
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cGameModeHandler::pManager->iHeatNum = 1;
    cGameModeHandler::pManager->iNumberAI = 1;
    cGameModeHandler::pManager->iSimAI = 0;
    cGameModeHandler::pManager->iLocation = -1;
    cGameModeHandler::pManager->iNextLocation = -1;
    cGameModeHandler::pManager->iNextHeat = 1;
    cGameModeHandler::pManager->iRestoreHeat = cGameModeHandler::pManager->iNextHeat;
    cGameModeHandler::pManager->uiTimeLimit = race->getTimeLimit(cGameModeHandler::pManager->iHeatNum) * 60;
    cGameModeHandler::pManager->uiPointTarget = 0;
    cGameModeHandler::pManager->bIsEventDone = false;
    cGameModeHandler::pManager->Unknown84 = 0;
    cGameModeHandler::pManager->bIsTimedEvent = true;
    cGameModeHandler::pManager->bHasPointTarget = false;
    cGameModeHandler::pManager->Unknown90 = 0;
    cGameModeHandler::pManager->Unknown94 = 0;
    cGameModeHandler::pManager->bIsLastHeat = true;
    cGameModeHandler::pManager->bAreResultsLocked = false;
    cleanRiderRanksPoints();
    if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
        cGameModeHandler::pManager->iNumberAI = 0;
        int first = players->getHumanRider(false);
        int second = players->getHumanRider(true);
        cGameModeHandler::pManager->iCharacters[first] = players->getRiderCharID(first);
        cGameModeHandler::pManager->iCheatCharacters[first] = players->getRiderCheatCharID(first);
        cGameModeHandler::pManager->iCharacters[second] = players->getRiderCharID(second);
        cGameModeHandler::pManager->iCheatCharacters[second] = players->getRiderCheatCharID(second);
    } else {
        memset(cGameModeHandler::pManager->iCharacters, -1, sizeof(cGameModeHandler::pManager->iCharacters));
        cGameModeHandler::pManager->iCharacters[players->getHumanRider(false)] = players->getRiderCharID(players->getHumanRider(false));
        cGameModeHandler::pManager->iCharacters[players->getHumanRider(false) + 1] = race->getRival();
        cGameModeHandler::pManager->iCheatCharacters[players->getHumanRider(false) + 1] = 0;
    }
}
#endif

INCLUDE_ASM("main/gamemodehandler", raceFinish__20cGMRivalPointHandleri);
#ifdef SKIP_ASM
// 1 for a rider who didn't finish.
// A finisher's medal: 0, 1 or 2.

void cGMRivalPointHandler::raceFinish(int iRider)
{
    if (SSXApp->getGame()->getAI()->getRider(iRider)->DidNotFinish) {
        cGameModeMan::uiFinalScores[iRider] = 0;
        cGameModeMan::bDidNotFinish[iRider] = 1;
    } else {
        tRiderStats totals = SSXApp->getGame()->getAI()->getRider(iRider)->getMetrix()->getTotals();
        cGameModeMan::bDidNotFinish[iRider] = 0;
        cGameModeMan::uiFinalScores[iRider] = totals.TotalPoints;
    }
    if (SSXApp->getGame()->getAI()->isRaceFinished()) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
            cGameModeHandler::pManager->sortScores(2);
            cGameModeHandler::pManager->bAreResultsLocked = true;
            int winner = 1;
            if (cGameModeMan::uiFinalScores[0] > cGameModeMan::uiFinalScores[1]) {
                winner = 0;
            }
            if (iRider != winner) {
                SSXApp->getGame()->getAI()->getRider(iRider)->ShouldCelebrateAtFinish = 0;
            }
        } else {
            for (int i = 0; i < cGameModeHandler::pManager->iNumberAI + 1; i++) {
                if (!SSXApp->getGame()->getAI()->getRider(i)->isPastFinishLine()) {
                    cGameModeMan::uiFinalScores[i] = SSXApp->getGame()->getAI()->getRider(i)->estimateFinishScore();
                }
            }
            int human = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                            ->getHumanRider(false);
            cGameModeHandler::pManager->bAreResultsLocked = true;
            cGameModeHandler::pManager->sortScores(2);
            if (cGameModeMan::iRanking[human] == 0 && !SSXApp->getGame()->getAI()->getRider(iRider)->DidNotFinish) {
                SSXApp->getGame()->getAI()->getRider(iRider)->ShouldCelebrateAtFinish = 1;
                cGameModeHandler::pManager->Unknown84 = 1;
                cGameModeHandler::pManager->iRestoreHeat = cGameModeHandler::pManager->iNextHeat;
                cGameModeHandler::pManager->iNextHeat = 0;
            } else {
                SSXApp->getGame()->getAI()->getRider(iRider)->ShouldCelebrateAtFinish = 0;
            }
        }
    }
}
#endif

INCLUDE_ASM("main/gamemodehandler", init__15cGMPointHandler);
#ifdef SKIP_ASM
void cGMPointHandler::init()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    cGameModeHandler::pManager->iHeatNum = 1;
    cGameModeHandler::pManager->iCurrentGameEvent = race->getGameEvent();
    cGameModeHandler::pManager->iNumberAI = 0;
    cGameModeHandler::pManager->iSimAI = 0;
    switch (cGameModeHandler::pManager->iCurrentGameEvent) {
    case kGAMEEVENT_POINTS_PEAK1:
        cGameModeHandler::pManager->iLocation = kLOCATION_ABC1;
        cGameModeHandler::pManager->iNextLocation = kLOCATION_ASS1;
        break;
    case kGAMEEVENT_POINTS_PEAK2:
        cGameModeHandler::pManager->iLocation = kLOCATION_DBC2;
        cGameModeHandler::pManager->iNextLocation = kLOCATION_DSS2;
        break;
    case kGAMEEVENT_POINTS_PEAK3:
        cGameModeHandler::pManager->iLocation = kLOCATION_EBC3;
        cGameModeHandler::pManager->iNextLocation = kLOCATION_ERA5;
        break;
    }
    unsigned int medal = score->getBestMedalOnTrack(0, static_cast<eBELocationID>(cGameModeHandler::pManager->iLocation),
                                                    static_cast<eBEGameEvent>(cGameModeHandler::pManager->iCurrentGameEvent));
    mCurrentDifficulty = 0;
    if (medal < 3) {
        mCurrentDifficulty = 2;
    } else if (medal == 3) {
        mCurrentDifficulty = 1;
    }
    uiScoreToBeat =
        race->getPeakGoal(static_cast<eBEGameEvent>(cGameModeHandler::pManager->iCurrentGameEvent), mCurrentDifficulty) * 100;
    cGameModeHandler::pManager->uiPointTarget = uiScoreToBeat;
    cGameModeHandler::pManager->uiTimeLimit =
        race->getPeakTimeLimit(static_cast<eBEGameEvent>(cGameModeHandler::pManager->iCurrentGameEvent), mCurrentDifficulty) * 60;
    cGameModeHandler::pManager->iNextHeat = 2;
    cGameModeHandler::pManager->iRestoreHeat = cGameModeHandler::pManager->iNextHeat;
    cleanRiderRanksPoints();
    memset(cGameModeHandler::pManager->iCharacters, -1, sizeof(cGameModeHandler::pManager->iCharacters));
    cGameModeHandler::pManager->iCharacters[players->getHumanRider(false)] = players->getRiderCharID(players->getHumanRider(false));
    cGameModeHandler::pManager->bIsEventDone = false;
    cGameModeHandler::pManager->Unknown84 = 0;
    cGameModeHandler::pManager->bIsTimedEvent = true;
    cGameModeHandler::pManager->bHasPointTarget = true;
    cGameModeHandler::pManager->Unknown90 = 0;
    cGameModeHandler::pManager->Unknown94 = 0;
    cGameModeHandler::pManager->bIsLastHeat = false;
    cGameModeHandler::pManager->bAreResultsLocked = false;
    uiTrackProgress = 0;
}
#endif

INCLUDE_ASM("main/gamemodehandler", raceFinish__15cGMPointHandleri);
#ifdef SKIP_ASM
// 1 for a rider who didn't finish.
// A finisher's medal: 0, 1 or 2.

void cGMPointHandler::raceFinish(int iRider)
{
    tRiderStats riderStats = SSXApp->getGame()->getAI()->getRider(iRider)->getMetrix()->getTotals();
    cBENewRaceInterface* intRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (SSXApp->getGame()->getAI()->getRider(iRider)->DidNotFinish) {
        cGameModeMan::uiFinalScores[iRider] = 0;
        cGameModeHandler::pManager->iNextHeat = 1;
        SSXApp->getGame()->getAI()->getRider(iRider)->ShouldCelebrateAtFinish = 0;
        cGameModeMan::bDidNotFinish[iRider] = 1;
    } else if (riderStats.TotalPoints < static_cast<int>(cGameModeHandler::pManager->uiPointTarget)) {
        SSXApp->getGame()->getAI()->getRider(iRider)->ShouldCelebrateAtFinish = 0;
        cGameModeMan::uiFinalScores[iRider] = riderStats.TotalPoints;
        cGameModeHandler::pManager->iNextHeat = 1;
        cGameModeMan::bDidNotFinish[iRider] = 0;
    } else {
        int gold = intRace->getPeakGoal(static_cast<eBEGameEvent>(cGameModeHandler::pManager->iCurrentGameEvent), 2) * 100;
        int silver = intRace->getPeakGoal(static_cast<eBEGameEvent>(cGameModeHandler::pManager->iCurrentGameEvent), 1) * 100;
        SSXApp->getGame()->getAI()->getRider(iRider)->ShouldCelebrateAtFinish = 1;
        cGameModeMan::uiFinalScores[iRider] = riderStats.TotalPoints;
        cGameModeHandler::pManager->Unknown84 = 1;
        if (riderStats.TotalPoints >= gold) {
            cGameModeMan::iRanking[iRider] = 0;
        } else if (riderStats.TotalPoints >= silver) {
            cGameModeMan::iRanking[iRider] = 1;
        } else {
            cGameModeMan::iRanking[iRider] = 2;
        }
    }
    cGameModeHandler::pManager->bAreResultsLocked = true;
}
#endif

INCLUDE_ASM("main/gamemodehandler", riderCheckpointHit__15cGMPointHandlerii);
#ifdef SKIP_ASM
// hasSplitPoints is defined above riderCheckpointHit__14cGMTimeHandlerii.
bool cGMPointHandler::riderCheckpointHit(int iRider, int iSecsAdded)
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (hasSplitPoints(race->getLocationID())) {
        int points = race->getPeakSplitTimePoints(static_cast<eBEGameEvent>(race->getGameEvent()),
                                                  mCurrentDifficulty, uiTrackProgress)
                     * 100;
        cRiderMetrix* metrix = SSXApp->getGame()->getAI()->getRider(0)->getMetrix();
        int total = metrix->getTotals().TotalPoints;
        if (points != 0) {
            metrix->evSplitPoints(total - points);
        }
        uiTrackProgress++;
    }
    return true;
}
#endif

INCLUDE_ASM("main/gamemodehandler", init__15cGMDebugHandler);
#ifdef SKIP_ASM
// Starts a single heat event against newRace.iNumberAI riders in a random line-up: the human rider keeps its own
// character and the others come from a shuffled 0-9 list that skips it (devvy: cGMDebugHandler_init).
void cGMDebugHandler::init()
{
    cBE::getBE()->getInterface(kInt_Newrace);
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cGameModeHandler::pManager->iHeatNum = 1;
    cGameModeHandler::pManager->bIsLastHeat = true;
    cGameModeHandler::pManager->iNumberAI = cBENewRaceInterface::newRace.iNumberAI;
    cGameModeHandler::pManager->iSimAI = 0;
    int human = players->getHumanRider(false);
    int character = players->getRiderCharID(human);
    int line[10];
    for (int i = 0; i < 10; i++) {
        line[i] = i;
    }
    mixArray(line, 10);
    int j = 0;
    int* next = line;
    for (; j < 10; j++) {
        if (j != human) {
            int charId = *next;
            if (charId == character) {
                next++;
                charId = *next;
            }
            cGameModeHandler::pManager->iCharacters[j] = charId;
            next++;
        } else {
            cGameModeHandler::pManager->iCharacters[j] = character;
        }
    }
    cleanRiderRanksPoints();
    cGameModeHandler::pManager->iNextLocation = -1;
    cGameModeHandler::pManager->iNextHeat = 1;
    cGameModeHandler::pManager->uiTimeLimit = 0;
    cGameModeHandler::pManager->uiPointTarget = 0;
    cGameModeHandler::pManager->bIsEventDone = false;
    cGameModeHandler::pManager->Unknown84 = 0;
    cGameModeHandler::pManager->bIsTimedEvent = false;
    cGameModeHandler::pManager->bHasPointTarget = false;
    cGameModeHandler::pManager->Unknown90 = 0;
    cGameModeHandler::pManager->iRestoreHeat = 1;
    cGameModeHandler::pManager->Unknown94 = 0;
}
#endif
