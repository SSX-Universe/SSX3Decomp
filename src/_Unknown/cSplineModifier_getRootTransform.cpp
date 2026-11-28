#include "common.h"
#include "object/splinemodifier.h"

INCLUDE_ASM("_Unknown/cSplineModifier_getRootTransform", getRootTransform__15cSplineModifier);
#ifdef SKIP_ASM
const t4Matrix* cSplineModifier::getRootTransform()
{
    if (State.RootTransformDirty) {
        updateRootTransform();
    }
    return &Transform;
}
#endif
