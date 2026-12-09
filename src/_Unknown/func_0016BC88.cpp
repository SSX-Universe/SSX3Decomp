#include "common.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_0016BC88", func_0016BC88__FPf);
#ifdef SKIP_ASM
// Clamps the float to 5.0f..80.0f (unnamed).
void func_0016BC88(float* value)
{
    *value = bracket(5.0f, *value, 80.0f);
}
#endif
