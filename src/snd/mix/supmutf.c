#include "common.h"
#include "sndfilter.h"

/* The MicroTalk one-shot decoder filter's state (PSP names). Size 0x2C. */
typedef struct UNPACKMTFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ unsigned int totalframes;
    /* 0x20 */ unsigned int curframe;
    /* 0x24 */ int platformver;
    /* 0x28 */ CMTBLKDecf* pDecoder;
} UNPACKMTFSTATE;

void* memset(void* dest, int value, unsigned int size);

INCLUDE_ASM("snd/mix/supmutf", SFILTER_unpackgetframemtf);
#ifdef SKIP_ASM
int SFILTER_unpackgetframemtf(void* pstate)
{
    return ((UNPACKMTFSTATE*)pstate)->curframe;
}
#endif

INCLUDE_ASM("snd/mix/supmutf", SFILTER_unpackmtf);
#ifdef SKIP_ASM
// Reads framestoup frames, zeroing any the source can't supply.
int SFILTER_unpackmtf(UNPACKMTFSTATE* pups, int framestoup, float* psrcp, float* pdst)
{
    int framesdecoded;
    if (pups->curframe >= pups->totalframes) {
        return -1;
    }
    framesdecoded = Decode__Q23Snd10CMTBLKDecfPPfi(pups->pDecoder, &pdst, framestoup);
    pups->curframe += framesdecoded;
    pdst += framesdecoded;
    if (framesdecoded < framestoup) {
        framestoup -= framesdecoded;
        memset(pdst, 0, framestoup * 4);
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/supmutf", SFILTER_unpackmtfrestore);
#ifdef SKIP_ASM
void SFILTER_unpackmtfrestore(UNPACKMTFSTATE* pups)
{
    if (pups->pDecoder != 0) {
        __dl__Q23Snd10CMTBLKDecfPv(pups->pDecoder);
    }
}
#endif

INCLUDE_ASM("snd/mix/supmutf", SFILTER_unpackmtfinit);
#ifdef SKIP_ASM
void SFILTER_unpackmtfinit(UNPACKMTFSTATE* pups, UNPACKINITPARAMS* pupip)
{
    MTFSTATE mts;
    MTFSTATE status;
    pups->sfn.filterfn = (SFILTERFN)SFILTER_unpackmtf;
    pups->totalframes = pupip->totalframes;
    pups->curframe = 0;
    pups->platformver = pupip->platformver;
    pupip->unpackgetframe = SFILTER_unpackgetframemtf;
    pups->sfn.restorefn = (SFILTERRESTOREFN)SFILTER_unpackmtfrestore;
    pups->pDecoder = __Q23Snd10CMTBLKDecf(__nw__Q23Snd10CMTBLKDecfUi(0xD68));
    status = GetState__Q23Snd10CMTBLKDecf(pups->pDecoder);
    mts = status;
    mts.doWholeInit = 1;
    SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi(pups->pDecoder, &mts, 0);
    if (pups->platformver < 3) {
        SetCodecVersion__Q23Snd10CMTBLKDecfi(pups->pDecoder, 0);
    } else {
        SetCodecVersion__Q23Snd10CMTBLKDecfi(pups->pDecoder, 1);
    }
    Feed__Q23Snd10CMTBLKDecfPvii(pups->pDecoder, pupip->psample, pups->totalframes * 4, pups->totalframes);
}
#endif
