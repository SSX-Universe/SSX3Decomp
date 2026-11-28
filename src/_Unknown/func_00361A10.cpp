#include "common.h"
#include "object/magnetmodifier.h"

INCLUDE_ASM("_Unknown/func_00361A10", isRootTransformDirty__C15cMagnetModifier);
#ifdef SKIP_ASM
bool cMagnetModifier::isRootTransformDirty() const
{
    return RootTransformDirty != 0;
}
#endif
