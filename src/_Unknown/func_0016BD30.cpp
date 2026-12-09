#include "common.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_0016BD30", func_0016BD30);
#ifdef SKIP_ASM
// Wraps an angle into a turn centred on 0, then clamps it to a quarter turn either way (unnamed).
extern "C" void func_0016BD30(float* angle)
{
    *angle = minradian(*angle);
    *angle = bracket(-1.5707964f, *angle, 1.5707964f);
}
#endif
