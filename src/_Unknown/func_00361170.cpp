#include "common.h"
#include "object/animobject.h"

INCLUDE_ASM("_Unknown/func_00361170", getAnimDir__C15cAnimObjectNode);
#ifdef SKIP_ASM
int cAnimObjectNode::getAnimDir() const
{
    int dir = -1;
    if (AnimSpeed >= 0.0f) {
        dir = 1;
    }
    return dir;
}
#endif
