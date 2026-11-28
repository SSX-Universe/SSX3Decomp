#include "common.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/cInstanceNode_getBoundBox", getBoundBox__C13cInstanceNode);
#ifdef SKIP_ASM
const tBoundBox* cInstanceNode::getBoundBox() const
{
    return 0;
}
#endif
