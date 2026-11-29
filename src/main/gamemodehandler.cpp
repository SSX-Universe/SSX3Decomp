#include "common.h"
#include "main/gamemodeman.h"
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

INCLUDE_ASM("main/gamemodehandler", func_00239D88);

INCLUDE_ASM("main/gamemodehandler", func_00239EC8);

INCLUDE_ASM("main/gamemodehandler", func_0023A070);

INCLUDE_ASM("main/gamemodehandler", init__14cGMRaceHandler);

INCLUDE_ASM("main/gamemodehandler", func_0023A4F0);

INCLUDE_ASM("main/gamemodehandler", func_0023A668);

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

INCLUDE_ASM("main/gamemodehandler", func_0023AC88);

INCLUDE_ASM("main/gamemodehandler", raceFinish__13cGMCommonBasei);

INCLUDE_ASM("main/gamemodehandler", func_0023B038);

INCLUDE_ASM("main/gamemodehandler", func_0023B070);

INCLUDE_ASM("main/gamemodehandler", func_0023B0A8);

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

