#include "common.h"
#include "intersect/worldinttypes.h"

INCLUDE_ASM("_Unknown/func_0032E688", IsSphTreeInt__C10cWorldLineP12bxSphereTreeP14tIntersectInfoi);
#ifdef SKIP_ASM
// Line tests don't hit sphere trees.
int cWorldLine::IsSphTreeInt(bxSphereTree* tree, tIntersectInfo* info, int max) const
{
    return 0;
}
#endif
