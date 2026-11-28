#include "common.h"
#include "object/splinemodifier.h"

INCLUDE_ASM("_Unknown/func_00361B80", setRadius__15cSplineModifierf);
#ifdef SKIP_ASM
void cSplineModifier::setRadius(float radius)
{
    State.Radius = radius;
}
#endif
