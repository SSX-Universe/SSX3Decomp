#include "common.h"
#include "object/movenode.h"

INCLUDE_ASM("_Unknown/func_00360DA0", apply__9cMoveNode);
#ifdef SKIP_ASM
void cMoveNode::apply()
{
    updateOverlapSystem();
}
#endif
