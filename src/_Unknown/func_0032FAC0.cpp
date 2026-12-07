#include "common.h"
#include "intersect/worldrider.h"
#include "intersect/intersectinfo.h"

INCLUDE_ASM("_Unknown/func_0032FAC0", IsBoxInt__C11cWorldRiderRC8t3VectorT1P14tIntersectInfoi);
#ifdef SKIP_ASM
int cWorldRider::IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, tIntersectInfo* ti, int num) const
{
    if (st->IsBoxCollision(bMin, bMax, ti->Inorm, ti->Ipos)) {
        ti->Iparam = ~ti->Inorm;
        ti->Inorm /= ti->Iparam;
        return 1;
    }
    return 0;
}
#endif
