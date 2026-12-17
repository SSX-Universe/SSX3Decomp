#include "common.h"
#include "snd.h"
#include "sndblkdecf.h"
#include <string.h>

/* The 16-bit PCM one-shot filter's state (PSP names). Size 0x2C. */
typedef struct UNPACKFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ char* psample;
    /* 0x20 */ unsigned int curframe;
    /* 0x24 */ unsigned int totalframes;
    /* 0x28 */ int bits16;
} UNPACKFSTATE;

INCLUDE_ASM("snd/mix/supf", SFILTER_unpackfgetframe__FPv);
#ifdef SKIP_ASM
int SFILTER_unpackfgetframe(void* pstate)
{
    return ((UNPACKFSTATE*)pstate)->curframe;
}
#endif

INCLUDE_ASM("snd/mix/supf", SFILTER_unpackf__FPviT0T0i);
#ifdef SKIP_ASM
// Converts framestoup frames of the sample to floats, zero-filling past its end; -1 once it has ended.
int SFILTER_unpackf(void* pstate, int framestoup, void* psrcp, void* pdstp, int requester)
{
    UNPACKFSTATE* pups = (UNPACKFSTATE*)pstate;
    float* pdst = (float*)pdstp;
    unsigned int startframe = pups->curframe;
    unsigned int end = pups->totalframes;
    if (startframe >= end) {
        return -1;
    }
    pups->curframe = startframe + framestoup;
    if (startframe + framestoup < end) {
        if (pups->bits16) {
            MIXI_convert16tofloat(framestoup, (short*)pups->psample + startframe, pdst);
        }
    } else {
        int midframe = end - startframe;
        if (pups->bits16) {
            MIXI_convert16tofloat(midframe, (short*)pups->psample + startframe, pdst);
        }
        memset(pdst + midframe, 0, (framestoup - midframe) * 4);
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/supf", SFILTER_unpackfinit__FPvP16UNPACKINITPARAMS);
#ifdef SKIP_ASM
void SFILTER_unpackfinit(void* pupsin, UNPACKINITPARAMS* pupip)
{
    UNPACKFSTATE* pups = (UNPACKFSTATE*)pupsin;
    pups->sfn.filterfn = SFILTER_unpackf;
    pups->psample = (char*)pupip->psample;
    pups->curframe = 0;
    pups->totalframes = pupip->totalframes;
    pups->bits16 = pupip->bits16;
    pupip->unpackgetframe = SFILTER_unpackfgetframe;
    pups->sfn.restorefn = 0;
}
#endif
