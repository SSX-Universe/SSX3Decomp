#include "common.h"
#include "object/splinemodifier.h"

INCLUDE_ASM("_Unknown/func_00361B78", getRadius__C15cSplineModifier);
#ifdef SKIP_ASM
float cSplineModifier::getRadius() const
{
    return State.Radius;
}
#endif
