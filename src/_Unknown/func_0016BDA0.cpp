#include "common.h"
#include "eamath.h"

void func_0016BCE0(float* angle);

INCLUDE_ASM("_Unknown/func_0016BDA0", func_0016BDA0__FPf);
#ifdef SKIP_ASM
// Wraps an angle in degrees into a turn centred on 0, through func_0016BCE0 in radians (unnamed).
void func_0016BDA0(float* angle)
{
    float radians = deg2rad(*angle);
    func_0016BCE0(&radians);
    *angle = radians * 57.295776f; // 180 / pi
}
#endif
