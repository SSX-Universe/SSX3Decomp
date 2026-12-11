#include "common.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_0016BD30", wrapClampRadians__FPf);
#ifdef SKIP_ASM
// Wraps an angle into a turn centred on 0, then clamps it to a quarter turn either way (unnamed).
void wrapClampRadians(float* angle)
{
    *angle = minradian(*angle);
    *angle = bracket(-1.5707964f, *angle, 1.5707964f);
}
#endif
