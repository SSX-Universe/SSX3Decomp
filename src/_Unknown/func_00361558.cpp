#include "common.h"
#include "object/flexbridgenode.h"

INCLUDE_ASM("_Unknown/func_00361558", getNodeState__15cFlexBridgeNode);
#ifdef SKIP_ASM
// Returns the node itself, not its cFlexBridgeNodeState.
void* cFlexBridgeNode::getNodeState()
{
    return this;
}
#endif
