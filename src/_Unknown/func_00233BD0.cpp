#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_00233BD0", writeToReplayFrame__15cGFEndWaitStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFEndWaitState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
}
#endif
