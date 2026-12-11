#include "common.h"
#include "eamath.h"

void wrapRadians(float* angle);

INCLUDE_ASM("_Unknown/func_0016BDA0", wrapDegrees__FPf);
#ifdef SKIP_ASM
// Wraps an angle in degrees into a turn centred on 0, through wrapRadians in radians (unnamed).
void wrapDegrees(float* angle)
{
    float radians = deg2rad(*angle);
    wrapRadians(&radians);
    *angle = radians * 57.295776f; // 180 / pi
}
#endif
