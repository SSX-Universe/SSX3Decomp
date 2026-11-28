#include "common.h"
#include "object/animdelta.h"

INCLUDE_ASM("object/animdelta", _$_14cAnimDeltaNode);
#ifdef SKIP_ASM
cAnimDeltaNode::~cAnimDeltaNode()
{
}
#endif

INCLUDE_ASM("object/animdelta", getNodeState__14cAnimDeltaNode);
#ifdef SKIP_ASM
void* cAnimDeltaNode::getNodeState()
{
    return static_cast<cAnimObjectNodeState*>(this);
}
#endif

