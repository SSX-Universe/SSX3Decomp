#include "common.h"
#include "ai/motion/groundmotion.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_0013F848", writeToReplayFrame__13cGroundMotionP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGroundMotion::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(static_cast<cGroundMotionState*>(this)), sizeof(cGroundMotionState));
}
#endif
