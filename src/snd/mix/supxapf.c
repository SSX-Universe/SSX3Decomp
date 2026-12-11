#include "common.h"
#include "sndfilter.h"

/* The EA-XA packet decoder filter's state (PSP names). Size 0x3C. */
typedef struct UNPACKXAPFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ CEAXABLKDecf* pDecoder;
    /* 0x20 */ short* psample;                  /* the packet being decoded */
    /* 0x24 */ int totalframes;                 /* its frames */
    /* 0x28 */ int curframe;
    /* 0x2C */ int platformver;
    /* 0x30 */ int packetinstancehandle;
    /* 0x34 */ int prevframesunpacked;          /* frames written since the last packet */
    /* 0x38 */ unsigned char samplechan;
    /* 0x39 */ char pad[3];
} UNPACKXAPFSTATE;

void* memset(void* dest, int value, unsigned int size);

INCLUDE_ASM("snd/mix/supxapf", SFILTER_unpackxapf);
#ifdef SKIP_ASM
// Decodes up to framestoup frames, fetching the next packet when the current one runs out (older codec versions
// start each packet with the decoder history), and returns how many were decoded.
int SFILTER_unpackxapf(UNPACKXAPFSTATE* pups, int framestoup, float* psrcp, float* pdst)
{
    int setstate = 0;
    int retVal = 0;
    int continuation;
    float xas[2];
    if (pups->prevframesunpacked) {
        SNDPKTPLAYI_freeframes__Fiii(pups->packetinstancehandle, pups->samplechan, pups->prevframesunpacked);
        pups->prevframesunpacked = 0;
    }
    while (framestoup > 0) {
        int framesdecoded = Decode__Q23Snd12CEAXABLKDecfPPfi(pups->pDecoder, &pdst, framestoup);
        pups->curframe += framesdecoded;
        pdst += framesdecoded;
        retVal += framesdecoded;
        pups->prevframesunpacked += framesdecoded;
        if (framesdecoded < framestoup) {
            framestoup -= framesdecoded;
            pups->psample = SNDPKTPLAYI_get__FiiPiT2(pups->packetinstancehandle, pups->samplechan, &pups->totalframes,
                                                     &continuation);
            if (pups->psample) {
                if (pups->platformver <= 2) {
                    setstate = 1;
                }
                if (setstate) {
                    xas[0] = pups->psample[0];
                    xas[1] = pups->psample[1];
                    SetState__Q23Snd12CEAXABLKDecfPQ23Snd8XAFSTATE(pups->pDecoder, (XAFSTATE*)xas);
                    pups->psample += 2;
                }
                pups->curframe = 0;
                Feed__Q23Snd12CEAXABLKDecfPvii(pups->pDecoder, pups->psample, pups->totalframes * 4,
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

INCLUDE_ASM("snd/mix/supxapf", SFILTER_unpackxapfrestore);
#ifdef SKIP_ASM
void SFILTER_unpackxapfrestore(UNPACKXAPFSTATE* pups)
{
    if (pups->pDecoder != 0) {
        __dl__Q23Snd12CEAXABLKDecfPv(pups->pDecoder);
    }
}
#endif

INCLUDE_ASM("snd/mix/supxapf", SFILTER_unpackxapfinit);
#ifdef SKIP_ASM
void SFILTER_unpackxapfinit(UNPACKXAPFSTATE* pups, UNPACKINITPARAMS* pupip)
{
    pups->sfn.filterfn = (SFILTERFN)SFILTER_unpackxapf;
    pups->sfn.restorefn = (SFILTERRESTOREFN)SFILTER_unpackxapfrestore;
    pups->packetinstancehandle = SNDPKTPLAYI_voicetopackethandle(SNDDRV_getmastervoice(pupip->voice));
    pups->samplechan = SNDDRV_getsamplechan(pupip->voice);
    pups->platformver = pupip->platformver;
    pups->psample = 0;
    pups->totalframes = pupip->totalframes;
    pups->curframe = 0;
    pups->prevframesunpacked = 0;
    pups->pDecoder = __Q23Snd12CEAXABLKDecf(__nw__Q23Snd12CEAXABLKDecfUi(0xA8));
}
#endif
