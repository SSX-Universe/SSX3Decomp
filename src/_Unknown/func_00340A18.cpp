#include "common.h"
#include "intersect/worldsphere.h"

INCLUDE_ASM("_Unknown/func_00340A18", GetIdealParam__C12cWorldSphere);
#ifdef SKIP_ASM
// Twice the radius, or -1 for a low-precision test (PSP name).
float cWorldSphere::GetIdealParam() const
{
    if (mPrecision == kIntPrecision_Low)
        return -1.0f;
    return rad * 2.0f;
}
#endif
