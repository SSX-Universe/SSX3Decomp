#include "common.h"
#include "sndfilter.h"

/* The 16-bit PCM one-shot filter's state (PSP names). Size 0x2C. */
typedef struct UNPACKFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ char* psample;
    /* 0x20 */ unsigned int curframe;
    /* 0x24 */ unsigned int totalframes;
    /* 0x28 */ int bits16;
} UNPACKFSTATE;

void* memset(void* dest, int value, unsigned int size);

INCLUDE_ASM("snd/mix/supf", SFILTER_unpackfgetframe);
#ifdef SKIP_ASM
int SFILTER_unpackfgetframe(void* pstate)
{
    return ((UNPACKFSTATE*)pstate)->curframe;
}
#endif

INCLUDE_ASM("snd/mix/supf", SFILTER_unpackf);
#ifdef SKIP_ASM
// Converts framestoup frames of the sample to floats, zero-filling past its end; -1 once it has ended.
int SFILTER_unpackf(UNPACKFSTATE* pups, int framestoup, float* psrcp, float* pdst)
{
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

INCLUDE_ASM("snd/mix/supf", SFILTER_unpackfinit);
#ifdef SKIP_ASM
void SFILTER_unpackfinit(UNPACKFSTATE* pups, UNPACKINITPARAMS* pupip)
{
    pups->sfn.filterfn = (SFILTERFN)SFILTER_unpackf;
    pups->psample = pupip->psample;
    pups->curframe = 0;
    pups->totalframes = pupip->totalframes;
    pups->bits16 = pupip->bits16;
    pupip->unpackgetframe = SFILTER_unpackfgetframe;
    pups->sfn.restorefn = 0;
}
#endif
