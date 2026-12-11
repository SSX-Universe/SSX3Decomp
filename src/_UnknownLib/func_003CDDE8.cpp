#include "common.h"
#include "sndblkdecf.h"

INCLUDE_ASM("_UnknownLib/func_003CDDE8", Feed__Q23Snd10CMTBLKDecfPvii);
#ifdef SKIP_ASM
// Gives the decoder data to decode and starts the bit reader on it; -1 for no data or while it still has samples
// left. With codec version 1 a first byte of 0xEE marks raw PCM samples following the frame.
int Snd::CMTBLKDecf::Feed(void* pSampleData, int sampleDataSize, int numSamples)
{
    unsigned char* data = (unsigned char*)pSampleData;
    int version;
    if (data == 0) {
        return -1;
    }
    if (mRemainingSamples != 0) {
        return -1;
    }
    version = mCodecVersion;
    mRemainingSamples = numSamples;
    mSampleDataSize = sampleDataSize;
    mbufframes = 0;
    mpSrc = data;
    if (version == 1) {
        if (*data == 0xEE) {
            mHasPCMData = version;
        } else {
            mHasPCMData = 0;
        }
        initmut(data + 1, &mutstate, mdoWholeInit);
    } else {
        initmut(data, &mutstate, mdoWholeInit);
    }
    return 0;
}
#endif
