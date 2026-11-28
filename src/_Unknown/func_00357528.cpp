#include "common.h"
#include "object/magnetmodifier.h"

INCLUDE_ASM("_Unknown/func_00357528", updateRootTransform__15cMagnetModifier);
#ifdef SKIP_ASM
void cMagnetModifier::updateRootTransform()
{
    Transform.setOffset(Offset);
    RootTransformDirty = false;
}
#endif
