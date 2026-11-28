#include "common.h"
#include "eamath.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cRider_getHeading", getHeading__6cRider);
#ifdef SKIP_ASM
float cRider::getHeading()
{
    return EA::Math::fATan2(getFront().y, getFront().x);
}
#endif
