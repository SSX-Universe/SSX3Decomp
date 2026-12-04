#include "common.h"
#include "intersect/riderspheretree.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_00329F98", IsRiderCollision__16cRiderSphereTreeRC16cRiderSphereTreeR8t4VectorT2);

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
