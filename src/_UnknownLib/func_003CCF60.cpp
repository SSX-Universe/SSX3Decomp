#include "common.h"
#include "sndblkdecf.h"

INCLUDE_ASM("_UnknownLib/func_003CCF60", Feed__Q23Snd12CEAXABLKDecfPvii);
#ifdef SKIP_ASM
// Gives the decoder data to decode; -1 for no data or while it still has samples left.
int Snd::CEAXABLKDecf::Feed(void* pSampleData, int sampleDataSize, int numSamples)
{
    if (pSampleData == 0) {
        return -1;
    }
    if (xav.numsamples != 0) {
        return -1;
    }
    xav.numsamples = numSamples;
    xav.sampledatasize = sampleDataSize;
    xap.psrc = (unsigned char*)pSampleData;
    return 0;
}
#endif
