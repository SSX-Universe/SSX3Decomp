#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_00236B18", readFromReplayFrame__19cGFSectionLoadStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFSectionLoadState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
}
#endif
