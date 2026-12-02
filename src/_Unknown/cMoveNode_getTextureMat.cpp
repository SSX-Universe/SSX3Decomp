#include "common.h"
#include "object/movenode.h"
#include "object/modifierblock.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/cMoveNode_getTextureMat", getTextureMat__C9cMoveNodeR8t4Matrix);
#ifdef SKIP_ASM
// As in object/movenode.cpp, the test is an inline there.
inline bool cMoveNode::hasTextureMat() const
{
    return ModifierBlock && ModifierBlock->UVScroll;
}

const t4Matrix* cMoveNode::getTextureMat(t4Matrix& mat) const
{
    return hasTextureMat() ? ModifierBlock->getTextureMat(mat) : 0;
}
#endif
