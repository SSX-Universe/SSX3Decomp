#include "common.h"
#include <stdlib.h>
#include "main/gamemode.h"
#include "main/gamemodeman.h"
#include "replay/frameptr.h"
#include "be/beintnewrace.h"
#include "be/be.h"
#include "bx/bxutil.h"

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
void cGameModeMan::initGameMode(int gameEvent)
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    aHandler[iCurrModeHandler]->purge();
    iCurrentGameEvent = gameEvent;
    iCurrentGamePath = newRace->getGamePath();
    if (iCurrentGamePath == 2) {
        switch (gameEvent) {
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
        switch (gameEvent) {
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

INCLUDE_ASM("main/gamemode", func_002382B8);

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

INCLUDE_RODATA("main/gamemode", D_0047C128);

INCLUDE_RODATA("main/gamemode", D_0047C138);

INCLUDE_RODATA("main/gamemode", D_0047C150);

INCLUDE_RODATA("main/gamemode", D_0047C160);

INCLUDE_RODATA("main/gamemode", D_0047C178);

INCLUDE_RODATA("main/gamemode", D_0047C188);

INCLUDE_RODATA("main/gamemode", jtbl_0047C1A0);

INCLUDE_RODATA("main/gamemode", jtbl_0047C280);

INCLUDE_RODATA("main/gamemode", D_0047C360);

INCLUDE_RODATA("main/gamemode", D_0047C378);

INCLUDE_RODATA("main/gamemode", D_0047C390);

INCLUDE_RODATA("main/gamemode", D_0047C3A8);

INCLUDE_RODATA("main/gamemode", D_0047C3B8);

INCLUDE_RODATA("main/gamemode", D_0047C3D0);

INCLUDE_RODATA("main/gamemode", D_0047C3E8);

INCLUDE_RODATA("main/gamemode", D_0047C408);

INCLUDE_RODATA("main/gamemode", D_0047C420);

INCLUDE_RODATA("main/gamemode", jtbl_0047C440);

INCLUDE_RODATA("main/gamemode", D_0047C520);

INCLUDE_RODATA("main/gamemode", D_0047C538);

INCLUDE_RODATA("main/gamemode", D_0047C608);

INCLUDE_RODATA("main/gamemode", D_0047C6D8);

INCLUDE_RODATA("main/gamemode", D_0047C7A8);

INCLUDE_RODATA("main/gamemode", D_0047C878);

INCLUDE_RODATA("main/gamemode", D_0047C948);

#ifdef VERSION_US // vtable of the progressive-scan front-end state, which PAL removed
INCLUDE_RODATA("main/gamemode", D_0047CA18);
#endif

INCLUDE_RODATA("main/gamemode", _vt$16cSSXStatsObjNode);

INCLUDE_RODATA("main/gamemode", _vt$23cAIVisualEffectsObjNode);

INCLUDE_RODATA("main/gamemode", _vt$17cMCOverlayManager);

INCLUDE_RODATA("main/gamemode", _vt$15cGMPointHandler);

INCLUDE_RODATA("main/gamemode", _vt$20cGMRivalPointHandler);

INCLUDE_RODATA("main/gamemode", _vt$19cGMRivalTimeHandler);

INCLUDE_RODATA("main/gamemode", _vt$14cGMTimeHandler);

INCLUDE_RODATA("main/gamemode", _vt$18cGMFreerideHandler);

INCLUDE_RODATA("main/gamemode", D_0047CE68);

INCLUDE_RODATA("main/gamemode", D_0047CED0);

INCLUDE_RODATA("main/gamemode", _vt$14cGMRaceHandler);

INCLUDE_RODATA("main/gamemode", _vt$19cGMFreestyleHandler);

INCLUDE_ASM("main/gamemode", restorePreviousHeat__12cGameModeMan);
#ifdef SKIP_ASM
void cGameModeMan::restorePreviousHeat()
{
    iNextHeat = iRestoreHeat;
}
#endif

INCLUDE_ASM("main/gamemode", raceFinish__12cGameModeManiPC11tRiderStats);

INCLUDE_ASM("main/gamemode", riderCheckpointHit__12cGameModeManii);
#ifdef SKIP_ASM
bool cGameModeMan::riderCheckpointHit(int aiIndex, int checkpoint)
{
    return aHandler[iCurrModeHandler]->riderCheckpointHit(aiIndex, checkpoint);
}
#endif

INCLUDE_ASM("main/gamemode", riderGateHit__12cGameModeManii);
#ifdef SKIP_ASM
void cGameModeMan::riderGateHit(int aiIndex, int gate)
{
    aHandler[iCurrModeHandler]->riderGateHit(aiIndex, gate);
}
#endif

INCLUDE_ASM("main/gamemode", getHeatScore__12cGameModeManii);
#ifdef SKIP_ASM
int cGameModeMan::getHeatScore(int aiIndex, int heat)
{
    return aHandler[iCurrModeHandler]->getHeatScore(aiIndex, heat);
}
#endif

INCLUDE_ASM("main/gamemode", writeToReplayFrame__12cGameModeManP15cReplayFramePtr);
#ifdef SKIP_ASM
// The two sort orders (PSP iRanking/iCharRank; which is which is unconfirmed). See docs/unnamed_symbols.md.
extern int D_00536708[10];
extern int D_00536730[10];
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
    frame->write(reinterpret_cast<const char*>(D_00536730), sizeof(D_00536730));
    frame->write(reinterpret_cast<const char*>(D_00536708), sizeof(D_00536708));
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
    frame->read(reinterpret_cast<char*>(D_00536730), sizeof(D_00536730));
    frame->read(reinterpret_cast<char*>(D_00536708), sizeof(D_00536708));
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
void cGameModeMan::sortScores(int count)
{
    for (int i = 0; i < 10; i++) {
        D_00536730[i] = i;
        D_00536708[i] = i;
    }
    qsort(D_00536708, count, sizeof(int), cmpScores);
    qsort(D_00536730, count, sizeof(int), cmpRanks);
}
#endif

INCLUDE_ASM("main/gamemode", sortTimes__12cGameModeMani);
#ifdef SKIP_ASM
void cGameModeMan::sortTimes(int count)
{
    for (int i = 0; i < 10; i++) {
        D_00536730[i] = i;
        D_00536708[i] = i;
    }
    qsort(D_00536708, count, sizeof(int), cmpTimes);
    qsort(D_00536730, count, sizeof(int), cmpRanks);
}
#endif

