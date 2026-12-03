#include "common.h"
#include "intersect/riderspheretree.h"

// 95.97%: stack slots and the order of the first vector's stores differ (see docs/problematic_functions.md).
INCLUDE_ASM("_Unknown/func_00329DC8", GetMaskBoundBox__C16cRiderSphereTreeR8t4VectorT1);
#ifdef SKIP_ASM
// The box around the masked spheres (or the bounding sphere when no mask is set).
void cRiderSphereTree::GetMaskBoundBox(t4Vector& min, t4Vector& max) const
{
    t4Vector v(1e10f, 1e10f, 1e10f, 1.0f);
    min = v;
    v.x = v.y = v.z = -1e10f;
    max = v;
    if (sphMask == 0) {
        v = min = boundCen - t4Vector(boundRad, boundRad, boundRad, 0.0f);
        v = max = boundCen + t4Vector(boundRad, boundRad, boundRad, 0.0f);
        return;
    }
    for (int i = 0; i < listLen; i++) {
        if (sphMask & (1 << i)) {
            v = t4Vector(sphList[i].rad, sphList[i].rad, sphList[i].rad, 1.0f);
            t4Vector lo = sphList[i].cen - v;
            if (lo.x < min.x) {
                min.x = lo.x;
            }
            if (lo.y < min.y) {
                min.y = lo.y;
            }
            if (lo.z < min.z) {
                min.z = lo.z;
            }
            lo = sphList[i].cen + v;
            if (max.x < lo.x) {
                max.x = lo.x;
            }
            if (max.y < lo.y) {
                max.y = lo.y;
            }
            if (max.z < lo.z) {
                max.z = lo.z;
            }
        }
    }
}
#endif
