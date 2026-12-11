#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CAB28", determineaction);
#ifdef SKIP_ASM
// Picks between two candidate steps for a position n and a ratio t (name unknown). *data points at a byte stream
// whose first byte is a step size; *err is the running error. Returns the step chosen (0, +step or -step) and
// advances the stream.
int determineaction(int n, unsigned char** data, float* err, float t)
{
    int step = **data + n / 2;
    float x;
    float y;
    float ax;
    if (t < 1.0f) {
        x = ((float)n + *err) - t * (float)n;
        y = ((float)(2 * n - step) + *err) - (t + t) * (float)n;
        ax = x;
        if (x < 0.0f) {
            ax = -x;
        }
        if (ax < (y < 0.0f ? -y : y)) {
            *data = *data + 1;
            *err = x;
            return 0;
        }
        *data = *data + 2;
        *err = y;
        return -step;
    }
    x = ((float)n + *err) - t * (float)n;
    y = ((float)(n + step) + *err) - t * (float)n;
    ax = x;
    if (x < 0.0f) {
        ax = -x;
    }
    if (ax < (y < 0.0f ? -y : y)) {
        *data = *data + 1;
        *err = x;
        return 0;
    }
    *data = *data + 1;
    *err = y;
    return step;
}
#endif
