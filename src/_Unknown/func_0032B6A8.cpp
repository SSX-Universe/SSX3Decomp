#include "common.h"
#include "intersect/worldinttypes.h"
#include "vu0micro.h"

INCLUDE_ASM("_Unknown/func_0032B6A8", gIsPointInsideTri__FRC8t4VectorN30f);
#ifdef SKIP_ASM
// Whether point lies inside the triangle a, b, c (VU0 micro subroutine 0x6E0). epsilon isn't passed to the micro
// code.
bool gIsPointInsideTri(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& point, float epsilon)
{
    return vu0Micro6E0(a, b, c, point) != 0;
}
#endif
