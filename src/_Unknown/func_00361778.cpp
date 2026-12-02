#include "common.h"
#include "object/floatingnode.h"
#include "object/modifierblock.h"

INCLUDE_ASM("_Unknown/func_00361778", getBoundBox__C13cFloatingNode);
#ifdef SKIP_ASM
const tBoundBox* cFloatingNode::getBoundBox() const
{
    if (ModifierBlock) {
        return ModifierBlock->getBoundBox();
    }
    return reinterpret_cast<const tBoundBox*>(Info);
}
#endif
