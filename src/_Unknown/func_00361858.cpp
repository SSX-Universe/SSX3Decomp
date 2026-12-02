#include "common.h"
#include "object/floatingnode.h"

INCLUDE_ASM("_Unknown/func_00361858", updateRootTransform__13cFloatingNode);
#ifdef SKIP_ASM
void cFloatingNode::updateRootTransform()
{
    makeAnimMats(getRootTransform(), AnimMats);
    resetRootTransformDirty();
}
#endif
