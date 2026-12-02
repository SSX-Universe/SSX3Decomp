#include "common.h"
#include "main/gamestate.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_00235F48", writeToReplayFrame__16cGFNextHeatStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFNextHeatState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
    frame->write(reinterpret_cast<const char*>(&CurrentNextHeatState), sizeof(CurrentNextHeatState));
    frame->write(reinterpret_cast<const char*>(&WaitTicks), sizeof(WaitTicks));
    frame->write(reinterpret_cast<const char*>(&PlayTransport), sizeof(PlayTransport));
}
#endif
