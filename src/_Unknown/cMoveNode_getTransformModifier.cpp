#include "common.h"
#include "object/movenode.h"
#include "object/modifierblock.h"

INCLUDE_ASM("_Unknown/cMoveNode_getTransformModifier", getTransformModifier__C9cMoveNode);
#ifdef SKIP_ASM
cTransformModifier* cMoveNode::getTransformModifier() const
{
    if (ModifierBlock != 0) {
        return ModifierBlock->RootTransform;
    }
    return 0;
}
#endif
