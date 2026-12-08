#include "common.h"
#include "intersect/riderspheretree.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/cRiderSphereTree", func_00329CE0__C16cRiderSphereTreeR9tBoundBox);
#ifdef SKIP_ASM
void cRiderSphereTree::func_00329CE0(tBoundBox& box) const
{
    box.MinPoint = box.MaxPoint = boundCen;
    for (int i = 0; i < listLen; i++) {
        const tSphereList* s = &sphList[i];
        float r = s->rad;
        float v;
        if ((v = s->cen.x - r) < box.MinPoint.x) {
            box.MinPoint.x = v;
        }
        if ((v = s->cen.y - r) < box.MinPoint.y) {
            box.MinPoint.y = v;
        }
        if ((v = s->cen.z - r) < box.MinPoint.z) {
            box.MinPoint.z = v;
        }
        if (box.MaxPoint.x < (v = s->cen.x + r)) {
            box.MaxPoint.x = v;
        }
        if (box.MaxPoint.y < (v = s->cen.y + r)) {
            box.MaxPoint.y = v;
        }
        if (box.MaxPoint.z < (v = s->cen.z + r)) {
            box.MaxPoint.z = v;
        }
    }
}
#endif

// 95.97%: stack slots and the order of the first vector's stores differ (see docs/problematic_functions.md).
INCLUDE_ASM("_Unknown/cRiderSphereTree", GetMaskBoundBox__C16cRiderSphereTreeR8t4VectorT1);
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

INCLUDE_ASM("_Unknown/cRiderSphereTree", IsRiderCollision__16cRiderSphereTreeRC16cRiderSphereTreeR8t4VectorT2);

#ifdef SKIP_ASM
// Tests the bounding spheres, then each of this tree's spheres against the other's bounding sphere and spheres.
// On the first overlap, direction gets the push out of it and position the contact point.
bool cRiderSphereTree::IsRiderCollision(const cRiderSphereTree& other, t4Vector& direction, t4Vector& position)
{
    t4Vector diff;
    float rad = other.boundRad + boundRad;
    diff = other.boundCen - boundCen;
    float distSq = diff * diff;
    float radSq = rad * rad;
    if (radSq < distSq) {
        return false;
    }
    for (int i = 0; i < listLen; i++) {
        rad = other.boundRad + sphList[i].rad;
        diff = other.boundCen - sphList[i].cen;
        distSq = diff * diff;
        radSq = rad * rad;
        if (radSq < distSq) {
            continue;
        }
        for (int j = 0; j < other.listLen; j++) {
            rad = other.sphList[j].rad + sphList[i].rad;
            diff = other.sphList[j].cen - sphList[i].cen;
            distSq = diff * diff;
            radSq = rad * rad;
            if (!(radSq < distSq)) {
                t4Vector normal = !diff;
                float depth = rad - EA::Math::fSqrt(distSq);
                direction = normal * depth;
                position = sphList[i].cen - normal * (sphList[i].rad - depth);
                return true;
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cRiderSphereTree", IsTriCollision__16cRiderSphereTreeRC8t4VectorN31R8t4VectorT5);

INCLUDE_ASM("_Unknown/cRiderSphereTree", Is2SidedTriCollision__16cRiderSphereTreeRC8t4VectorN31R8t4VectorT5);

INCLUDE_ASM("_Unknown/cRiderSphereTree", IsBoxCollision__16cRiderSphereTreeRC8t3VectorT1R8t4VectorT3);
