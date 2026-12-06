#include "common.h"
#include "object/flexbridgenode.h"

INCLUDE_ASM("_Unknown/func_00361570", getBoundBox__C15cFlexBridgeNode);
#ifdef SKIP_ASM
const tBoundBox* cFlexBridgeNode::getBoundBox() const
{
    return &BoundBox;
}
#endif
