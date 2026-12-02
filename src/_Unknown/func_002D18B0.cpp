#include "common.h"

INCLUDE_ASM("_Unknown/func_002D18B0", noiseValue__Ff);
#ifdef SKIP_ASM
extern float D_00445AB0[]; // 160 noise samples, plus one for the wrap (see docs/unnamed_symbols.md)

// Interpolated noise from the table, x in table lengths.
float noiseValue(float x)
{
    x *= 160.0f;
    int i = (int)x;
    x -= (float)i;
    i %= 160;
    return D_00445AB0[i] * (1.0f - x) + D_00445AB0[i + 1] * x;
}
#endif
