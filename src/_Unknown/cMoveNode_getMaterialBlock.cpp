#include "common.h"
#include "object/movenode.h"
#include "object/modifierblock.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/cMoveNode_getMaterialBlock", getMaterialBlock__C9cMoveNode);
#ifdef SKIP_ASM
// As in object/movenode.cpp, the test is an inline there.
inline bool cMoveNode::hasMaterialBlock() const
{
    return ModifierBlock && ModifierBlock->TexFlip;
}

// The texture flip's material block, else the model's.
const tMaterialBlockRecord* cMoveNode::getMaterialBlock() const
{
    return hasMaterialBlock() ? ModifierBlock->getMaterialBlock()
                              : reinterpret_cast<const tMaterialBlockRecord*>(Instance->m_MaterialBlock);
}
#endif
