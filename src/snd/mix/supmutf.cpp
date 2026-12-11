#include "common.h"
#include "snd.h"
#include "sndblkdecf.h"
#include <string.h>

/* The MicroTalk one-shot decoder filter's state (PSP names). Size 0x2C. */
typedef struct UNPACKMTFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ unsigned int totalframes;
    /* 0x20 */ unsigned int curframe;
    /* 0x24 */ int platformver;
    /* 0x28 */ Snd::CMTBLKDecf* pDecoder;
} UNPACKMTFSTATE;

INCLUDE_ASM("snd/mix/supmutf", SFILTER_unpackgetframemtf__FPv);
#ifdef SKIP_ASM
int SFILTER_unpackgetframemtf(void* pstate)
{
    return ((UNPACKMTFSTATE*)pstate)->curframe;
}
#endif

INCLUDE_ASM("snd/mix/supmutf", SFILTER_unpackmtf__FPviT0T0i);
#ifdef SKIP_ASM
// Reads framestoup frames, zeroing any the source can't supply.
int SFILTER_unpackmtf(void* pstate, int framestoup, void* psrcp, void* pdstv, int requester)
{
    UNPACKMTFSTATE* pups = (UNPACKMTFSTATE*)pstate;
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
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/supmutf", SFILTER_unpackmtfrestore__FPv);
#ifdef SKIP_ASM
void SFILTER_unpackmtfrestore(void* pstate)
{
    UNPACKMTFSTATE* pups = (UNPACKMTFSTATE*)pstate;
    if (pups->pDecoder != 0) {
        delete pups->pDecoder;
    }
}
#endif

INCLUDE_ASM("snd/mix/supmutf", SFILTER_unpackmtfinit__FPvP16UNPACKINITPARAMS);
#ifdef SKIP_ASM
void SFILTER_unpackmtfinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKMTFSTATE* pups = (UNPACKMTFSTATE*)pstate;
    Snd::MTFSTATE mts;
    pups->sfn.filterfn = SFILTER_unpackmtf;
    pups->totalframes = pupip->totalframes;
    pups->curframe = 0;
    pups->platformver = pupip->platformver;
    pupip->unpackgetframe = SFILTER_unpackgetframemtf;
    pups->sfn.restorefn = SFILTER_unpackmtfrestore;
    pups->pDecoder = new Snd::CMTBLKDecf;
    Snd::MTFSTATE status = pups->pDecoder->GetState();
    mts = status;
    mts.doWholeInit = 1;
    pups->pDecoder->SetState(&mts, 0);
    if (pups->platformver < 3) {
        pups->pDecoder->SetCodecVersion(0);
    } else {
        pups->pDecoder->SetCodecVersion(1);
    }
    pups->pDecoder->Feed(pupip->psample, pups->totalframes * 4, pups->totalframes);
}
#endif
