#include "common.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cRider_getDistanceLeft", getDistanceLeft__C6cRider);
#ifdef SKIP_ASM
float cRider::getDistanceLeft() const
{
    return DistanceLeft;
}
#endif
