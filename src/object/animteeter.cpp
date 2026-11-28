#include "common.h"
#include "object/animteeter.h"

INCLUDE_ASM("object/animteeter", _$_15cAnimTeeterNode);
#ifdef SKIP_ASM
cAnimTeeterNode::~cAnimTeeterNode()
{
}
#endif

INCLUDE_ASM("object/animteeter", getNodeState__15cAnimTeeterNode);
#ifdef SKIP_ASM
void* cAnimTeeterNode::getNodeState()
{
    return static_cast<cAnimTeeterNodeState*>(this);
}
#endif

INCLUDE_ASM("object/animteeter", getAnimDir__C15cAnimTeeterNode);

