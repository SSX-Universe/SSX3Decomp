#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CD590", func_003CD590);
#ifdef SKIP_ASM
// Converts MicroTalk's 12 reflection coefficients into the 12 coefficients of the synthesis filter (lattice to direct
// form, done through the impulse response; reftolpc in DevvyDont's decomp, name kept func_).
void func_003CD590(float* coeffs, float* out)
{
    float work[12];
    float y[12];
    int i, j;
    float sum;

    for (j = 10; j >= 0; j--) {
        work[j + 1] = coeffs[j];
    }
    work[0] = 1.0f;
    for (i = 0; i < 12; i++) {
        sum = -coeffs[11] * work[11];
        for (j = 10; j >= 0; j--) {
            sum -= coeffs[j] * work[j];
            work[j + 1] = coeffs[j] * sum + work[j];
        }
        work[0] = sum;
        y[i] = sum;
        {
            int k;
            for (k = 0; k < i; k++) {
                sum -= out[k] * y[i - k - 1];
            }
        }
        out[i] = sum;
    }
}
#endif
