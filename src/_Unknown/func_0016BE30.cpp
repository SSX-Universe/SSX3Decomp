#include "common.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_0016BE30", func_0016BE30__FPf);
#ifdef SKIP_ASM
// Clamps the float to -180.0f..180.0f (unnamed).
void func_0016BE30(float* value)
{
    *value = bracket(-180.0f, *value, 180.0f);
}
#endif
