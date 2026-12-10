#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CAA28", func_003CAA28);
#ifdef SKIP_ASM
// Cross-fades a window of samples with itself shifted by shift frames, the splice of the time-stretcher (crossfade in
// DevvyDont's decomp; name kept func_): for a positive shift the weight runs from 1 down to 0 over the window, blending
// a[i] with a[i - shift] and, for the last shift frames, the next window b with a; a negative shift ramps the other way.
void func_003CAA28(float* a, float* b, float* out, int n, int shift)
{
    float weight, step;
    int i;

    if (shift > 0) {
        step = -1.0f / n;
        weight = 1.0f;
    } else {
        shift = -shift;
        step = 1.0f / n;
        weight = 0.0f;
    }
    for (i = shift; i < n; i++) {
        out[i - shift] = weight * a[i] + (1.0f - weight) * a[i - shift];
        weight += step;
    }
    for (i = 0; i < shift; i++) {
        out[n - shift + i] = weight * b[i] + (1.0f - weight) * a[n - shift + i];
        weight += step;
    }
}
#endif
