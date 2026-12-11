#include "common.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_0016BCE0", wrapRadians__FPf);
#ifdef SKIP_ASM
// Wraps an angle in radians into a turn centred on 0 (unnamed).
void wrapRadians(float* angle)
{
    *angle = minradian(*angle);
}
#endif
