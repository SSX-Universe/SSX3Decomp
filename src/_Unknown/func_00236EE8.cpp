#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_00236EE8", readFromReplayFrame__17cGFPostEventStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFPostEventState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
}
#endif
