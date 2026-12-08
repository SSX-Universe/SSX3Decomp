#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "animnode.h"
#endif
#include "object/animnode.h"
#include "vector.h"

// Out-of-line copies of the inlines in object/animnode.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cAnimNode", updateNode__9cAnimNode);
#ifdef SKIP_ASM
bool cAnimNode::updateNode()
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cAnimNode", getAnimFrame__C9cAnimNode);
#ifdef SKIP_ASM
// CurrTime is in seconds; animations run at 30 frames a second.
float cAnimNode::getAnimFrame() const
{
    return CurrTime * 30.0f;
}
#endif

INCLUDE_ASM("_Unknown/cAnimNode", getAnimSpeed__9cAnimNode);
#ifdef SKIP_ASM
float cAnimNode::getAnimSpeed()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/cAnimNode", hasAnimMats__C9cAnimNode);
#ifdef SKIP_ASM
bool cAnimNode::hasAnimMats() const
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cAnimNode", getAnimMats__9cAnimNode);
#ifdef SKIP_ASM
const t4Matrix* cAnimNode::getAnimMats()
{
    if (Flags & 1) { // the root transform is dirty
        updateRootTransform();
    }
    return AnimMats;
}
#endif

INCLUDE_ASM("_Unknown/cAnimNode", getAnimMat__9cAnimNodei);
#ifdef SKIP_ASM
t4Matrix* cAnimNode::getAnimMat(int index)
{
    if (isRootTransformDirty()) {
        updateRootTransform();
    }
    return &AnimMats[index];
}
#endif

INCLUDE_ASM("_Unknown/cAnimNode", clearFrameEvent__9cAnimNode);
