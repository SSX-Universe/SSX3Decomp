#include "common.h"
#include "sndfilter.h"

/* The MicroTalk looped decoder filter's state (PSP names). Size 0x30. */
typedef struct UNPACKMTLFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ CMTBLKDecf* pDecoder;
    /* 0x20 */ int curframe;
    /* 0x24 */ int loopstart;
    /* 0x28 */ int loopend;
    /* 0x2C */ void* ploop;
} UNPACKMTLFSTATE;

INCLUDE_ASM("snd/mix/supmutlf", SFILTER_unpackgetframemtlf);
#ifdef SKIP_ASM
int SFILTER_unpackgetframemtlf(void* pstate)
{
    return ((UNPACKMTLFSTATE*)pstate)->curframe;
}
#endif

INCLUDE_ASM("snd/mix/supmutlf", SFILTER_unpackmtlf);
#ifdef SKIP_ASM
// Decodes framestoup frames, refeeding the loop each time the decoder runs dry.
int SFILTER_unpackmtlf(UNPACKMTLFSTATE* pups, int framestoup, float* psrcp, float* pdst)
{
    while (framestoup > 0) {
        int framesdecoded = Decode__Q23Snd10CMTBLKDecfPPfi(pups->pDecoder, &pdst, framestoup);
        pdst += framesdecoded;
        pups->curframe += framesdecoded;
        framestoup -= framesdecoded;
        if (framesdecoded < framestoup) {
            MTFSTATE mts;
            int size;
            pups->curframe = pups->loopstart;
            mts.bufframes = 0;
            mts.shiftreg = 0;
            mts.doWholeInit = 1;
            SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi(pups->pDecoder, &mts, 0);
            size = pups->loopend - pups->loopstart + 1;
            Feed__Q23Snd10CMTBLKDecfPvii(pups->pDecoder, pups->ploop, size * 4, size);
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/supmutlf", SFILTER_unpackmtlfrestore);
#ifdef SKIP_ASM
void SFILTER_unpackmtlfrestore(UNPACKMTLFSTATE* pups)
{
    if (pups->pDecoder != 0) {
        __dl__Q23Snd10CMTBLKDecfPv(pups->pDecoder);
    }
}
#endif

INCLUDE_ASM("snd/mix/supmutlf", SFILTER_unpackmtlfinit);
#ifdef SKIP_ASM
void SFILTER_unpackmtlfinit(UNPACKMTLFSTATE* pups, UNPACKINITPARAMS* pupip)
{
    MTFSTATE mts;
    MTFSTATE status;
    pups->sfn.filterfn = (SFILTERFN)SFILTER_unpackmtlf;
    pups->sfn.restorefn = (SFILTERRESTOREFN)SFILTER_unpackmtlfrestore;
    pups->ploop = pupip->ploopstart;
    pups->curframe = 0;
    pups->loopstart = pupip->sustainstart;
    pups->loopend = pupip->sustainend;
    pups->pDecoder = __Q23Snd10CMTBLKDecf(__nw__Q23Snd10CMTBLKDecfUi(0xD68));
    status = GetState__Q23Snd10CMTBLKDecf(pups->pDecoder);
    mts = status;
    mts.doWholeInit = 1;
    SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi(pups->pDecoder, &mts, 0);
    Feed__Q23Snd10CMTBLKDecfPvii(pups->pDecoder, pupip->psample, pups->loopstart * 4, pups->loopstart);
    pupip->unpackgetframe = SFILTER_unpackgetframemtlf;
}
#endif
