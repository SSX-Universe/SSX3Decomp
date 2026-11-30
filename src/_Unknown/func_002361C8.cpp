#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_002361C8", writeToReplayFrame__23cGFSessionTeleportStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFSessionTeleportState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
}
#endif
