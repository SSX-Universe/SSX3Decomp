#include "common.h"
#include "intersect/worldrider.h"

INCLUDE_ASM("_Unknown/func_0032F760", IsInBoxTransformed__C11cWorldRiderRC8t3VectorT1);
#ifdef SKIP_ASM
bool cWorldRider::IsInBoxTransformed(const t3Vector& min, const t3Vector& max) const
{
    t4Vector r(st->boundRad, st->boundRad, st->boundRad, 0.0f);
    t4Vector lo = st->boundCen - r;
    t4Vector hi = st->boundCen + r;
    return max.x >= lo.x && min.x <= hi.x && max.y >= lo.y && min.y <= hi.y && max.z >= lo.z && min.z <= hi.z;
}
#endif
