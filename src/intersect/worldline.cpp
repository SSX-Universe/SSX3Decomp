#include "common.h"
#include "intersect/worldinttypes.h"

INCLUDE_ASM("intersect/worldline", __10cWorldLineRC8t4VectorT1f13tIntPrecision);
#ifdef SKIP_ASM
// The box is the segment's bounds.
cWorldLine::cWorldLine(const t4Vector& start, const t4Vector& end, float ideal, tIntPrecision precision)
{
    mPrecision = precision;
    p0 = origP0 = start;
    dp = origDp = end - start;
    idealParam = ideal;
    boxMax = t4Vector(end.x < start.x ? start.x : end.x, end.y < start.y ? start.y : end.y,
                      end.z < start.z ? start.z : end.z, 1.0f);
    boxMin = t4Vector(start.x < end.x ? start.x : end.x, start.y < end.y ? start.y : end.y,
                      start.z < end.z ? start.z : end.z, 1.0f);
    boxCenter = (boxMin + boxMax) / 2.0f;
}
#endif

INCLUDE_ASM("intersect/worldline", func_0032E288);

INCLUDE_ASM("intersect/worldline", func_0032E398);

INCLUDE_ASM("intersect/worldline", func_0032E4B8);

INCLUDE_ASM("intersect/worldline", func_0032E4D0);

INCLUDE_ASM("intersect/worldline", func_0032E5E8);

