#include "common.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_0016BEC0", clampTo10000__FPf);
#ifdef SKIP_ASM
// Clamps the float to -10000.0f..10000.0f (unnamed).
void clampTo10000(float* value)
{
    *value = bracket(-10000.0f, *value, 10000.0f);
}
#endif
