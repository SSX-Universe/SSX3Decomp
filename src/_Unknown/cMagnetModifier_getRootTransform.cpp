#include "common.h"
#include "object/magnetmodifier.h"

INCLUDE_ASM("_Unknown/cMagnetModifier_getRootTransform", getRootTransform__15cMagnetModifier);
#ifdef SKIP_ASM
const t4Matrix* cMagnetModifier::getRootTransform()
{
    if (RootTransformDirty) {
        updateRootTransform();
    }
    return &Transform;
}
#endif
