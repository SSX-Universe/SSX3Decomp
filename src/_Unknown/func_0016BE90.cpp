#include "common.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_0016BE90", func_0016BE90__FPf);
#ifdef SKIP_ASM
// Clamps the float to 0.0f..30.0f (unnamed).
void func_0016BE90(float* value)
{
    *value = bracket(0.0f, *value, 30.0f);
}
#endif
