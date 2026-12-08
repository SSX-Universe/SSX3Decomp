// Out-of-line copies of the inlines in floatingnode.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00361760.
#include "common.h"
#include "object/floatingnode.h"
#include "object/modifierblock.h"

INCLUDE_ASM("inline/floatingnode_361768", getNodeState__13cFloatingNode);
#ifdef SKIP_ASM
void* cFloatingNode::getNodeState()
{
    return static_cast<cFloatingNodeState*>(this);
}
#endif

INCLUDE_ASM("inline/floatingnode_361768", hasBoundBox__13cFloatingNode);
#ifdef SKIP_ASM
bool cFloatingNode::hasBoundBox()
{
    return true;
}
#endif

INCLUDE_ASM("inline/floatingnode_361768", getBoundBox__C13cFloatingNode);
#ifdef SKIP_ASM
const tBoundBox* cFloatingNode::getBoundBox() const
{
    if (ModifierBlock) {
        return ModifierBlock->getBoundBox();
    }
    return reinterpret_cast<const tBoundBox*>(Info);
}
#endif

INCLUDE_ASM("inline/floatingnode_361768", hasAnimMats__C13cFloatingNode);
#ifdef SKIP_ASM
bool cFloatingNode::hasAnimMats() const
{
    return true;
}
#endif

INCLUDE_ASM("inline/floatingnode_361768", getAnimMats__13cFloatingNode);
#ifdef SKIP_ASM
const t4Matrix* cFloatingNode::getAnimMats()
{
    if (isRootTransformDirty()) {
        updateRootTransform();
    }
    return AnimMats;
}
#endif

INCLUDE_ASM("inline/floatingnode_361768", getAnimMat__13cFloatingNodei);
#ifdef SKIP_ASM
const t4Matrix* cFloatingNode::getAnimMat(int index)
{
    if (isRootTransformDirty()) {
        updateRootTransform();
    }
    return &AnimMats[index];
}
#endif

INCLUDE_ASM("inline/floatingnode_361768", updateRootTransform__13cFloatingNode);
#ifdef SKIP_ASM
void cFloatingNode::updateRootTransform()
{
    makeAnimMats(getRootTransform(), AnimMats);
    resetRootTransformDirty();
}
#endif
