#include "common.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/cInstanceNode_intersect", intersect__13cInstanceNodeR19cWorldIntersectTypeP14tIntersectInfoii);
#ifdef SKIP_ASM
int cInstanceNode::intersect(cWorldIntersectType& type, tIntersectInfo* info, int mesh, int flags)
{
    return 0;
}
#endif
