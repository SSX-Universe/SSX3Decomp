#include "common.h"
#include "vector.h"

INCLUDE_ASM("_Unknown/func_00317B50", setPlaneFacing__FP8t4VectorN30);
#ifdef SKIP_ASM
// The plane through a point with a normal: w = -dot(normal, point). Inlined in the original.
static inline void SetPlane(t4Vector* out, const t4Vector& normal, const t4Vector& point)
{
    *out = normal;
    out->w = (normal * -1.0f) * point;
}

// Sets a half-space: the plane through point with the normal, flipped so that frontPoint ends up on its positive
// side (devvy: tSemiSpace_set).
void setPlaneFacing(t4Vector* out, t4Vector* normal, t4Vector* point, t4Vector* frontPoint)
{
    SetPlane(out, *normal, *point);
    if (*out * *frontPoint < 0.0f) {
        SetPlane(out, *normal * -1.0f, *point);
    }
}
#endif
