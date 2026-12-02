#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_00236EC8", writeToReplayFrame__17cGFPostEventStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFPostEventState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
}
#endif
