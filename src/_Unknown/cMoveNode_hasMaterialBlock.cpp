#include "common.h"
#include "object/movenode.h"
#include "object/modifierblock.h"

INCLUDE_ASM("_Unknown/cMoveNode_hasMaterialBlock", hasMaterialBlock__C9cMoveNode);
#ifdef SKIP_ASM
bool cMoveNode::hasMaterialBlock() const
{
    return ModifierBlock != 0 && ModifierBlock->TexFlip != 0;
}
#endif
