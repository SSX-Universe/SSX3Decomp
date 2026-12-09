#include "common.h"
#include "ai/player.h"

INCLUDE_ASM("_Unknown/func_00128680", readFromReplayFrame__7cPlayerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cPlayer::readFromReplayFrame(cReplayFramePtr* frame)
{
    cRiderHandler::readFromReplayFrame(frame);
}
#endif
