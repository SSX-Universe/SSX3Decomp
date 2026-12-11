#include "common.h"
#include "sndblkdecf.h"

INCLUDE_ASM("_UnknownLib/func_003CDDB8", __Q23Snd10CMTBLKDecf);
#ifdef SKIP_ASM
Snd::CMTBLKDecf::CMTBLKDecf()
{
    mbufframes = 0;
    mCodecVersion = 1;
    mRemainingSamples = 0;
    mSampleDataSize = 0;
    mRawframes = 0;
    mOffset = 0;
    mdoWholeInit = 0;
    mHasPCMData = 0;
}
#endif
