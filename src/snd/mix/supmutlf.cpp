#include "common.h"
#include "snd.h"
#include "sndblkdecf.h"
#include <string.h>

/* The MicroTalk looped decoder filter's state (PSP names). Size 0x30. */
typedef struct UNPACKMTLFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ Snd::CMTBLKDecf* pDecoder;
    /* 0x20 */ int curframe;
    /* 0x24 */ int loopstart;
    /* 0x28 */ int loopend;
    /* 0x2C */ void* ploop;
} UNPACKMTLFSTATE;

INCLUDE_ASM("snd/mix/supmutlf", SFILTER_unpackgetframemtlf__FPv);
#ifdef SKIP_ASM
int SFILTER_unpackgetframemtlf(void* pstate)
{
    return ((UNPACKMTLFSTATE*)pstate)->curframe;
}
#endif

INCLUDE_ASM("snd/mix/supmutlf", SFILTER_unpackmtlf__FPviT0T0i);
#ifdef SKIP_ASM
// Decodes framestoup frames, refeeding the loop each time the decoder runs dry.
int SFILTER_unpackmtlf(void* pstate, int framestoup, void* psrcp, void* pdstp, int requester)
{
    UNPACKMTLFSTATE* pups = (UNPACKMTLFSTATE*)pstate;
    float* pdst = (float*)pdstp;
    while (framestoup > 0) {
        int framesdecoded = pups->pDecoder->Decode(&pdst, framestoup);
        pdst += framesdecoded;
        pups->curframe += framesdecoded;
        framestoup -= framesdecoded;
        if (framesdecoded < framestoup) {
            Snd::MTFSTATE mts;
            int size;
            pups->curframe = pups->loopstart;
            mts.bufframes = 0;
            mts.shiftreg = 0;
            mts.doWholeInit = 1;
            pups->pDecoder->SetState(&mts, 0);
            size = pups->loopend - pups->loopstart + 1;
            pups->pDecoder->Feed(pups->ploop, size * 4, size);
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/supmutlf", SFILTER_unpackmtlfrestore__FPv);
#ifdef SKIP_ASM
void SFILTER_unpackmtlfrestore(void* pstate)
{
    UNPACKMTLFSTATE* pups = (UNPACKMTLFSTATE*)pstate;
    if (pups->pDecoder != 0) {
        delete pups->pDecoder;
    }
}
#endif

INCLUDE_ASM("snd/mix/supmutlf", SFILTER_unpackmtlfinit__FPvP16UNPACKINITPARAMS);
#ifdef SKIP_ASM
void SFILTER_unpackmtlfinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKMTLFSTATE* pups = (UNPACKMTLFSTATE*)pstate;
    Snd::MTFSTATE mts;
    pups->sfn.filterfn = SFILTER_unpackmtlf;
    pups->sfn.restorefn = SFILTER_unpackmtlfrestore;
    pups->ploop = pupip->ploopstart;
    pups->curframe = 0;
    pups->loopstart = pupip->sustainstart;
    pups->loopend = pupip->sustainend;
    pups->pDecoder = new Snd::CMTBLKDecf;
    Snd::MTFSTATE status = pups->pDecoder->GetState();
    mts = status;
    mts.doWholeInit = 1;
    pups->pDecoder->SetState(&mts, 0);
    pups->pDecoder->Feed(pupip->psample, pups->loopstart * 4, pups->loopstart);
    pupip->unpackgetframe = SFILTER_unpackgetframemtlf;
}
#endif
