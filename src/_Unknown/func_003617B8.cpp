#include "common.h"
#include "object/floatingnode.h"

INCLUDE_ASM("_Unknown/func_003617B8", getAnimMats__13cFloatingNode);
#ifdef SKIP_ASM
const t4Matrix* cFloatingNode::getAnimMats()
{
    if (isRootTransformDirty()) {
        updateRootTransform();
    }
    return AnimMats;
}
#endif
