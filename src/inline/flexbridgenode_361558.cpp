// Out-of-line copies of the inlines in flexbridgenode.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/counternode_361530.
#include "common.h"
#include "object/flexbridgenode.h"

INCLUDE_ASM("inline/flexbridgenode_361558", getNodeState__15cFlexBridgeNode);
#ifdef SKIP_ASM
// Returns the node itself, not its cFlexBridgeNodeState.
void* cFlexBridgeNode::getNodeState()
{
    return this;
}
#endif

INCLUDE_ASM("inline/flexbridgenode_361558", hasIntersect__C15cFlexBridgeNode);
#ifdef SKIP_ASM
bool cFlexBridgeNode::hasIntersect() const
{
    return true;
}
#endif

INCLUDE_ASM("inline/flexbridgenode_361558", hasBoundBox__15cFlexBridgeNode);
#ifdef SKIP_ASM
bool cFlexBridgeNode::hasBoundBox()
{
    return true;
}
#endif

INCLUDE_ASM("inline/flexbridgenode_361558", getBoundBox__C15cFlexBridgeNode);
#ifdef SKIP_ASM
const tBoundBox* cFlexBridgeNode::getBoundBox() const
{
    return &BoundBox;
}
#endif
