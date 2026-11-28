#include "common.h"
#include "object/splinemodifier.h"

INCLUDE_ASM("_Unknown/func_00361B88", isRootTransformDirty__C15cSplineModifier);
#ifdef SKIP_ASM
bool cSplineModifier::isRootTransformDirty() const
{
    return State.RootTransformDirty;
}
#endif
