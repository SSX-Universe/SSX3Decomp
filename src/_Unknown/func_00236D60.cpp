#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_00236D60", writeToReplayFrame__16cGFPreEventStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFPreEventState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
}
#endif
