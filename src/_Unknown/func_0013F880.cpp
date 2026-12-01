#include "common.h"
#include "ai/motion/groundmotion.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_0013F880", readFromReplayFrame__13cGroundMotionP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGroundMotion::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cGroundMotionState*>(this)), sizeof(cGroundMotionState));
}
#endif
