#include "common.h"
#include "eamath.h"

void wrapClampRadians(float* angle);

INCLUDE_ASM("_Unknown/func_0016BDE8", wrapClampDegrees__FPf);
#ifdef SKIP_ASM
// Wraps an angle in degrees and clamps it to a quarter turn either way, through wrapClampRadians in radians (unnamed).
void wrapClampDegrees(float* angle)
{
    float radians = deg2rad(*angle);
    wrapClampRadians(&radians);
    *angle = radians * 57.295776f; // 180 / pi
}
#endif
