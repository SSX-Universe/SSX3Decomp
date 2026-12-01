#include "common.h"
#include "replay/frameptr.h"
#include "ai/motion/handplantmotion.h"

INCLUDE_ASM("ai/motion/handplantmotion", gainFocus__16cHandplantMotion12eMotionState);
#ifdef SKIP_ASM
// Sets the rider's velocity to reach the spline point in the time taken to enter the handplant.
void cHandplantMotion::gainFocus(eMotionState prev)
{
    Velocity = (SplinePos - Orientation.P) / EnterSec;
}
#endif

INCLUDE_ASM("ai/motion/handplantmotion", init__16cHandplantMotionfRC14tIntersectInfo);

INCLUDE_ASM("ai/motion/handplantmotion", loseFocus__16cHandplantMotion12eMotionState);
#ifdef SKIP_ASM
// 98.33%: v0/v1 swapped for the ExitVel copy; see docs/problematic_functions.md.
void cHandplantMotion::loseFocus(eMotionState next)
{
    calcExitVel();
    setVelocity(ExitVel);
}
#endif

INCLUDE_ASM("ai/motion/handplantmotion", step__16cHandplantMotion);

INCLUDE_ASM("ai/motion/handplantmotion", resolve__16cHandplantMotion);
#ifdef SKIP_ASM
void cHandplantMotion::resolve()
{
    updateBoundBox(0);
}
#endif

INCLUDE_ASM("ai/motion/handplantmotion", calcExitVel__16cHandplantMotion);

INCLUDE_ASM("ai/motion/handplantmotion", writeToReplayFrame__16cHandplantMotionP15cReplayFramePtr);
#ifdef SKIP_ASM
void cHandplantMotion::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(static_cast<cHandplantMotionState*>(this)), sizeof(cHandplantMotionState));
}
#endif

INCLUDE_ASM("ai/motion/handplantmotion", readFromReplayFrame__16cHandplantMotionP15cReplayFramePtr);
#ifdef SKIP_ASM
void cHandplantMotion::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cHandplantMotionState*>(this)), sizeof(cHandplantMotionState));
}
#endif
