#include "common.h"
#include "eamath.h"

void func_0016BD30(float* angle);

INCLUDE_ASM("_Unknown/func_0016BDE8", func_0016BDE8__FPf);
#ifdef SKIP_ASM
// Wraps an angle in degrees and clamps it to a quarter turn either way, through func_0016BD30 in radians (unnamed).
void func_0016BDE8(float* angle)
{
    float radians = deg2rad(*angle);
    func_0016BD30(&radians);
    *angle = radians * 57.295776f; // 180 / pi
}
#endif
