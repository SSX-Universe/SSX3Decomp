#include "common.h"

INCLUDE_ASM("_Unknown/func_002D1928", perlinNoise__Ffi);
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
