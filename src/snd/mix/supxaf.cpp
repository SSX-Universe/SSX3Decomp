#include "common.h"
#include "snd.h"
#include "sndblkdecf.h"
#include <string.h>

/* The EA-XA one-shot decoder filter's state (PSP names). Size 0x2C. */
typedef struct UNPACKXAFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ Snd::CEAXABLKDecf* pDecoder;
    /* 0x20 */ unsigned char* psample;
    /* 0x24 */ int totalframes;
    /* 0x28 */ int curframe;
} UNPACKXAFSTATE;

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxaf__FPviT0T0i);
#ifdef SKIP_ASM
// Decodes framestoup frames, zero-filling past the end of the sample; -1 once it has ended.
int SFILTER_unpackxaf(void* pstate, int framestoup, void* psrcp, void* pdstv, int requester)
{
    UNPACKXAFSTATE* pups = (UNPACKXAFSTATE*)pstate;
    float* pdst = (float*)pdstv;
    int framesdecoded;
    if (pups->curframe >= pups->totalframes) {
        return -1;
    }
    framesdecoded = pups->pDecoder->Decode(&pdst, framestoup);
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

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackgetframexaf__FPv);
#ifdef SKIP_ASM
int SFILTER_unpackgetframexaf(void* pstate)
{
    return ((UNPACKXAFSTATE*)pstate)->curframe;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxafrestore__FPv);
#ifdef SKIP_ASM
void SFILTER_unpackxafrestore(void* pstate)
{
    UNPACKXAFSTATE* pups = (UNPACKXAFSTATE*)pstate;
    if (pups->pDecoder != 0) {
        delete pups->pDecoder;
    }
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxafinit__FPvP16UNPACKINITPARAMS);
#ifdef SKIP_ASM
void SFILTER_unpackxafinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKXAFSTATE* pups = (UNPACKXAFSTATE*)pstate;
    pups->sfn.filterfn = SFILTER_unpackxaf;
    pups->sfn.restorefn = SFILTER_unpackxafrestore;
    pups->psample = (unsigned char*)pupip->psample;
    pups->totalframes = pupip->totalframes;
    pups->curframe = 0;
    pups->pDecoder = new Snd::CEAXABLKDecf;
    pupip->unpackgetframe = SFILTER_unpackgetframexaf;
    pups->pDecoder->Feed(pups->psample, pups->totalframes * 4, pups->totalframes);
}
#endif
