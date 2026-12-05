#include "common.h"

INCLUDE_ASM("util/noisefunctions", noiseValue__Ff);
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

INCLUDE_ASM("util/noisefunctions", perlinNoise__Ffi);
#ifdef SKIP_ASM
float noiseValue(float x);

// Sums octaves of noiseValue, doubling the frequency and halving the amplitude each time; the last octave is
// added twice.
float perlinNoise(float x, int octaves)
{
    float total = 0.0f;
    float amplitude = 1.0f;
    float frequency = 1.0f;
    float value = 0.0f;
    for (int i = 0; i < octaves; i++) {
        value = noiseValue(x * frequency) * amplitude;
        frequency += frequency;
        amplitude *= 0.5f;
        total += value;
    }
    return total + value;
}
#endif
