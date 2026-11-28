#include "common.h"
#include "object/transformmodifier.h"

INCLUDE_ASM("_Unknown/cTransformModifier_isRootTransformDirty", isRootTransformDirty__C18cTransformModifier);
#ifdef SKIP_ASM
bool cTransformModifier::isRootTransformDirty() const
{
    return false;
}
#endif
