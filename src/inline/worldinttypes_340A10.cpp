// Out-of-line copies of the inlines in worldinttypes.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/aifwddiff_340970.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "worldinttypes.h"
#endif
#include "intersect/worldinttypes.h"

#include "intersect/worldinttypes.h"

INCLUDE_ASM("inline/worldinttypes_340A10", IntersectSubPatch__C19cWorldIntersectTypePC12tPatchRecordRfT2R8t4VectorT4T2);
#ifdef SKIP_ASM
// The base class default (PSP name and signature): the PSP's body is only an assert, compiled out in retail.
// cWorldLine overrides it; cWorldSphere's vtable keeps this one.
void cWorldIntersectType::IntersectSubPatch(const tPatchRecord* patch, float& u, float& v, t4Vector& point,
                                            t4Vector& normal, float& t) const
{
}
#endif

INCLUDE_ASM("inline/worldinttypes_340A10", GetIdealParam__C10cWorldLine);
