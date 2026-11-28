#include "common.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cRider_getTotalPathDistance", getTotalPathDistance__C6cRider);
#ifdef SKIP_ASM
float cRider::getTotalPathDistance() const
{
    return TotalPathDistance;
}
#endif
