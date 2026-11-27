#include "common.h"
#include "ai/motion/handplantmotion.h"

INCLUDE_ASM("ai/motion/handplantmotion", gainFocus__16cHandplantMotion12eMotionState);
#ifdef SKIP_ASM
// Sets the rider's velocity to reach the spline point in the time taken to enter the handplant.
void cHandplantMotion::gainFocus(eMotionState prev)
{
    Velocity = (SplinePos - Orientation.P) / EnterSec;
}
#endif

INCLUDE_ASM("ai/motion/handplantmotion", func_00138BA0);

INCLUDE_ASM("ai/motion/handplantmotion", loseFocus__16cHandplantMotion12eMotionState);

INCLUDE_ASM("ai/motion/handplantmotion", step__16cHandplantMotion);

INCLUDE_ASM("ai/motion/handplantmotion", func_00139528);

INCLUDE_ASM("ai/motion/handplantmotion", func_00139548);

