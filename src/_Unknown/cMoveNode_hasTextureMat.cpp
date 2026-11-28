#include "common.h"
#include "object/movenode.h"
#include "object/modifierblock.h"

INCLUDE_ASM("_Unknown/cMoveNode_hasTextureMat", hasTextureMat__C9cMoveNode);
#ifdef SKIP_ASM
bool cMoveNode::hasTextureMat() const
{
    return ModifierBlock != 0 && ModifierBlock->UVScroll != 0;
}
#endif
