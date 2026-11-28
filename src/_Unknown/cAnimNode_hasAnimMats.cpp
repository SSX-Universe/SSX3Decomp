#include "common.h"
#include "object/animnode.h"

INCLUDE_ASM("_Unknown/cAnimNode_hasAnimMats", hasAnimMats__C9cAnimNode);
#ifdef SKIP_ASM
bool cAnimNode::hasAnimMats() const
{
    return true;
}
#endif
