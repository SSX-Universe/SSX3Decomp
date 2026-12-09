#include "common.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_0016BCB8", func_0016BCB8__FPf);
#ifdef SKIP_ASM
// Clamps the float to -3000.0f..3000.0f (unnamed).
void func_0016BCB8(float* value)
{
    *value = bracket(-3000.0f, *value, 3000.0f);
}
#endif
