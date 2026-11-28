#include "common.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/cInstanceNode_hasAnimMats", hasAnimMats__C13cInstanceNode);
#ifdef SKIP_ASM
bool cInstanceNode::hasAnimMats() const
{
    return false;
}
#endif
