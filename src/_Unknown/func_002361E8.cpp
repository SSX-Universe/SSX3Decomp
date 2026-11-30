#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_002361E8", readFromReplayFrame__23cGFSessionTeleportStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFSessionTeleportState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
}
#endif
