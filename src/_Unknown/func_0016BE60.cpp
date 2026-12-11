#include "common.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_0016BE60", clampTo0To10__FPf);
#ifdef SKIP_ASM
// Clamps the float to 0.0f..10.0f (unnamed).
void clampTo0To10(float* value)
{
    *value = bracket(0.0f, *value, 10.0f);
}
#endif
