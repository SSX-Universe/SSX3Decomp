#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_00236B90", readFromReplayFrame__21cGFTransportWaitStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFTransportWaitState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
}
#endif
