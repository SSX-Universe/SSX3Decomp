#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_00233B90", writeToReplayFrame__11cGFEndStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFEndState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
}
#endif
