#include "common.h"
#include "object/animnode.h"

INCLUDE_ASM("_Unknown/cAnimNode_getAnimFrame", getAnimFrame__C9cAnimNode);
#ifdef SKIP_ASM
// CurrTime is in seconds; animations run at 30 frames a second.
float cAnimNode::getAnimFrame() const
{
    return CurrTime * 30.0f;
}
#endif
