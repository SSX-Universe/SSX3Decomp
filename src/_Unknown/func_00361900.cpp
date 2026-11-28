#include "common.h"
#include "object/parentmodifier.h"

INCLUDE_ASM("_Unknown/func_00361900", isRootTransformDirty__C17cPositionModifier);
#ifdef SKIP_ASM
bool cPositionModifier::isRootTransformDirty() const
{
    return RootTransformDirty;
}
#endif
