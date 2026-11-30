#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_00236D80", readFromReplayFrame__16cGFPreEventStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFPreEventState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
}
#endif
