#include "common.h"
#include "object/splinemodifier.h"

INCLUDE_ASM("_Unknown/cMultiSplineModifier_getTransformType", getTransformType__C20cMultiSplineModifier);
#ifdef SKIP_ASM
int cMultiSplineModifier::getTransformType() const
{
    return 2;
}
#endif
