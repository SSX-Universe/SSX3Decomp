#include "common.h"
#include "sndfilter.h"

/* The EA-XA one-shot decoder filter's state (PSP names). Size 0x2C. */
typedef struct UNPACKXAFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ CEAXABLKDecf* pDecoder;
    /* 0x20 */ unsigned char* psample;
    /* 0x24 */ int totalframes;
    /* 0x28 */ int curframe;
} UNPACKXAFSTATE;

void* memset(void* dest, int value, unsigned int size);

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxaf);
#ifdef SKIP_ASM
// Decodes framestoup frames, zero-filling past the end of the sample; -1 once it has ended.
int SFILTER_unpackxaf(UNPACKXAFSTATE* pups, int framestoup, float* psrcp, float* pdst)
{
    int framesdecoded;
    if (pups->curframe >= pups->totalframes) {
        return -1;
    }
    framesdecoded = Decode__Q23Snd12CEAXABLKDecfPPfi(pups->pDecoder, &pdst, framestoup);
    pups->curframe += framesdecoded;
    pdst += framesdecoded;
    if (framesdecoded < framestoup) {
        framestoup -= framesdecoded;
        memset(pdst, 0, framestoup * 4);
        framesdecoded += framestoup;
    }
    return framesdecoded;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackgetframexaf);
#ifdef SKIP_ASM
int SFILTER_unpackgetframexaf(void* pstate)
{
    return ((UNPACKXAFSTATE*)pstate)->curframe;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxafrestore);
#ifdef SKIP_ASM
void SFILTER_unpackxafrestore(UNPACKXAFSTATE* pups)
{
    if (pups->pDecoder != 0) {
        __dl__Q23Snd12CEAXABLKDecfPv(pups->pDecoder);
    }
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxafinit);
#ifdef SKIP_ASM
void SFILTER_unpackxafinit(UNPACKXAFSTATE* pups, UNPACKINITPARAMS* pupip)
{
    pups->sfn.filterfn = (SFILTERFN)SFILTER_unpackxaf;
    pups->sfn.restorefn = (SFILTERRESTOREFN)SFILTER_unpackxafrestore;
    pups->psample = pupip->psample;
    pups->totalframes = pupip->totalframes;
    pups->curframe = 0;
    pups->pDecoder = __Q23Snd12CEAXABLKDecf(__nw__Q23Snd12CEAXABLKDecfUi(0xA8));
    pupip->unpackgetframe = SFILTER_unpackgetframexaf;
    Feed__Q23Snd12CEAXABLKDecfPvii(pups->pDecoder, pups->psample, pups->totalframes * 4, pups->totalframes);
}
#endif
