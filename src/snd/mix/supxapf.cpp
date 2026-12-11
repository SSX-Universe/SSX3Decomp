#include "common.h"
#include "snd.h"
#include "sndblkdecf.h"
#include <string.h>

/* The EA-XA packet decoder filter's state (PSP names). Size 0x3C. */
typedef struct UNPACKXAPFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ Snd::CEAXABLKDecf* pDecoder;
    /* 0x20 */ short* psample;                  /* the packet being decoded */
    /* 0x24 */ int totalframes;                 /* its frames */
    /* 0x28 */ int curframe;
    /* 0x2C */ int platformver;
    /* 0x30 */ int packetinstancehandle;
    /* 0x34 */ int prevframesunpacked;          /* frames written since the last packet */
    /* 0x38 */ unsigned char samplechan;
    /* 0x39 */ char pad[3];
} UNPACKXAPFSTATE;

INCLUDE_ASM("snd/mix/supxapf", SFILTER_unpackxapf__FPviT0T0i);
#ifdef SKIP_ASM
// Decodes up to framestoup frames, fetching the next packet when the current one runs out (older codec versions
// start each packet with the decoder history), and returns how many were decoded.
int SFILTER_unpackxapf(void* pstate, int framestoup, void* psrcp, void* pdstv, int requester)
{
    UNPACKXAPFSTATE* pups = (UNPACKXAPFSTATE*)pstate;
    float* pdst = (float*)pdstv;
    int setstate = 0;
    int retVal = 0;
    int continuation;
    float xas[2];
    if (pups->prevframesunpacked) {
        SNDPKTPLAYI_freeframes(pups->packetinstancehandle, pups->samplechan, pups->prevframesunpacked);
        pups->prevframesunpacked = 0;
    }
    while (framestoup > 0) {
        int framesdecoded = pups->pDecoder->Decode(&pdst, framestoup);
        pups->curframe += framesdecoded;
        pdst += framesdecoded;
        retVal += framesdecoded;
        pups->prevframesunpacked += framesdecoded;
        if (framesdecoded < framestoup) {
            framestoup -= framesdecoded;
            pups->psample = (short*)SNDPKTPLAYI_get(pups->packetinstancehandle, pups->samplechan, &pups->totalframes,
                                                    &continuation);
            if (pups->psample) {
                if (pups->platformver <= 2) {
                    setstate = 1;
                }
                if (setstate) {
                    xas[0] = pups->psample[0];
                    xas[1] = pups->psample[1];
                    pups->pDecoder->SetState((Snd::XAFSTATE*)xas);
                    pups->psample += 2;
                }
                pups->curframe = 0;
                pups->pDecoder->Feed(pups->psample, pups->totalframes * 4,
                                               pups->totalframes);
            } else {
                if (framestoup > 0 && pups->prevframesunpacked) {
                    memset(pdst, 0, framestoup * 4);
                }
                framestoup = 0;
            }
        } else {
            framestoup -= framesdecoded;
        }
    }
    return retVal;
}
#endif

INCLUDE_ASM("snd/mix/supxapf", SFILTER_unpackxapfrestore__FPv);
#ifdef SKIP_ASM
void SFILTER_unpackxapfrestore(void* pstate)
{
    UNPACKXAPFSTATE* pups = (UNPACKXAPFSTATE*)pstate;
    if (pups->pDecoder != 0) {
        delete pups->pDecoder;
    }
}
#endif

INCLUDE_ASM("snd/mix/supxapf", SFILTER_unpackxapfinit__FPvP16UNPACKINITPARAMS);
#ifdef SKIP_ASM
void SFILTER_unpackxapfinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKXAPFSTATE* pups = (UNPACKXAPFSTATE*)pstate;
    pups->sfn.filterfn = SFILTER_unpackxapf;
    pups->sfn.restorefn = SFILTER_unpackxapfrestore;
    pups->packetinstancehandle = SNDPKTPLAYI_voicetopackethandle(SNDDRV_getmastervoice(pupip->voice));
    pups->samplechan = SNDDRV_getsamplechan(pupip->voice);
    pups->platformver = pupip->platformver;
    pups->psample = 0;
    pups->totalframes = pupip->totalframes;
    pups->curframe = 0;
    pups->prevframesunpacked = 0;
    pups->pDecoder = new Snd::CEAXABLKDecf;
}
#endif
