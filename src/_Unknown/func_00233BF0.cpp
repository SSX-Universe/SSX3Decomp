#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_00233BF0", readFromReplayFrame__15cGFEndWaitStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFEndWaitState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
}
#endif
