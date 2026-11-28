#include "common.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/cInstanceNode_getAnimDir", getAnimDir__C13cInstanceNode);
#ifdef SKIP_ASM
int cInstanceNode::getAnimDir() const
{
    return 0;
}
#endif
