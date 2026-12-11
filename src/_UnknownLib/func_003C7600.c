#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C7600", MIXI_interpolateto0);
#ifdef SKIP_ASM
// Fades a leftover level out over the first 16 samples of a buffer (sample i gets level * (16 - i) / 17), then clears
// it (devvy: MIXI_interpolateto0). The level is what voices stopped since the last slice left on that output.
void MIXI_interpolateto0(float* amount, float* buckets)
{
    buckets[0] = (float)(buckets[0] + (*amount * 0.9411765f));
    buckets[1] = (float)(buckets[1] + (*amount * 0.88235295f));
    buckets[2] = (float)(buckets[2] + (*amount * 0.8235294f));
    buckets[3] = (float)(buckets[3] + (*amount * 0.7647059f));
    buckets[4] = (float)(buckets[4] + (*amount * 0.7058824f));
    buckets[5] = (float)(buckets[5] + (*amount * 0.64705884f));
    buckets[6] = (float)(buckets[6] + (*amount * 0.5882353f));
    buckets[7] = (float)(buckets[7] + (*amount * 0.5294118f));
    buckets[8] = (float)(buckets[8] + (*amount * 0.47058824f));
    buckets[9] = (float)(buckets[9] + (*amount * 0.4117647f));
    buckets[10] = (float)(buckets[10] + (*amount * 0.3529412f));
    buckets[11] = (float)(buckets[11] + (*amount * 0.29411766f));
    buckets[12] = (float)(buckets[12] + (*amount * 0.23529412f));
    buckets[13] = (float)(buckets[13] + (*amount * 0.1764706f));
    buckets[14] = (float)(buckets[14] + (*amount * 0.11764706f));
    buckets[15] = (float)(buckets[15] + (*amount * 0.05882353f));
    *amount = 0.0f;
}
#endif
