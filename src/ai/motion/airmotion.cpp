#include "common.h"
#include "ai/motion/airmotion.h"
#include "ai/rider.h"
#include "ai/airpredictor.h"

INCLUDE_ASM("ai/motion/airmotion", gainFocus__10cAirMotion12eMotionState);
#ifdef SKIP_ASM
void cAirMotion::gainFocus(eMotionState prev)
{
    IsLandVelAlign = prev == MS_Handplant;
    Rider->AirPredictor->startLaunchIntoAir(Rider->Orientation.P, Rider->Velocity, 3333.3335f);
}
#endif
