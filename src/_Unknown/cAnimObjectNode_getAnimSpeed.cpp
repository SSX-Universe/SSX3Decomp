#include "common.h"
#include "object/animobject.h"

INCLUDE_ASM("_Unknown/cAnimObjectNode_getAnimSpeed", getAnimSpeed__15cAnimObjectNode);
#ifdef SKIP_ASM
float cAnimObjectNode::getAnimSpeed()
{
    if (AnimComplete) {
        return 0.0f;
    }
    return AnimSpeed;
}
#endif
