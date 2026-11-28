#include "common.h"
#include "object/transformmodifier.h"

INCLUDE_ASM("_Unknown/cTransformModifier_getParent", getParent__C18cTransformModifier);
#ifdef SKIP_ASM
cMoveNode* cTransformModifier::getParent() const
{
    return 0;
}
#endif
