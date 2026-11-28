#include "common.h"
#include "object/animnode.h"

INCLUDE_ASM("_Unknown/cAnimNode_getAnimMats", getAnimMats__9cAnimNode);
#ifdef SKIP_ASM
const t4Matrix* cAnimNode::getAnimMats()
{
    if (Flags & 1) { // the root transform is dirty
        updateRootTransform();
    }
    return AnimMats;
}
#endif
