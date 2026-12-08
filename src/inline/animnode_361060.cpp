// Out-of-line copies of the inlines in animnode.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/movenode_361038.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "animnode.h"
#endif
#include "object/animnode.h"
#include "vector.h"
// Out-of-line copies of the inlines in object/animnode.h (#pragma implementation).

INCLUDE_ASM("inline/animnode_361060", updateNode__9cAnimNode);
#ifdef SKIP_ASM
bool cAnimNode::updateNode()
{
    return true;
}
#endif

INCLUDE_ASM("inline/animnode_361060", getAnimFrame__C9cAnimNode);
#ifdef SKIP_ASM
// CurrTime is in seconds; animations run at 30 frames a second.
float cAnimNode::getAnimFrame() const
{
    return CurrTime * 30.0f;
}
#endif

INCLUDE_ASM("inline/animnode_361060", getAnimSpeed__9cAnimNode);
#ifdef SKIP_ASM
float cAnimNode::getAnimSpeed()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("inline/animnode_361060", hasAnimMats__C9cAnimNode);
#ifdef SKIP_ASM
bool cAnimNode::hasAnimMats() const
{
    return true;
}
#endif

INCLUDE_ASM("inline/animnode_361060", getAnimMats__9cAnimNode);
#ifdef SKIP_ASM
const t4Matrix* cAnimNode::getAnimMats()
{
    if (Flags & 1) { // the root transform is dirty
        updateRootTransform();
    }
    return AnimMats;
}
#endif

INCLUDE_ASM("inline/animnode_361060", getAnimMat__9cAnimNodei);
#ifdef SKIP_ASM
t4Matrix* cAnimNode::getAnimMat(int index)
{
    if (isRootTransformDirty()) {
        updateRootTransform();
    }
    return &AnimMats[index];
}
#endif

INCLUDE_ASM("inline/animnode_361060", clearFrameEvent__9cAnimNode);
