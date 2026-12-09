#include "common.h"
#include "ai/player.h"

INCLUDE_ASM("_Unknown/func_00128660", writeToReplayFrame__7cPlayerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cPlayer::writeToReplayFrame(cReplayFramePtr* frame)
{
    cRiderHandler::writeToReplayFrame(frame);
}
#endif
