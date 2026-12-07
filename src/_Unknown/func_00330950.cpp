#include "common.h"
#include "intersect/worldsphtree.h"
#include "intersect/intersectinfo.h"
#include "intersect/tree.h"

INCLUDE_ASM("_Unknown/func_00330950", IsBoxInt__C13cWorldSphTreeRC8t3VectorT1P14tIntersectInfoi);
#ifdef SKIP_ASM
int cWorldSphTree::IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, tIntersectInfo* ti, int num) const
{
    if (st->IsBoxCollision(bMin, bMax, ti->Inorm, ti->Ipos)) {
        ti->Iparam = ~ti->Inorm;
        ti->Inorm /= ti->Iparam;
        return 1;
    }
    return 0;
}
#endif
