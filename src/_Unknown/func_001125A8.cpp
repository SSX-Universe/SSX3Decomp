#include "common.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/func_001125A8", setAimTarget__6cRiderb);
#ifdef SKIP_ASM
void cRider::setAimTarget(bool unknown)
{
    AimTargetPos = IntersectPos;
}
#endif
