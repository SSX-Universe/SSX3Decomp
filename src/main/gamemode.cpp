#include "common.h"
#include <stdlib.h>
#include <string.h>
#include "main/gamemode.h"
#include "main/gamemodeman.h"
#include "replay/frameptr.h"
#include "be/beintnewrace.h"
#include "be/be.h"
#include "bx/bxutil.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"
#include "be/beintscore.h"
#include "be/beintreward.h"
#include "be/belibrary.h"
#include "bx/memman.h"
#include "main/gamestate.h"

cGame* cGameState::mpGame = 0;
cGameModeMan* cGameModeMan::instance = 0;

unsigned int cGameModeMan::uiFinalScores[10];
cGameModeHandler* cGameModeMan::aHandler[10];
bool cGameModeMan::bDidNotFinish[10];
bool cGameModeMan::bGiveUp[6];
int cGameModeMan::iCharRank[10];
int cGameModeMan::iRanking[10];

INCLUDE_ASM("main/gamemode", GMsrand__FUi);
#ifdef SKIP_ASM
void GMsrand(unsigned int seed)
{
    GMrandom.seed(seed);
}
#endif

INCLUDE_ASM("main/gamemode", GMrand__Fv);
#ifdef SKIP_ASM
unsigned int GMrand()
{
    return GMrandom.random();
}
#endif

INCLUDE_ASM("main/gamemode", getGM__12cGameModeMan);
#ifdef SKIP_ASM
// Makes the manager and its mode handlers the first time. Some handlers are made by repeated checks, as in the
// PSP build (which repeats the freestyle one four times); a repeat only allocates if the one before failed.
cGameModeMan* cGameModeMan::getGM()
{
    if (!instance) {
        instance = new ("GameModeMan", 0, 0) cGameModeMan;
        memset(aHandler, 0, sizeof(aHandler));
        if (!aHandler[0]) {
            aHandler[0] = new ("GM Handler", 0, 0) cGMFreestyleHandler;
        }
        if (!aHandler[0]) {
            aHandler[0] = new ("GM Handler", 0, 0) cGMFreestyleHandler;
        }
        if (!aHandler[0]) {
            aHandler[0] = new ("GM Handler", 0, 0) cGMFreestyleHandler;
        }
        if (!aHandler[1]) {
            aHandler[1] = new ("GM Handler", 0, 0) cGMRaceHandler;
        }
        if (!aHandler[2]) {
            aHandler[2] = new ("GM Handler", 0, 0) cGMFreerideHandler;
        }
        if (!aHandler[5]) {
            aHandler[5] = new ("GM Handler", 0, 0) cGMRivalTimeHandler;
        }
        if (!aHandler[4]) {
            aHandler[4] = new ("GM Handler", 0, 0) cGMTimeHandler;
        }
        if (!aHandler[4]) {
            aHandler[4] = new ("GM Handler", 0, 0) cGMTimeHandler;
        }
        if (!aHandler[4]) {
            aHandler[4] = new ("GM Handler", 0, 0) cGMTimeHandler;
        }
        if (!aHandler[6]) {
            aHandler[6] = new ("GM Handler", 0, 0) cGMRivalPointHandler;
        }
        if (!aHandler[7]) {
            aHandler[7] = new ("GM Handler", 0, 0) cGMPointHandler;
        }
        if (!aHandler[7]) {
            aHandler[7] = new ("GM Handler", 0, 0) cGMPointHandler;
        }
        if (!aHandler[7]) {
            aHandler[7] = new ("GM Handler", 0, 0) cGMPointHandler;
        }
        if (!aHandler[8]) {
            aHandler[8] = new ("GM Handler", 0, 0) cGMMPRaceHandler;
        }
        if (!aHandler[9]) {
            aHandler[9] = new ("GM Handler", 0, 0) cGMMPSlopeHandler;
        }
        if (!aHandler[9]) {
            aHandler[9] = new ("GM Handler", 0, 0) cGMMPSlopeHandler;
        }
        if (!aHandler[9]) {
            aHandler[9] = new ("GM Handler", 0, 0) cGMMPSlopeHandler;
        }
        if (!aHandler[5]) {
            aHandler[5] = new ("GM Handler", 0, 0) cGMRivalTimeHandler;
        }
        if (!aHandler[6]) {
            aHandler[6] = new ("GM Handler", 0, 0) cGMRivalPointHandler;
        }
        cGameModeHandler::pManager = instance;
        instance->iCurrentGameEvent = -1;
        instance->iHeatNum = 0;
        instance->iCurrModeHandler = 0;
        instance->bIsEventDone = false;
    }
    return instance;
}
#endif

INCLUDE_ASM("main/gamemode", purgeGM__12cGameModeMan);
#ifdef SKIP_ASM
void cGameModeMan::purgeGM()
{
    for (int i = 0; i < 10; i++) {
        delete aHandler[i];
    }
    delete instance;
    instance = 0;
}
#endif

INCLUDE_RODATA("main/gamemode", D_0047C0A8);

INCLUDE_RODATA("main/gamemode", D_0047C0B8);

INCLUDE_ASM("main/gamemode", initGameMode__12cGameModeMani);
#ifdef SKIP_ASM
// Game path 2 has its own handlers.
void cGameModeMan::initGameMode(int iBEGameEvent)
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    aHandler[iCurrModeHandler]->purge();
    iCurrentGameEvent = iBEGameEvent;
    iCurrentGamePath = newRace->getGamePath();
    if (iCurrentGamePath == 2) {
        switch (iBEGameEvent) {
        case 0:
            iCurrModeHandler = 8;
            break;
        case 1:
            iCurrModeHandler = 9;
            break;
        case 3:
            iCurrModeHandler = 9;
            break;
        case 2:
            iCurrModeHandler = 9;
            break;
        case 4:
            iCurrModeHandler = 5;
            break;
        case 5:
            iCurrModeHandler = 6;
            break;
        default:
            iCurrModeHandler = 8;
            break;
        }
    } else {
        switch (iBEGameEvent) {
        case 1:
        case 2:
        case 3:
            iCurrModeHandler = 0;
            break;
        case 0:
            iCurrModeHandler = 1;
            break;
        case 12:
            iCurrModeHandler = 2;
            break;
        case 4:
            iCurrModeHandler = 5;
            break;
        case 6:
            iCurrModeHandler = 4;
            break;
        case 7:
            iCurrModeHandler = 4;
            break;
        case 8:
            iCurrModeHandler = 4;
            break;
        case 5:
            iCurrModeHandler = 6;
            break;
        case 9:
        case 10:
        case 11:
            iCurrModeHandler = 7;
            break;
        }
    }
    Unknown84 = 1;
    restartHeat();
}
#endif

INCLUDE_ASM("main/gamemode", riderDNF__12cGameModeMani);
#ifdef SKIP_ASM
void cGameModeMan::riderDNF(int rider)
{
    cGameModeMan::iRanking[rider] = -1;
}
#endif

INCLUDE_ASM("main/gamemode", restartHeat__12cGameModeMan);
#ifdef SKIP_ASM
// Starts the current mode's heat over: nobody has given up yet.
void cGameModeMan::restartHeat()
{
    aHandler[iCurrModeHandler]->init();
    for (int i = 0; i < 6; i++) {
        bGiveUp[i] = false;
    }
}
#endif

INCLUDE_ASM("main/gamemode", restorePreviousHeat__12cGameModeMan);
#ifdef SKIP_ASM
void cGameModeMan::restorePreviousHeat()
{
    iNextHeat = iRestoreHeat;
}
#endif

INCLUDE_ASM("main/gamemode", raceFinish__12cGameModeManiPC11tRiderStats);
#ifdef SKIP_ASM

// Passes the finish to the mode's handler; outside replays (and only at locations up to 16), records the rider's
// stats and score, gives the conquest award when the player first conquers the mountain, and ranks the rider
// once the results are locked.
void cGameModeMan::raceFinish(int iRider, const tRiderStats* pRiderStats)
{
    aHandler[iCurrModeHandler]->raceFinish(iRider);
    if (static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID
        >= kLOCATION_HUB_A) {
        return;
    }
    tReplayState state = SSXApp->getGame()->getReplay()->State;
    bool playingBack = state != kGameRecording && state < kPreRace;
    if (playingBack) {
        return;
    }
    cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    unsigned int finalScore = uiFinalScores[iRider];
    score->processEventRiderStats(iRider, pRiderStats, finalScore);
    if (iRider == 0) {
        int profile = cBELibrary::getProfileIndex(0);
        int character = cBELibrary::getCharacterID(0);
        cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
        // Retail passes the profile index where isAwardReceived expects the character.
        if (reward->isMountainConquered(profile, character) && !reward->isAwardReceived(profile, profile, 0)) {
            reward->awardUser(profile, character, 0);
        }
    }
    if (bAreResultsLocked) {
        score->processRiderRanking(iRider, cGameModeMan::iRanking[iRider], finalScore);
    }
}
#endif

INCLUDE_ASM("main/gamemode", riderCheckpointHit__12cGameModeManii);
#ifdef SKIP_ASM
bool cGameModeMan::riderCheckpointHit(int iRider, int iSecsAdded)
{
    return aHandler[iCurrModeHandler]->riderCheckpointHit(iRider, iSecsAdded);
}
#endif

INCLUDE_ASM("main/gamemode", riderGateHit__12cGameModeManii);
#ifdef SKIP_ASM
void cGameModeMan::riderGateHit(int iRider, int iGateID)
{
    aHandler[iCurrModeHandler]->riderGateHit(iRider, iGateID);
}
#endif

INCLUDE_ASM("main/gamemode", getHeatScore__12cGameModeManii);
#ifdef SKIP_ASM
int cGameModeMan::getHeatScore(int iRider, int iHeat)
{
    return aHandler[iCurrModeHandler]->getHeatScore(iRider, iHeat);
}
#endif

INCLUDE_ASM("main/gamemode", writeToReplayFrame__12cGameModeManP15cReplayFramePtr);
#ifdef SKIP_ASM
// The two sort orders (PSP iRanking/iCharRank; which is which is unconfirmed). See docs/unnamed_symbols.md.
#endif
#ifdef SKIP_ASM
void cGameModeMan::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(&iCurrModeHandler), sizeof(iCurrModeHandler));
    frame->write(reinterpret_cast<const char*>(&iHeatNum), sizeof(iHeatNum));
    frame->write(reinterpret_cast<const char*>(&iCurrentGameEvent), sizeof(iCurrentGameEvent));
    frame->write(reinterpret_cast<const char*>(&iNumberAI), sizeof(iNumberAI));
    frame->write(reinterpret_cast<const char*>(&iSimAI), sizeof(iSimAI));
    frame->write(reinterpret_cast<const char*>(iCharacters), sizeof(iCharacters));
    frame->write(reinterpret_cast<const char*>(&iLocation), sizeof(iLocation));
    frame->write(reinterpret_cast<const char*>(&iNextLocation), sizeof(iNextLocation));
    frame->write(reinterpret_cast<const char*>(&iNextHeat), sizeof(iNextHeat));
    frame->write(reinterpret_cast<const char*>(cGameModeMan::iRanking), sizeof(cGameModeMan::iRanking));
    frame->write(reinterpret_cast<const char*>(cGameModeMan::iCharRank), sizeof(cGameModeMan::iCharRank));
    frame->write(reinterpret_cast<const char*>(&uiTimeLimit), sizeof(uiTimeLimit));
    frame->write(reinterpret_cast<const char*>(&uiPointTarget), sizeof(uiPointTarget));
    frame->write(reinterpret_cast<const char*>(&bIsEventDone), sizeof(bIsEventDone));
    frame->write(reinterpret_cast<const char*>(uiFinalScores), sizeof(uiFinalScores));
    frame->write(reinterpret_cast<const char*>(&Unknown84), sizeof(Unknown84));
    frame->write(reinterpret_cast<const char*>(&bIsTimedEvent), sizeof(bIsTimedEvent));
    frame->write(reinterpret_cast<const char*>(&bHasPointTarget), sizeof(bHasPointTarget));
    frame->write(reinterpret_cast<const char*>(&Unknown90), sizeof(Unknown90));
    frame->write(reinterpret_cast<const char*>(&Unknown94), sizeof(Unknown94));
    frame->write(reinterpret_cast<const char*>(&bIsLastHeat), sizeof(bIsLastHeat));
    frame->write(reinterpret_cast<const char*>(&bAreResultsLocked), sizeof(bAreResultsLocked));
    aHandler[iCurrModeHandler]->writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamemode", readFromReplayFrame__12cGameModeManP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGameModeMan::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&iCurrModeHandler), sizeof(iCurrModeHandler));
    frame->read(reinterpret_cast<char*>(&iHeatNum), sizeof(iHeatNum));
    frame->read(reinterpret_cast<char*>(&iCurrentGameEvent), sizeof(iCurrentGameEvent));
    frame->read(reinterpret_cast<char*>(&iNumberAI), sizeof(iNumberAI));
    frame->read(reinterpret_cast<char*>(&iSimAI), sizeof(iSimAI));
    frame->read(reinterpret_cast<char*>(iCharacters), sizeof(iCharacters));
    frame->read(reinterpret_cast<char*>(&iLocation), sizeof(iLocation));
    frame->read(reinterpret_cast<char*>(&iNextLocation), sizeof(iNextLocation));
    frame->read(reinterpret_cast<char*>(&iNextHeat), sizeof(iNextHeat));
    frame->read(reinterpret_cast<char*>(cGameModeMan::iRanking), sizeof(cGameModeMan::iRanking));
    frame->read(reinterpret_cast<char*>(cGameModeMan::iCharRank), sizeof(cGameModeMan::iCharRank));
    frame->read(reinterpret_cast<char*>(&uiTimeLimit), sizeof(uiTimeLimit));
    frame->read(reinterpret_cast<char*>(&uiPointTarget), sizeof(uiPointTarget));
    frame->read(reinterpret_cast<char*>(&bIsEventDone), sizeof(bIsEventDone));
    frame->read(reinterpret_cast<char*>(uiFinalScores), sizeof(uiFinalScores));
    frame->read(reinterpret_cast<char*>(&Unknown84), sizeof(Unknown84));
    frame->read(reinterpret_cast<char*>(&bIsTimedEvent), sizeof(bIsTimedEvent));
    frame->read(reinterpret_cast<char*>(&bHasPointTarget), sizeof(bHasPointTarget));
    frame->read(reinterpret_cast<char*>(&Unknown90), sizeof(Unknown90));
    frame->read(reinterpret_cast<char*>(&Unknown94), sizeof(Unknown94));
    frame->read(reinterpret_cast<char*>(&bIsLastHeat), sizeof(bIsLastHeat));
    frame->read(reinterpret_cast<char*>(&bAreResultsLocked), sizeof(bAreResultsLocked));
    aHandler[iCurrModeHandler]->readFromReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamemode", sortScores__12cGameModeMani);
#ifdef SKIP_ASM
void cGameModeMan::sortScores(int NumberOfRiders)
{
    for (int i = 0; i < 10; i++) {
        cGameModeMan::iRanking[i] = i;
        cGameModeMan::iCharRank[i] = i;
    }
    qsort(cGameModeMan::iCharRank, NumberOfRiders, sizeof(int), cmpScores);
    qsort(cGameModeMan::iRanking, NumberOfRiders, sizeof(int), cmpRanks);
}
#endif

INCLUDE_ASM("main/gamemode", sortTimes__12cGameModeMani);
#ifdef SKIP_ASM
void cGameModeMan::sortTimes(int NumberOfRiders)
{
    for (int i = 0; i < 10; i++) {
        cGameModeMan::iRanking[i] = i;
        cGameModeMan::iCharRank[i] = i;
    }
    qsort(cGameModeMan::iCharRank, NumberOfRiders, sizeof(int), cmpTimes);
    qsort(cGameModeMan::iRanking, NumberOfRiders, sizeof(int), cmpRanks);
}
#endif

