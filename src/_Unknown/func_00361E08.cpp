#include "common.h"
#include "object/animdelta.h"

INCLUDE_ASM("_Unknown/func_00361E08", getNodeState__14cAnimDeltaNode);
#ifdef SKIP_ASM
void* cAnimDeltaNode::getNodeState()
{
    return static_cast<cAnimObjectNodeState*>(this);
}
#endif
