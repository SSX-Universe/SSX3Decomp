#include "common.h"
#include "intersect/worldrider.h"

INCLUDE_ASM("_Unknown/func_0032F990", Is2SidedTriInt__C11cWorldRiderRC8t4VectorN31R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldRider::Is2SidedTriInt(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n, t4Vector& ipos,
                      t4Vector& inorm, float& param) const
{
    t4Vector overlap;
    bool retVal = st->Is2SidedTriCollision(a, b, c, n, overlap, ipos);
    if (retVal) {
        param = ~overlap;
        inorm = overlap / param;
    }
    return retVal;
}
#endif
