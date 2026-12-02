#include "common.h"
#include "object/floatingnode.h"

INCLUDE_ASM("_Unknown/func_00361800", getAnimMat__13cFloatingNodei);
#ifdef SKIP_ASM
const t4Matrix* cFloatingNode::getAnimMat(int index)
{
    if (isRootTransformDirty()) {
        updateRootTransform();
    }
    return &AnimMats[index];
}
#endif
