#include "common.h"
#include "object/animobject.h"

INCLUDE_ASM("_Unknown/func_00361150", getNodeState__15cAnimObjectNode);
#ifdef SKIP_ASM
// The saved state is the cAnimObjectNodeState base at the start of the object.
void* cAnimObjectNode::getNodeState()
{
    return static_cast<cAnimObjectNodeState*>(this);
}
#endif
