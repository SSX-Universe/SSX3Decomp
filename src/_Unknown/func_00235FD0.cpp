#include "common.h"
#include "main/gamestate.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_00235FD0", readFromReplayFrame__16cGFNextHeatStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFNextHeatState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
    frame->read(reinterpret_cast<char*>(&CurrentNextHeatState), sizeof(CurrentNextHeatState));
    frame->read(reinterpret_cast<char*>(&WaitTicks), sizeof(WaitTicks));
    frame->read(reinterpret_cast<char*>(&PlayTransport), sizeof(PlayTransport));
}
#endif
