#include "common.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cRider_getSide", getSide__C6cRider);
#ifdef SKIP_ASM
t4Vector cRider::getSide() const
{
    return Transform.getXAxis();
}
#endif
