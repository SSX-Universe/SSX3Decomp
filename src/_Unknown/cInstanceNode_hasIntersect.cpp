#include "common.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/cInstanceNode_hasIntersect", hasIntersect__C13cInstanceNode);
#ifdef SKIP_ASM
bool cInstanceNode::hasIntersect() const
{
    return false;
}
#endif
