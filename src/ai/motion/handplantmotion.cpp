#include "common.h"
#include "ai/motion/handplantmotion.h"

INCLUDE_ASM("ai/motion/handplantmotion", gainFocus__16cHandplantMotion12eMotionState);
#ifdef SKIP_ASM
// Sets the rider's velocity to reach the spline point in the time taken to enter the handplant.
void cHandplantMotion::gainFocus(eMotionState prev)
{
    Rider->Velocity = (SplinePos - Rider->Orientation.P) / EnterSec;
}
#endif

