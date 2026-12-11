#include "common.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_0016BC88", clampTo5To80__FPf);
#ifdef SKIP_ASM
// Clamps the float to 5.0f..80.0f (unnamed).
void clampTo5To80(float* value)
{
    *value = bracket(5.0f, *value, 80.0f);
}
#endif
