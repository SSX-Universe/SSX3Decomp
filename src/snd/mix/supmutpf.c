#include "common.h"
#include "sndfilter.h"

/* The MicroTalk packet decoder filter's state (PSP names). Size 0x3C. */
typedef struct UNPACKMTPFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ unsigned char* psample;          /* the packet being decoded */
    /* 0x20 */ int totalframes;                 /* its frames */
    /* 0x24 */ int packetinstancehandle;
    /* 0x28 */ unsigned int prevframesunpacked; /* frames used and not yet freed */
    /* 0x2C */ unsigned short curframe;
    /* 0x30 */ int platformver;
    /* 0x34 */ CMTBLKDecf* pDecoder;
    /* 0x38 */ unsigned char samplechan;
    /* 0x39 */ char pad[3];
} UNPACKMTPFSTATE;

void* memset(void* dest, int value, unsigned int size);

INCLUDE_ASM("snd/mix/supmutpf", SFILTER_unpackmtpf);
#ifdef SKIP_ASM
// Decodes up to framestoup frames into pdst, fetching the next packet when the current one runs out, and returns
// how many were decoded.
int SFILTER_unpackmtpf(UNPACKMTPFSTATE* pups, int framestoup, float* psrcpassed, float* pdst)
{
    int retVal = 0;
    MTFSTATE mts;
    MTFSTATE defaults;
    int continuation;

    if (pups->prevframesunpacked) {
        SNDPKTPLAYI_freeframes__Fiii(pups->packetinstancehandle, pups->samplechan, pups->prevframesunpacked);
        pups->prevframesunpacked = 0;
    }
    while (framestoup > 0) {
        int framesdecoded = Decode__Q23Snd10CMTBLKDecfPPfi(pups->pDecoder, &pdst, framestoup);
        pups->curframe += framesdecoded;
        pdst += framesdecoded;
        retVal += framesdecoded;
        pups->prevframesunpacked += framesdecoded;
        if (framesdecoded < framestoup) {
            framestoup -= framesdecoded;
            pups->psample = SNDPKTPLAYI_get__FiiPiT2(pups->packetinstancehandle, pups->samplechan, &pups->totalframes,
                                                     &continuation);
            if (pups->psample) {
                pups->curframe = 0;
                if (pups->platformver < 3) {
                    if (continuation == 0) {
                        defaults = GetState__Q23Snd10CMTBLKDecf(pups->pDecoder);
                        mts = defaults;
                        mts.doWholeInit = 1;
                        SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi(pups->pDecoder, &mts, 0);
                    } else {
                        defaults = GetState__Q23Snd10CMTBLKDecf(pups->pDecoder);
                        mts = defaults;
                        mts.doWholeInit = 0;
                        SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi(pups->pDecoder, &mts, 0);
                    }
                    SetCodecVersion__Q23Snd10CMTBLKDecfi(pups->pDecoder, 0);
                } else {
                    if (continuation == 0) {
                        defaults = GetState__Q23Snd10CMTBLKDecf(pups->pDecoder);
                        mts = defaults;
                        mts.bufframes = 0;
                        mts.doWholeInit = 1;
                    } else {
                        defaults = GetState__Q23Snd10CMTBLKDecf(pups->pDecoder);
                        mts = defaults;
                        mts.doWholeInit = 0;
                    }
                    SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi(pups->pDecoder, &mts, 0);
                    SetCodecVersion__Q23Snd10CMTBLKDecfi(pups->pDecoder, 1);
                }
                Feed__Q23Snd10CMTBLKDecfPvii(pups->pDecoder, pups->psample + 1, pups->totalframes << 2,
                                             pups->totalframes);
            } else {
                if (framestoup > 0 && pups->prevframesunpacked) {
                    memset(pdst, 0, framestoup * 4);
                }
                pups->totalframes = 0;
                framestoup = 0;
            }
        } else {
            framestoup -= framesdecoded;
        }
    }
    return retVal;
}
#endif

INCLUDE_ASM("snd/mix/supmutpf", SFILTER_unpackmtpfrestore);
#ifdef SKIP_ASM
void SFILTER_unpackmtpfrestore(UNPACKMTPFSTATE* pups)
{
    if (pups->pDecoder != 0) {
        __dl__Q23Snd10CMTBLKDecfPv(pups->pDecoder);
    }
}
#endif

INCLUDE_ASM("snd/mix/supmutpf", SFILTER_unpackmtpfinit);
#ifdef SKIP_ASM
void SFILTER_unpackmtpfinit(UNPACKMTPFSTATE* pups, UNPACKINITPARAMS* pupip)
{
    pups->sfn.filterfn = (SFILTERFN)SFILTER_unpackmtpf;
    pups->packetinstancehandle = SNDPKTPLAYI_voicetopackethandle(SNDDRV_getmastervoice(pupip->voice));
    pups->samplechan = SNDDRV_getsamplechan(pupip->voice);
    pups->psample = 0;
    pups->curframe = 0;
    pups->platformver = pupip->platformver;
    pups->totalframes = pupip->totalframes;
    pups->sfn.restorefn = (SFILTERRESTOREFN)SFILTER_unpackmtpfrestore;
    pups->pDecoder = __Q23Snd10CMTBLKDecf(__nw__Q23Snd10CMTBLKDecfUi(0xD68));
    pups->prevframesunpacked = 0;
}
#endif
