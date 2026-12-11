#include "common.h"
#include "intersect/worldsphere.h"

INCLUDE_ASM("intersect/intersect_tail", GetIdealParam__C12cWorldSphere);
#ifdef SKIP_ASM
// Twice the radius, or -1 for a low-precision test (PSP name).
float cWorldSphere::GetIdealParam() const
{
    if (mPrecision == kIntPrecision_Low)
        return -1.0f;
    return rad * 2.0f;
}
#endif

#include "intersect/nash.h"
#include "intersect/nashcallbacks.h"

INCLUDE_ASM("intersect/intersect_tail", descend__H1Z24OverlapInstancesCallback_CQ24nash4CellRCX01_v);
#ifdef SKIP_ASM
template void nash::Cell::descend(const OverlapInstancesCallback& callback) const;
#endif

#include "intersect/nash.h"
#include "intersect/nashcallbacks.h"

INCLUDE_ASM("intersect/intersect_tail", descend__H1Z20OverlapTypedCallback_CQ24nash4CellRCX01_v);
#ifdef SKIP_ASM
template void nash::Cell::descend(const OverlapTypedCallback& callback) const;
#endif

#include "intersect/nash.h"
#include "intersect/nashcallbacks.h"

INCLUDE_ASM("intersect/intersect_tail", descend__H1Z34OverlapPatchesAndInstancesCallback_CQ24nash4CellRCX01_v);
#ifdef SKIP_ASM
template void nash::Cell::descend(const OverlapPatchesAndInstancesCallback& callback) const;
#endif

#include "intersect/nashcallbacks.h"

INCLUDE_ASM("intersect/intersect_tail", descend__H1Z25OverlapEverythingCallback_CQ24nash4CellRCX01_v);
#ifdef SKIP_ASM
template void nash::Cell::descend(const OverlapEverythingCallback& callback) const;
#endif

#include "intersect/nashcallbacks.h"

INCLUDE_ASM("intersect/intersect_tail", descend__H1Z15TerrainCallback_CQ24nash4CellRCX01_v);
#ifdef SKIP_ASM
template void nash::Cell::descend(const TerrainCallback& callback) const;
#endif

#include "intersect/nashcallbacks.h"

INCLUDE_ASM("intersect/intersect_tail", descend__H1Z20StaticObjectCallback_CQ24nash4CellRCX01_v);
#ifdef SKIP_ASM
template void nash::Cell::descend(const StaticObjectCallback& callback) const;
#endif

#include "intersect/nash.h"
#include "intersect/nashcallbacks.h"
#include "intersect/bxnash.h"
#include "object/flexrailnode.h"
#include "object/railmodifier.h"
#include "object/spline3d.h"

INCLUDE_ASM("intersect/intersect_tail", descend__H1Z14SplineCallback_CQ24nash4CellRCX01_v);
#ifdef SKIP_ASM
template void nash::Cell::descend(const SplineCallback& callback) const;
#endif

// The $I stub of func_003400D8's unit: it runs the construction half of that unit's static initialiser.
// Unnamed (src/intersect/intersect_init): the unit's initialiser; the second argument is compared with 0xFFFF.
void func_003400D8(int unknown1, int unknown2);

INCLUDE_ASM("intersect/intersect_tail", func_00341368__Fv);
#ifdef SKIP_ASM
void func_00341368()
{
    func_003400D8(1, 0xFFFF);
}
#endif
