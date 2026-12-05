#include "common.h"
#include "intersect/worldinttypes.h"
#include "vu0micro.h"

INCLUDE_ASM("intersect/worldinttypes", gIsPointInsideTri__FRC8t4VectorN30f);
#ifdef SKIP_ASM
// Whether point lies inside the triangle a, b, c (VU0 micro subroutine 0x6E0). epsilon isn't passed to the micro
// code.
bool gIsPointInsideTri(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& point, float epsilon)
{
    return vu0Micro6E0(a, b, c, point) != 0;
}
#endif

INCLUDE_ASM("intersect/worldinttypes", IsPatchInt__19cWorldIntersectTypePC12tPatchRecordP10tAIFwdDiffR8t4VectorT3RfR8t2VectorP8tIntHint);

INCLUDE_ASM("intersect/worldinttypes", IsMeshInt__19cWorldIntersectTypeP14tPolyModelMeshbP14tIntersectInfoi);

