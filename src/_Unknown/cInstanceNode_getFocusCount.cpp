#include "common.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/cInstanceNode_getFocusCount", getFocusCount__C13cInstanceNode);
#ifdef SKIP_ASM
int cInstanceNode::getFocusCount() const
{
    return 0;
}
#endif
