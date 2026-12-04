#include "common.h"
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

