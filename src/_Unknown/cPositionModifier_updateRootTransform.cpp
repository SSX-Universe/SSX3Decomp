#include "common.h"
#include "object/parentmodifier.h"

INCLUDE_ASM("_Unknown/cPositionModifier_updateRootTransform", updateRootTransform__17cPositionModifier);
#ifdef SKIP_ASM
// The transform's translation follows Offset.
void cPositionModifier::updateRootTransform()
{
    Transform.setOffset(Offset);
    RootTransformDirty = false;
}
#endif
