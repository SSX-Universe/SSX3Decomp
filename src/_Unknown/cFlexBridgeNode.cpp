#include "common.h"
#include "object/flexbridgenode.h"

INCLUDE_ASM("_Unknown/cFlexBridgeNode", getNodeState__15cFlexBridgeNode);
#ifdef SKIP_ASM
// Returns the node itself, not its cFlexBridgeNodeState.
void* cFlexBridgeNode::getNodeState()
{
    return this;
}
#endif

INCLUDE_ASM("_Unknown/cFlexBridgeNode", hasIntersect__C15cFlexBridgeNode);
#ifdef SKIP_ASM
bool cFlexBridgeNode::hasIntersect() const
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cFlexBridgeNode", hasBoundBox__15cFlexBridgeNode);
#ifdef SKIP_ASM
bool cFlexBridgeNode::hasBoundBox()
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cFlexBridgeNode", getBoundBox__C15cFlexBridgeNode);
#ifdef SKIP_ASM
const tBoundBox* cFlexBridgeNode::getBoundBox() const
{
    return &BoundBox;
}
#endif
