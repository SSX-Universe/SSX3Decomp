#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_00234DE0", writeToReplayFrame__12cGFGateStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFGateState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
}
#endif
