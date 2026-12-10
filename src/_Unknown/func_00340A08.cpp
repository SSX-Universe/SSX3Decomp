#include "common.h"
#include "intersect/worldinttypes.h"

INCLUDE_ASM("_Unknown/func_00340A08", IntersectSubPatch__C19cWorldIntersectTypePC12tPatchRecordRfT2R8t4VectorT4T2);
#ifdef SKIP_ASM
// The base class default (PSP name and signature): the PSP's body is only an assert, compiled out in retail.
// cWorldLine overrides it; cWorldSphere's vtable keeps this one.
void cWorldIntersectType::IntersectSubPatch(const tPatchRecord* patch, float& u, float& v, t4Vector& point,
                                            t4Vector& normal, float& t) const
{
}
#endif
