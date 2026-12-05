#include "common.h"
#include "object/animteeter.h"

INCLUDE_ASM("_Unknown/func_00361460", getAnimDir__C15cAnimTeeterNode);
#ifdef SKIP_ASM
// Which way the animation is running: 1 or -1.
int cAnimTeeterNode::getAnimDir() const
{
    int dir = -1;
    if (AnimSpeed >= 0.0f) {
        dir = 1;
    }
    return dir;
}
#endif
