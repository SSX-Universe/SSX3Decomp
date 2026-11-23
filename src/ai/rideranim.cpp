#include "common.h"
#include "ai/rideranim.h"
#include "ai/rider.h"

INCLUDE_ASM("ai/rideranim", func_00104CC8);

INCLUDE_ASM("ai/rideranim", func_00104CF8);

INCLUDE_ASM("ai/rideranim", linkToRider__10cRiderAnimP6cRider);
#ifdef SKIP_ASM
void cRiderAnim::linkToRider(cRider* rider)
{
    FERider = 0;
    Rider = rider;
    AnimModel = rider->getAnimModel();
}
#endif

