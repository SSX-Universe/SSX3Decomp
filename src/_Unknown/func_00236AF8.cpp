#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_00236AF8", writeToReplayFrame__19cGFSectionLoadStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFSectionLoadState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
}
#endif
