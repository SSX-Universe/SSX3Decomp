#include "common.h"
#include "object/animobject.h"

INCLUDE_ASM("_Unknown/cAnimObjectNode", getNodeState__15cAnimObjectNode);
#ifdef SKIP_ASM
// The saved state is the cAnimObjectNodeState base at the start of the object.
void* cAnimObjectNode::getNodeState()
{
    return static_cast<cAnimObjectNodeState*>(this);
}
#endif

INCLUDE_ASM("_Unknown/cAnimObjectNode", getAnimSpeed__15cAnimObjectNode);
#ifdef SKIP_ASM
float cAnimObjectNode::getAnimSpeed()
{
    if (AnimComplete) {
        return 0.0f;
    }
    return AnimSpeed;
}
#endif

INCLUDE_ASM("_Unknown/cAnimObjectNode", getAnimDir__C15cAnimObjectNode);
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

INCLUDE_ASM("_Unknown/cAnimObjectNode", isComplete__15cAnimObjectNode);
#ifdef SKIP_ASM
bool cAnimObjectNode::isComplete()
{
    return AnimComplete;
}
#endif
