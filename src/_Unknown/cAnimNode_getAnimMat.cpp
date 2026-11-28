#include "common.h"
#include "object/animnode.h"
#include "vector.h"

INCLUDE_ASM("_Unknown/cAnimNode_getAnimMat", getAnimMat__9cAnimNodei);
#ifdef SKIP_ASM
t4Matrix* cAnimNode::getAnimMat(int index)
{
    if (isRootTransformDirty()) {
        updateRootTransform();
    }
    return &AnimMats[index];
}
#endif
