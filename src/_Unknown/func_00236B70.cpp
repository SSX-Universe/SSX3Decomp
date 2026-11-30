#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_00236B70", writeToReplayFrame__21cGFTransportWaitStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFTransportWaitState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
}
#endif
