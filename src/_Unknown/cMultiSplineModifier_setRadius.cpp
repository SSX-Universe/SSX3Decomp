#include "common.h"
#include "object/splinemodifier.h"

INCLUDE_ASM("_Unknown/cMultiSplineModifier_setRadius", setRadius__20cMultiSplineModifierf);
#ifdef SKIP_ASM
void cMultiSplineModifier::setRadius(float radius)
{
    Radius = radius;
}
#endif
