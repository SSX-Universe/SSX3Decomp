#include "common.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/cInstanceNode_hasFocusCount", hasFocusCount__C13cInstanceNode);
#ifdef SKIP_ASM
bool cInstanceNode::hasFocusCount() const
{
    return false;
}
#endif
