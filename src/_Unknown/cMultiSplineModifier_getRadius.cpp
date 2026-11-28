#include "common.h"
#include "object/splinemodifier.h"

INCLUDE_ASM("_Unknown/cMultiSplineModifier_getRadius", getRadius__C20cMultiSplineModifier);
#ifdef SKIP_ASM
float cMultiSplineModifier::getRadius() const
{
    return Radius;
}
#endif
