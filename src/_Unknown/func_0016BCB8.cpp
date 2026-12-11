#include "common.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_0016BCB8", clampTo3000__FPf);
#ifdef SKIP_ASM
// Clamps the float to -3000.0f..3000.0f (unnamed).
void clampTo3000(float* value)
{
    *value = bracket(-3000.0f, *value, 3000.0f);
}
#endif
