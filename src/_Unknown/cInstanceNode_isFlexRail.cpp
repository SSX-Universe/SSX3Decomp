#include "common.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/cInstanceNode_isFlexRail", isFlexRail__C13cInstanceNode);
#ifdef SKIP_ASM
bool cInstanceNode::isFlexRail() const
{
    return false;
}
#endif
