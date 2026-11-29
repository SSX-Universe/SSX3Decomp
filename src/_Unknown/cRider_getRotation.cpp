#include "common.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cRider_getRotation", getRotation__C6cRider);
#ifdef SKIP_ASM
t4Vector cRider::getRotation() const {
    return Orientation.Q;
}
#endif
