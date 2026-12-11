#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C7828", MIXI_interpolatemix);
#ifdef SKIP_ASM
// Mixes 16 samples into a buffer while ramping the gain (MIXI_interpolatemix in the DevvyDont decomp; name kept
// func_): sample i is added with the gain from + (to - from) * (i + 1) / 17.
void MIXI_interpolatemix(float* input, float* accum, float from, float to)
{
    float step = (to - from) * 0.05882353f;
    accum[0] = accum[0] + input[0] * (from + step);
    accum[1] = accum[1] + input[1] * (from + 2.0f * step);
    accum[2] = accum[2] + input[2] * (from + step * 3.0f);
    accum[3] = accum[3] + input[3] * (from + step * 4.0f);
    accum[4] = accum[4] + input[4] * (from + step * 5.0f);
    accum[5] = accum[5] + input[5] * (from + step * 6.0f);
    accum[6] = accum[6] + input[6] * (from + step * 7.0f);
    accum[7] = accum[7] + input[7] * (from + step * 8.0f);
    accum[8] = accum[8] + input[8] * (from + step * 9.0f);
    accum[9] = accum[9] + input[9] * (from + step * 10.0f);
    accum[10] = accum[10] + input[10] * (from + step * 11.0f);
    accum[11] = accum[11] + input[11] * (from + step * 12.0f);
    accum[12] = accum[12] + input[12] * (from + step * 13.0f);
    accum[13] = accum[13] + input[13] * (from + step * 14.0f);
    accum[14] = accum[14] + input[14] * (from + step * 15.0f);
    accum[15] = accum[15] + input[15] * (from + step * 16.0f);
}
#endif
