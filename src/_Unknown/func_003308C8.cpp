#include "common.h"
#include "intersect/worldsphtree.h"
#include "intersect/intersectinfo.h"
#include "intersect/tree.h"

INCLUDE_ASM("_Unknown/func_003308C8", IsSphTreeInt__C13cWorldSphTreeP12bxSphereTreeP14tIntersectInfoi);
#ifdef SKIP_ASM
int cWorldSphTree::IsSphTreeInt(bxSphereTree* tree, tIntersectInfo* ti, int num) const
{
    if (st->IsTreeCollision(*tree, ti->Inorm, ti->Ipos)) {
        ti->Iparam = ~ti->Inorm;
        ti->Inorm /= ti->Iparam;
        return 1;
    }
    return 0;
}
#endif
