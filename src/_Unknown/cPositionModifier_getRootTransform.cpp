#include "common.h"
#include "object/parentmodifier.h"

INCLUDE_ASM("_Unknown/cPositionModifier_getRootTransform", getRootTransform__17cPositionModifier);
#ifdef SKIP_ASM
const t4Matrix* cPositionModifier::getRootTransform()
{
    if (RootTransformDirty) {
        updateRootTransform();
    }
    return &Transform;
}
#endif
