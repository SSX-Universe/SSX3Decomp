#include "common.h"
#include "ai/motion/railslidemotion.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_0013C5E0", writeToReplayFrame__16cRailslideMotionP15cReplayFramePtr);
#ifdef SKIP_ASM
void cRailslideMotion::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(static_cast<cRailslideMotionState*>(this)), sizeof(cRailslideMotionState));
}
#endif
