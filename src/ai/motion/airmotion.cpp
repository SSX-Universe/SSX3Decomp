#include "common.h"
#include "ai/motion/airmotion.h"
#include "ai/rider.h"
#include "ai/airpredictor.h"

INCLUDE_ASM("ai/motion/airmotion", gainFocus__10cAirMotion12eMotionState);
#ifdef SKIP_ASM
void cAirMotion::gainFocus(eMotionState prev)
{
    IsLandVelAlign = prev == MS_Handplant;
    AirPredictor->startLaunchIntoAir(Orientation.P, Velocity, 3333.3335f);
}
#endif

INCLUDE_ASM("ai/motion/airmotion", loseFocus__10cAirMotion12eMotionState);
#ifdef SKIP_ASM
void cAirMotion::loseFocus(eMotionState next)
{
}
#endif

INCLUDE_ASM("ai/motion/airmotion", step__10cAirMotion);

INCLUDE_ASM("ai/motion/airmotion", resolve__10cAirMotion);

INCLUDE_ASM("ai/motion/airmotion", intersectBoard__10cAirMotionR14tIntersectInfo);

INCLUDE_ASM("ai/motion/airmotion", func_0013A8F8);

INCLUDE_ASM("ai/motion/airmotion", func_0013A968);

INCLUDE_ASM("ai/motion/airmotion", checkTerrainCollisions__10cAirMotionR8t4Vector);

INCLUDE_ASM("ai/motion/airmotion", func_0013ACB0);

INCLUDE_ASM("ai/motion/airmotion", func_0013ACE8);
