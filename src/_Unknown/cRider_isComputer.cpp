#include "common.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cRider_isComputer", isComputer__C6cRider);
#ifdef SKIP_ASM
bool cRider::isComputer() const
{
    return !Human;
}
#endif
