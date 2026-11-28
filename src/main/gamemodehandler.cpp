#include "common.h"
#include "main/gamemodeman.h"
#include "replay/frameptr.h"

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

INCLUDE_ASM("main/gamemodehandler", func_0023AE00);

INCLUDE_ASM("main/gamemodehandler", func_0023B038);

INCLUDE_ASM("main/gamemodehandler", func_0023B070);

INCLUDE_ASM("main/gamemodehandler", func_0023B0A8);

INCLUDE_ASM("main/gamemodehandler", init__18cGMFreerideHandler);

