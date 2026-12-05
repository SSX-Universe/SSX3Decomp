#include "common.h"
#include "be/beintscore.h"
#include "be/be.h"
#include "string.h"
#include "main/gamemodeman.h"
#include "main/gamemode.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "ai/ai.h"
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
    cGameModeMan* manager = D_004A2C70;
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
    memset(D_004A2C70->iCheatCharacters, 0, sizeof(D_004A2C70->iCheatCharacters));
    unknownSlot5();
}
#endif

INCLUDE_ASM("main/gamemodehandler", func_00238D30);

INCLUDE_ASM("main/gamemodehandler", func_00238DA8);

INCLUDE_ASM("main/gamemodehandler", init__19cGMFreestyleHandler);

INCLUDE_ASM("main/gamemodehandler", raceFinish__19cGMFreestyleHandleri);

INCLUDE_ASM("main/gamemodehandler", riderCheckpointHit__19cGMFreestyleHandlerii);
#ifdef SKIP_ASM
// In timed freestyle events a checkpoint adds checkpoint seconds to the time limit; false once the limit has
// run out. The PSP reads the AI tick first too (and asserts it is not negative).
bool cGMFreestyleHandler::riderCheckpointHit(int aiIndex, int checkpoint)
{
    cGameModeMan* gm = D_004A2C70;
    if (gm->iCurrentGameEvent == 1) {
        int tick = SSXApp->getGame()->getAI()->getAITick();
        gm->uiTimeLimit += checkpoint * 60;
        if (gm->uiTimeLimit < tick) {
            return false;
        }
        return true;
    }
    return true;
}
#endif

INCLUDE_ASM("main/gamemodehandler", func_00239938);

INCLUDE_ASM("main/gamemodehandler", func_00239AA0);

INCLUDE_ASM("main/gamemodehandler", getHeatScore__19cGMFreestyleHandlerii);
#ifdef SKIP_ASM
// Heats that haven't been run yet score 0.
int cGMFreestyleHandler::getHeatScore(int aiIndex, int heat)
{
    if (D_004A2C70->iHeatNum < heat) {
        return 0;
    }
    return uiScore[heat][aiIndex];
}
#endif

INCLUDE_ASM("main/gamemodehandler", writeToReplayFrame__19cGMFreestyleHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGMFreestyleHandler::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(uiScore), 0xA0);
}
#endif

INCLUDE_ASM("main/gamemodehandler", readFromReplayFrame__19cGMFreestyleHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGMFreestyleHandler::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(uiScore), 0xA0);
}
#endif

INCLUDE_ASM("main/gamemodehandler", init__17cGMMPSlopeHandler);
#ifdef SKIP_ASM
void cGMMPSlopeHandler::init()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    D_004A2C70->bIsEventDone = false;
    D_004A2C70->Unknown84 = 0;
    D_004A2C70->Unknown94 = 0;
    D_004A2C70->Unknown90 = 0;
    D_004A2C70->bAreResultsLocked = false;
    D_004A2C70->iNumberAI = 0;
    D_004A2C70->iSimAI = 0;
    D_004A2C70->bIsLastHeat = true;
    D_004A2C70->iLocation = -1;
    D_004A2C70->iNextLocation = -1;
    D_004A2C70->iHeatNum = 3;
    D_004A2C70->iNextHeat = 3;
    D_004A2C70->iRestoreHeat = 3;
    D_004A2C70->bIsTimedEvent = true;
    D_004A2C70->uiTimeLimit = race->getTimeLimit(3) * 60;
    D_004A2C70->uiPointTarget = 0;
    D_004A2C70->bHasPointTarget = false;
    memset(D_004A2C70->iCharacters, -1, sizeof(D_004A2C70->iCharacters));
    cleanRiderRanksPoints();
    D_004A2C70->iCharacters[0] = players->getPlayerCharID(0);
    D_004A2C70->iCharacters[1] = players->getPlayerCharID(1);
    D_004A2C70->iCheatCharacters[0] = players->getPlayerCheatCharID(0);
    D_004A2C70->iCheatCharacters[1] = players->getPlayerCheatCharID(1);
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
        D_005366A8[aiIndex] = 1;
    } else {
        cGameModeMan::uiFinalScores[aiIndex] = stats.TotalPoints;
        D_005366A8[aiIndex] = 0;
    }
    if (ai->isRaceFinished()) {
        D_004A2C70->bAreResultsLocked = true;
        D_004A2C70->Unknown84 = 1;
        D_004A2C70->sortScores(2);
        if (D_00536730[aiIndex] > 0) {
            SSXApp->Game->getAI()->getRider(aiIndex)->Unknown100 = 0;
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
    if (D_004A2C70->iCurrentGameEvent == 1) {
        if (D_004A2C70->uiTimeLimit < static_cast<unsigned int>(SSXApp->Game->getAI()->getAITick())) {
            return false;
        }
        D_004A2C70->uiTimeLimit += checkpoint * 60;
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
        int rider = D_00536708[i];
        if (rider != human) {
            int id = D_004A2C70->iCheatCharacters[rider];
            if (id == 0) {
                id = D_004A2C70->iCharacters[rider];
            }
            *slots++ = id;
        }
    }
}

// Rounds 1 to 3 are the qualifier, the semifinal and the final.
void cGMRaceHandler::init()
{
    D_004A2C70->bAreResultsLocked = false;
    D_004A2C70->iHeatNum = D_004A2C70->iNextHeat;
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    int singleEvent = race->getGamePath();
    if (singleEvent != 0 && D_004A2C70->iHeatNum != 3) {
        D_004A2C70->iHeatNum = 3;
        bHeat3Ready = 0;
    }
    D_004A2C70->uiPointTarget = 0;
    D_004A2C70->bHasPointTarget = false;
    switch (D_004A2C70->iHeatNum) {
    case 0:
    case 1:
        D_004A2C70->bIsLastHeat = false;
        D_004A2C70->iHeatNum = 1;
        D_004A2C70->iSimAI = 0;
        D_004A2C70->iNumberAI = 5;
        if (D_004A2C70->Unknown84 == 1) {
            func_0023A4F0();
            func_0023A668();
        }
        memset(uiTime, 9, sizeof(uiTime));
        unknownSlot5();
        D_004A2C70->iNextLocation = -1;
        D_004A2C70->iNextHeat = 1;
        D_004A2C70->iRestoreHeat = 1;
        D_004A2C70->uiTimeLimit = 0;
        D_004A2C70->bIsEventDone = false;
        D_004A2C70->Unknown84 = 0;
        D_004A2C70->bIsTimedEvent = false;
        D_004A2C70->Unknown90 = 1;
        D_004A2C70->Unknown94 = 0;
        bHeat2Ready = 0;
        bHeat3Ready = 0;
        break;
    case 2:
        D_004A2C70->bIsLastHeat = false;
        D_004A2C70->iNumberAI = 5;
        D_004A2C70->iSimAI = 0;
        if (bHeat2Ready == 0) {
            int human = players->getHumanRider(false);
            iHeatRoster[1][0] = players->getRiderCharID(human);
            addQualifiers(&iHeatRoster[1][1], human);
            func_0023A668();
        }
        D_004A2C70->iNextLocation = -1;
        D_004A2C70->iNextHeat = 2;
        D_004A2C70->iRestoreHeat = 2;
        memset(cGameModeMan::uiFinalScores, 9, sizeof(cGameModeMan::uiFinalScores));
        memset(D_00536730, 0, 40);
        memset(uiTime[1], 9, sizeof(uiTime[1]));
        D_004A2C70->uiTimeLimit = 0;
        D_004A2C70->bIsEventDone = false;
        D_004A2C70->Unknown84 = 0;
        D_004A2C70->bIsTimedEvent = false;
        D_004A2C70->Unknown90 = 0;
        D_004A2C70->Unknown94 = 0;
        bHeat2Ready = 1;
        bHeat3Ready = 0;
        break;
    case 3:
        D_004A2C70->iNumberAI = 5;
        D_004A2C70->iSimAI = 0;
        D_004A2C70->bIsLastHeat = true;
        if (bHeat3Ready == 0) {
            if (singleEvent != 0) {
                func_0023A4F0();
                D_004A2C70->iHeatNum = 1;
                func_0023A668();
                D_004A2C70->iHeatNum = 3;
                memset(uiTime, 9, sizeof(uiTime));
                unknownSlot5();
            } else {
                int human = players->getHumanRider(false);
                iHeatRoster[2][0] = players->getRiderCharID(human);
                iHeatRoster[2][1] = race->getRival();
                addQualifiers(&iHeatRoster[2][2], human);
                func_0023A668();
            }
        }
        D_004A2C70->iNextLocation = -1;
        D_004A2C70->iNextHeat = 3;
        D_004A2C70->iRestoreHeat = 3;
        memset(cGameModeMan::uiFinalScores, 9, sizeof(cGameModeMan::uiFinalScores));
        memset(D_00536730, 9, 40);
        memset(uiTime[2], 9, sizeof(uiTime[2]));
        D_004A2C70->uiTimeLimit = 0;
        D_004A2C70->bIsEventDone = false;
        D_004A2C70->Unknown84 = 0;
        D_004A2C70->bIsTimedEvent = false;
        D_004A2C70->Unknown90 = 0;
        D_004A2C70->Unknown94 = 0;
        bHeat3Ready = 1;
        bHeat2Ready = 0;
        break;
    }
}
#endif

INCLUDE_ASM("main/gamemodehandler", func_0023A4F0__14cGMRaceHandler);
#ifdef SKIP_ASM
void cGMRaceHandler::func_0023A4F0()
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
    func_0023C770(roster, 10);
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

INCLUDE_ASM("main/gamemodehandler", func_0023A668__14cGMRaceHandler);
#ifdef SKIP_ASM
void cGMRaceHandler::func_0023A668()
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int human = players->getHumanRider(false);
    int humanChar = players->getRiderCharID(human);
    int humanCheat = players->getRiderCheatCharID(human);
    int heat = (D_004A2C70->iHeatNum - 1) >? 0; // g++ max operator
    for (int i = 0; i < 6; i++) {
        int character = iHeatRoster[heat][i];
        if (character >= 10) {
            D_004A2C70->iCheatCharacters[i] = character;
            character = humanChar;
        } else {
            D_004A2C70->iCheatCharacters[i] = 0;
        }
        D_004A2C70->iCharacters[i] = character;
        if (i == human) {
            D_004A2C70->iCheatCharacters[i] = humanCheat;
        }
    }
}
#endif

INCLUDE_ASM("main/gamemodehandler", raceFinish__14cGMRaceHandleri);

INCLUDE_ASM("main/gamemodehandler", riderGateHit__14cGMRaceHandlerii);
#ifdef SKIP_ASM
void cGMRaceHandler::riderGateHit(int aiIndex, int gate)
{
}
#endif

INCLUDE_ASM("main/gamemodehandler", writeToReplayFrame__14cGMRaceHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
// Saves the whole object, vtable pointer included.
void cGMRaceHandler::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write((const char*)this, sizeof(cGMRaceHandler));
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
    D_004A2C70->iCurrentGamePath = 2;
    D_004A2C70->Unknown94 = 0;
    D_004A2C70->Unknown90 = 0;
    D_004A2C70->bAreResultsLocked = false;
    D_004A2C70->bIsLastHeat = true;
    D_004A2C70->bIsTimedEvent = false;
    D_004A2C70->iCurrentGameEvent = 0;
    D_004A2C70->iHeatNum = 3;
    D_004A2C70->iNextHeat = 3;
    D_004A2C70->iRestoreHeat = 3;
    D_004A2C70->iNextLocation = -1;
    D_004A2C70->iNumberAI = 4;
    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
    if (network->getIsNetworkGame()) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        D_004A2C70->iNumberAI = race->getAIRiders_Num();
    }
    D_004A2C70->iSimAI = 0;
    D_004A2C70->bIsEventDone = false;
    D_004A2C70->uiTimeLimit = 0;
    D_004A2C70->uiPointTarget = 0;
    D_004A2C70->bHasPointTarget = false;
    memset(uiTime, 9, sizeof(uiTime));
    unknownSlot5();
    D_004A2C70->iCharacters[0] = players->getPlayerCharID(0);
    D_004A2C70->iCharacters[1] = players->getPlayerCharID(1);
    D_004A2C70->iCheatCharacters[0] = players->getPlayerCheatCharID(0);
    D_004A2C70->iCheatCharacters[1] = players->getPlayerCheatCharID(1);
    if (D_004A2C70->Unknown84 == 1) {
        generateAIRiders();
    }
    D_004A2C70->Unknown84 = 0;
}
#endif

INCLUDE_ASM("main/gamemodehandler", raceFinish__13cGMCommonBasei);
#ifdef SKIP_ASM
// A rider who didn't finish gets 100 minutes (in ticks). Once the race is over, the riders still on the course
// get estimated times.
void cGMCommonBase::raceFinish(int aiIndex)
{
    cAI* ai = SSXApp->Game->getAI();
    if (!ai->isRaceFinished() || !ai->getRider(aiIndex)->isComputer()) {
        if (SSXApp->Game->getAI()->getRider(aiIndex)->getDidNotFinish()) {
            cGameModeMan::uiFinalScores[aiIndex] = uiTime[aiIndex] = 360000;
            D_005366A8[aiIndex] = 1;
        } else {
            int finishTick = ai->getRider(aiIndex)->FinishTick;
            uiTime[aiIndex] = finishTick;
            cGameModeMan::uiFinalScores[aiIndex] = finishTick;
            D_005366A8[aiIndex] = 0;
        }
    }
    if (ai->isRaceFinished()) {
        for (int i = 0; i < D_004A2C70->iNumberAI + 2; i++) {
            bool finished = ai->getRider(i)->PostFinishSec >= 0.0f;
            if (!finished && i != aiIndex) {
                uiTime[i] = ai->getRider(i)->estimateFinishTick();
            }
            cGameModeMan::uiFinalScores[i] = uiTime[i];
        }
        D_004A2C70->sortTimes(10);
        if (D_00536730[aiIndex] >= 3) {
            SSXApp->Game->getAI()->getRider(aiIndex)->Unknown100 = 0;
        }
        D_004A2C70->bAreResultsLocked = true;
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
    func_0023C770(order, 10);
    int slot = 2;
    for (i = 0; i < 10; i++) {
        if (order[i] != D_004A2C70->iCharacters[0] && order[i] != D_004A2C70->iCharacters[1]) {
            if (slot >= 10) {
                break;
            }
            D_004A2C70->iCharacters[slot] = order[i];
            D_004A2C70->iCheatCharacters[slot] = 0;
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
    D_004A2C70->iHeatNum = 1;
    D_004A2C70->bIsLastHeat = true;
    D_004A2C70->iNumberAI = 0;
    D_004A2C70->iSimAI = 0;
    memset(D_004A2C70->iCharacters, -1, sizeof(D_004A2C70->iCharacters));
    D_004A2C70->iCharacters[players->getHumanRider(false)] = players->getRiderCharID(players->getHumanRider(false));
    cleanRiderRanksPoints();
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
    D_004A2C70->bAreResultsLocked = true;
}
#endif

INCLUDE_ASM("main/gamemodehandler", init__14cGMTimeHandler);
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

INCLUDE_ASM("main/gamemodehandler", raceFinish__14cGMTimeHandleri);
#ifdef SKIP_ASM
// 1 for a rider who didn't finish.
extern int D_005366A8[10];
// A finisher's medal: 0, 1 or 2.
extern int D_00536730[10];

void cGMTimeHandler::raceFinish(int aiIndex)
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cGameModeMan::uiFinalScores[aiIndex] = SSXApp->getGame()->getAI()->getRider(aiIndex)->FinishTick;
    D_004A2C70->bAreResultsLocked = true;
    if (SSXApp->getGame()->getAI()->getRider(aiIndex)->DidNotFinish) {
        cGameModeMan::uiFinalScores[aiIndex] = 360000;
        SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 0;
        D_004A2C70->iNextHeat = 1;
        D_005366A8[aiIndex] = 1;
    } else if (cGameModeMan::uiFinalScores[aiIndex] > uiTimeToBeat) {
        SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 0;
        D_004A2C70->iNextHeat = 1;
        D_005366A8[aiIndex] = 0;
    } else {
        SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 1;
        D_004A2C70->Unknown84 = 1;
        unsigned int gold = race->getPeakGoal(static_cast<eBEGameEvent>(D_004A2C70->iCurrentGameEvent), 2) * 60;
        unsigned int silver = race->getPeakGoal(static_cast<eBEGameEvent>(D_004A2C70->iCurrentGameEvent), 1) * 60;
        if (cGameModeMan::uiFinalScores[aiIndex] <= gold) {
            D_00536730[aiIndex] = 0;
        } else if (cGameModeMan::uiFinalScores[aiIndex] <= silver) {
            D_00536730[aiIndex] = 1;
        } else {
            D_00536730[aiIndex] = 2;
        }
    }
}
#endif

INCLUDE_ASM("main/gamemodehandler", riderCheckpointHit__14cGMTimeHandlerii);
#ifdef SKIP_ASM
// Locations 17-21 have split points. The two-step test is what retail needs (a single range test folds).
static inline bool isFrom17(int location) { return location >= 17; }
static inline bool isBefore22(int location) { return location < 22; }
static inline bool hasSplitPoints(int location)
{
    return isFrom17(location) && isBefore22(location);
}

bool cGMTimeHandler::riderCheckpointHit(int aiIndex, int checkpoint)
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

INCLUDE_ASM("main/gamemodehandler", raceFinish__19cGMRivalTimeHandleri);
#ifdef SKIP_ASM
// 1 for a rider who didn't finish.
extern int D_005366A8[10];
// A finisher's medal: 0, 1 or 2.
extern int D_00536730[10];

// Records the rider's time (360000 for a rider who didn't finish), then, once the race is over and a human has
// finished, sorts the times and decides whether the rider celebrates.
void cGMRivalTimeHandler::raceFinish(int aiIndex)
{
    if (!SSXApp->getGame()->getAI()->isRaceFinished() || !SSXApp->getGame()->getAI()->getRider(aiIndex)->isComputer()) {
        if (SSXApp->getGame()->getAI()->getRider(aiIndex)->DidNotFinish) {
            cGameModeMan::uiFinalScores[aiIndex] = 360000;
            D_005366A8[aiIndex] = 1;
        } else {
            cGameModeMan::uiFinalScores[aiIndex] = SSXApp->getGame()->getAI()->getRider(aiIndex)->FinishTick;
            D_005366A8[aiIndex] = 0;
        }
    }
    if (SSXApp->getGame()->getAI()->isRaceFinished() && SSXApp->getGame()->getAI()->getRider(aiIndex)->isHuman()) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        if (race->getGamePath() == 2) {
            D_004A2C70->sortTimes(10);
            D_004A2C70->bAreResultsLocked = true;
            int winner = 1;
            if (cGameModeMan::uiFinalScores[0] < cGameModeMan::uiFinalScores[1]) {
                winner = 0;
            }
            if (aiIndex != winner) {
                SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 0;
            }
        } else {
            for (int i = 0; i < D_004A2C70->iNumberAI + 1; i++) {
                if (!SSXApp->getGame()->getAI()->getRider(i)->isPastFinishLine()) {
                    cGameModeMan::uiFinalScores[i] = SSXApp->getGame()->getAI()->getRider(i)->estimateFinishTick();
                }
            }
            int human = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                            ->getHumanRider(false);
            D_004A2C70->bAreResultsLocked = true;
            D_004A2C70->sortTimes(10);
            if (D_00536730[human] == 0 && !SSXApp->getGame()->getAI()->getRider(aiIndex)->DidNotFinish) {
                SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 1;
                D_004A2C70->Unknown84 = 1;
                D_004A2C70->iRestoreHeat = D_004A2C70->iNextHeat;
                D_004A2C70->iNextHeat = 0;
            } else {
                SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 0;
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
    D_004A2C70->iHeatNum = 1;
    D_004A2C70->iNumberAI = 1;
    D_004A2C70->iSimAI = 0;
    D_004A2C70->iLocation = -1;
    D_004A2C70->iNextLocation = -1;
    D_004A2C70->iNextHeat = 1;
    D_004A2C70->iRestoreHeat = D_004A2C70->iNextHeat;
    D_004A2C70->uiTimeLimit = race->getTimeLimit(D_004A2C70->iHeatNum) * 60;
    D_004A2C70->uiPointTarget = 0;
    D_004A2C70->bIsEventDone = false;
    D_004A2C70->Unknown84 = 0;
    D_004A2C70->bIsTimedEvent = true;
    D_004A2C70->bHasPointTarget = false;
    D_004A2C70->Unknown90 = 0;
    D_004A2C70->Unknown94 = 0;
    D_004A2C70->bIsLastHeat = true;
    D_004A2C70->bAreResultsLocked = false;
    cleanRiderRanksPoints();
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

INCLUDE_ASM("main/gamemodehandler", raceFinish__20cGMRivalPointHandleri);
#ifdef SKIP_ASM
// 1 for a rider who didn't finish.
extern int D_005366A8[10];
// A finisher's medal: 0, 1 or 2.
extern int D_00536730[10];

void cGMRivalPointHandler::raceFinish(int aiIndex)
{
    if (SSXApp->getGame()->getAI()->getRider(aiIndex)->DidNotFinish) {
        cGameModeMan::uiFinalScores[aiIndex] = 0;
        D_005366A8[aiIndex] = 1;
    } else {
        tRiderStats totals = SSXApp->getGame()->getAI()->getRider(aiIndex)->getMetrix()->getTotals();
        D_005366A8[aiIndex] = 0;
        cGameModeMan::uiFinalScores[aiIndex] = totals.TotalPoints;
    }
    if (SSXApp->getGame()->getAI()->isRaceFinished()) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        if (race->getGamePath() == 2) {
            D_004A2C70->sortScores(2);
            D_004A2C70->bAreResultsLocked = true;
            int winner = 1;
            if (cGameModeMan::uiFinalScores[0] > cGameModeMan::uiFinalScores[1]) {
                winner = 0;
            }
            if (aiIndex != winner) {
                SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 0;
            }
        } else {
            for (int i = 0; i < D_004A2C70->iNumberAI + 1; i++) {
                if (!SSXApp->getGame()->getAI()->getRider(i)->isPastFinishLine()) {
                    cGameModeMan::uiFinalScores[i] = SSXApp->getGame()->getAI()->getRider(i)->estimateFinishScore();
                }
            }
            int human = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                            ->getHumanRider(false);
            D_004A2C70->bAreResultsLocked = true;
            D_004A2C70->sortScores(2);
            if (D_00536730[human] == 0 && !SSXApp->getGame()->getAI()->getRider(aiIndex)->DidNotFinish) {
                SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 1;
                D_004A2C70->Unknown84 = 1;
                D_004A2C70->iRestoreHeat = D_004A2C70->iNextHeat;
                D_004A2C70->iNextHeat = 0;
            } else {
                SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 0;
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

INCLUDE_ASM("main/gamemodehandler", raceFinish__15cGMPointHandleri);
#ifdef SKIP_ASM
// 1 for a rider who didn't finish.
extern int D_005366A8[10];
// A finisher's medal: 0, 1 or 2.
extern int D_00536730[10];

void cGMPointHandler::raceFinish(int aiIndex)
{
    tRiderStats totals = SSXApp->getGame()->getAI()->getRider(aiIndex)->getMetrix()->getTotals();
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (SSXApp->getGame()->getAI()->getRider(aiIndex)->DidNotFinish) {
        cGameModeMan::uiFinalScores[aiIndex] = 0;
        D_004A2C70->iNextHeat = 1;
        SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 0;
        D_005366A8[aiIndex] = 1;
    } else if (totals.TotalPoints < static_cast<int>(D_004A2C70->uiPointTarget)) {
        SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 0;
        cGameModeMan::uiFinalScores[aiIndex] = totals.TotalPoints;
        D_004A2C70->iNextHeat = 1;
        D_005366A8[aiIndex] = 0;
    } else {
        int gold = race->getPeakGoal(static_cast<eBEGameEvent>(D_004A2C70->iCurrentGameEvent), 2) * 100;
        int silver = race->getPeakGoal(static_cast<eBEGameEvent>(D_004A2C70->iCurrentGameEvent), 1) * 100;
        SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 1;
        cGameModeMan::uiFinalScores[aiIndex] = totals.TotalPoints;
        D_004A2C70->Unknown84 = 1;
        if (totals.TotalPoints >= gold) {
            D_00536730[aiIndex] = 0;
        } else if (totals.TotalPoints >= silver) {
            D_00536730[aiIndex] = 1;
        } else {
            D_00536730[aiIndex] = 2;
        }
    }
    D_004A2C70->bAreResultsLocked = true;
}
#endif

INCLUDE_ASM("main/gamemodehandler", riderCheckpointHit__15cGMPointHandlerii);
#ifdef SKIP_ASM
// hasSplitPoints is defined above riderCheckpointHit__14cGMTimeHandlerii.
bool cGMPointHandler::riderCheckpointHit(int aiIndex, int checkpoint)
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
