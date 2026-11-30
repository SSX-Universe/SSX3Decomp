#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_00233BB0", readFromReplayFrame__11cGFEndStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFEndState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
}
#endif
