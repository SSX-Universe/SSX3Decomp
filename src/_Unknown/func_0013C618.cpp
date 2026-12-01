#include "common.h"
#include "ai/motion/railslidemotion.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_0013C618", readFromReplayFrame__16cRailslideMotionP15cReplayFramePtr);
#ifdef SKIP_ASM
void cRailslideMotion::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cRailslideMotionState*>(this)), sizeof(cRailslideMotionState));
}
#endif
