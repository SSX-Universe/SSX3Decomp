#include "common.h"
#include "vector.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_00317C48", func_00317C48__FRC8t4VectorT0);
#ifdef SKIP_ASM
// The plane's normal as a vector with w 0.
static inline t4Vector DropW(const t4Vector& plane)
{
    t4Vector v = plane;
    v.w = 0.0f;
    return v;
}

// Whether two planes (normal xyz, offset w) are nearly the same: the offsets agree (a zero one within 0.1, else a
// ratio of 0.999 to 1.001) and the normals' dot product is at least 0.999. Devvy: tSemiSpace_isSimilar.
bool func_00317C48(const t4Vector& planeA, const t4Vector& planeB)
{
    float distA = planeA.w;
    if (distA == 0.0f) {
        if (EA::Math::fAbs(planeB.w) > 0.1f) {
            return false;
        }
    } else {
        float ratio = planeB.w / distA;
        if (ratio > 1.001f) {
            return false;
        }
        if (ratio < 0.999f) {
            return false;
        }
    }
    if (DropW(planeA) * DropW(planeB) < 0.999f) {
        return false;
    }
    return true;
}
#endif
