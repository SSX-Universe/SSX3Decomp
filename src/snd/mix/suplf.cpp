#include "common.h"
#include "snd.h"
#include "sndblkdecf.h"
#include <string.h>

/* The 16-bit PCM looped filter's state (PSP names). Size 0x30. */
typedef struct UNPACKLFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ char* psample;
    /* 0x20 */ unsigned int curframe;
    /* 0x24 */ unsigned int sustainstart;
    /* 0x28 */ unsigned int sustainend;
    /* 0x2C */ int bits16;
} UNPACKLFSTATE;

INCLUDE_ASM("snd/mix/suplf", SFILTER_unpacklfgetframe__FPv);
#ifdef SKIP_ASM
int SFILTER_unpacklfgetframe(void* pstate)
{
    return ((UNPACKLFSTATE*)pstate)->curframe;
}
#endif

INCLUDE_ASM("snd/mix/suplf", SFILTER_unpacklf__FPviT0T0i);
#ifdef SKIP_ASM
// Converts framestoup frames of the sample to floats, jumping back to the sustain start after the sustain end.
int SFILTER_unpacklf(void* pstate, int framestoup, void* psrcp, void* pdstv, int requester)
{
    UNPACKLFSTATE* pups = (UNPACKLFSTATE*)pstate;
    float* pdst = (float*)pdstv;
    while (framestoup > 0) {
        int maxframes = pups->sustainend - pups->curframe + 1;
        if (framestoup < maxframes) {
            maxframes = framestoup;
        }
        if (pups->bits16) {
            MIXI_convert16tofloat(maxframes, (short*)pups->psample + pups->curframe, pdst);
        }
        pups->curframe += maxframes;
        pdst += maxframes;
        framestoup -= maxframes;
        if (pups->sustainend < pups->curframe) {
            pups->curframe = pups->sustainstart;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/suplf", SFILTER_unpacklfinit__FPvP16UNPACKINITPARAMS);
#ifdef SKIP_ASM
void SFILTER_unpacklfinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKLFSTATE* pups = (UNPACKLFSTATE*)pstate;
    pups->sfn.filterfn = SFILTER_unpacklf;
    pups->psample = (char*)pupip->psample;
    pups->curframe = 0;
    pups->sustainstart = pupip->sustainstart;
    pups->sustainend = pupip->sustainend;
    pups->bits16 = pupip->bits16;
    pupip->unpackgetframe = SFILTER_unpacklfgetframe;
}
#endif
