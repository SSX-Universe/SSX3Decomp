#include "common.h"
#include "sndblkdecf.h"
#include "string.h"

INCLUDE_ASM("_UnknownLib/func_003CDE68", Decode__Q23Snd10CMTBLKDecfPPfi);
#ifdef SKIP_ASM
// Decodes up to numSamples samples into *pDstBuf: copies out of the decoded frame and decodes the next one whenever
// it runs out. With codec version 1 each frame may be followed by a patch of raw big-endian 16-bit samples that
// overwrites it from an offset. Returns the samples written, 0 at the end of the fed data.
int Snd::CMTBLKDecf::Decode(float** pDstBuf, int numSamples)
{
    int chunk = mbufframes;
    int n, rem;
    if (mRemainingSamples == 0) {
        return 0;
    }
    n = mRemainingSamples;
    if (numSamples < n)
        n = numSamples;
    mpDst = *pDstBuf;
    rem = n;
    while (rem > 0) {
        int bytes;
        if (rem < chunk)
            chunk = rem;
        bytes = chunk * 4;
        rem -= chunk;
        memcpy(mpDst, (char*)((0x1B0 - mbufframes) * 4 + (int)this) + 0x684, bytes);
        mpDst = (float*)((char*)mpDst + bytes);
        mbufframes -= chunk;
        if (rem > 0) {
            decodemut(&mutstate);
            mbufframes = 432;
            chunk = 432;
            if (mCodecVersion == 1) {
                unsigned char* src = mutstate.dataptr;
                unsigned char* pcmSrc;
                pcmSrc = mpSrc = src - 1;
                if (mHasPCMData != 0) {
                    unsigned char* pi = (unsigned char*)&mOffset;
                    unsigned char* pn = (unsigned char*)&mRawframes;
                    float* pcmDst;
                    short j;
                    char swapped[2];
                    pi[0] = pcmSrc[1];
                    pi[1] = pcmSrc[0];
                    pn[0] = src[2];
                    pn[1] = src[1];
                    pcmSrc += 4;
                    mpSrc = mpSrc + mRawframes * 2 + 4;
                    pcmDst = &mutstate.data[mOffset];
                    mutstate.dataptr = mpSrc + 1;
                    for (j = 0; j < mRawframes; j++) {
                        swapped[0] = pcmSrc[1];
                        swapped[1] = pcmSrc[0];
                        pcmSrc += 2;
                        *pcmDst++ = (float)*(short*)swapped;
                    }
                    mHasPCMData = 0;
                }
                if (*mpSrc == 238)
                    mHasPCMData = 1;
                mutstate.bitcount = 8;
                mutstate.shiftreg = *mutstate.dataptr;
                mutstate.dataptr++;
            }
        }
    }
    mRemainingSamples -= n;
    return n;
}
#endif
