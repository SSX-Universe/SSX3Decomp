#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CAA28", func_003CAA28);
#ifdef SKIP_ASM
// Crossfades: out[i] mixes a[i + shift] (weight w) with a[i] (weight 1 - w) while w ramps over n samples, then the
// last `shift` samples mix b (weight w) with a. A negative shift ramps up from 0 instead of down from 1 (name
// unknown).
void func_003CAA28(float* a, float* b, float* out, int n, int shift)
{
    float w;
    float step;
    if (shift > 0) {
        step = -1.0f / n;
        w = 1.0f;
    } else {
        shift = -shift;
        step = 1.0f / n;
        w = 0.0f;
    }
    if (shift < n) {
        float* far = a + shift;
        float* near = a;
        float* dest = out;
        int count = n - shift;
        do {
            *dest++ = w * *far++ + (1.0f - w) * *near++;
            w += step;
            count--;
        } while (count != 0);
    }
    if (shift > 0) {
        float* far = b;
        float* near = a + (n - shift);
        float* dest = out + (n - shift);
        int count = shift;
        do {
            *dest++ = w * *far++ + (1.0f - w) * *near++;
            w += step;
            count--;
        } while (count != 0);
    }
}
#endif
