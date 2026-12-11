#include "common.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_0016BE90", clampTo0To30__FPf);
#ifdef SKIP_ASM
// Clamps the float to 0.0f..30.0f (unnamed).
void clampTo0To30(float* value)
{
    *value = bracket(0.0f, *value, 30.0f);
}
#endif
