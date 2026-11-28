#include "common.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/cInstanceNode_getAnimFrame", getAnimFrame__C13cInstanceNode);
#ifdef SKIP_ASM
float cInstanceNode::getAnimFrame() const
{
    return 0.0f;
}
#endif
