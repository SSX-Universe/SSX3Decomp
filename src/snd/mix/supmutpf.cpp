#include "common.h"
#include "snd.h"
#include "sndblkdecf.h"
#include <string.h>

/* The MicroTalk packet decoder filter's state (PSP names). Size 0x3C. */
typedef struct UNPACKMTPFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ unsigned char* psample;          /* the packet being decoded */
    /* 0x20 */ int totalframes;                 /* its frames */
    /* 0x24 */ int packetinstancehandle;
    /* 0x28 */ unsigned int prevframesunpacked; /* frames used and not yet freed */
    /* 0x2C */ unsigned short curframe;
    /* 0x30 */ int platformver;
    /* 0x34 */ Snd::CMTBLKDecf* pDecoder;
    /* 0x38 */ unsigned char samplechan;
    /* 0x39 */ char pad[3];
} UNPACKMTPFSTATE;

INCLUDE_ASM("snd/mix/supmutpf", SFILTER_unpackmtpf__FPviT0T0i);
#ifdef SKIP_ASM
// Decodes up to framestoup frames into pdst, fetching the next packet when the current one runs out, and returns
// how many were decoded.
int SFILTER_unpackmtpf(void* pstate, int framestoup, void* psrcpassed, void* pdstpassed, int requester)
{
    UNPACKMTPFSTATE* pups = (UNPACKMTPFSTATE*)pstate;
    float* pdst = (float*)pdstpassed;
    int retVal = 0;
    Snd::MTFSTATE mts;
    int continuation;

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
            pups->psample = (unsigned char*)SNDPKTPLAYI_get(pups->packetinstancehandle, pups->samplechan, &pups->totalframes,
                                                            &continuation);
            if (pups->psample) {
                pups->curframe = 0;
                if (pups->platformver < 3) {
                    if (continuation == 0) {
                        Snd::MTFSTATE defaults = pups->pDecoder->GetState();
                        mts = defaults;
                        mts.doWholeInit = 1;
                        pups->pDecoder->SetState(&mts, 0);
                    } else {
                        Snd::MTFSTATE defaults = pups->pDecoder->GetState();
                        mts = defaults;
                        mts.doWholeInit = 0;
                        pups->pDecoder->SetState(&mts, 0);
                    }
                    pups->pDecoder->SetCodecVersion(0);
                } else {
                    if (continuation == 0) {
                        Snd::MTFSTATE defaults = pups->pDecoder->GetState();
                        mts = defaults;
                        mts.bufframes = 0;
                        mts.doWholeInit = 1;
                    } else {
                        Snd::MTFSTATE defaults = pups->pDecoder->GetState();
                        mts = defaults;
                        mts.doWholeInit = 0;
                    }
                    pups->pDecoder->SetState(&mts, 0);
                    pups->pDecoder->SetCodecVersion(1);
                }
                pups->pDecoder->Feed(pups->psample + 1, pups->totalframes << 2, pups->totalframes);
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

INCLUDE_ASM("snd/mix/supmutpf", SFILTER_unpackmtpfrestore__FPv);
#ifdef SKIP_ASM
void SFILTER_unpackmtpfrestore(void* pstate)
{
    UNPACKMTPFSTATE* pups = (UNPACKMTPFSTATE*)pstate;
    if (pups->pDecoder != 0) {
        delete pups->pDecoder;
    }
}
#endif

INCLUDE_ASM("snd/mix/supmutpf", SFILTER_unpackmtpfinit__FPvP16UNPACKINITPARAMS);
#ifdef SKIP_ASM
void SFILTER_unpackmtpfinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKMTPFSTATE* pups = (UNPACKMTPFSTATE*)pstate;
    pups->sfn.filterfn = SFILTER_unpackmtpf;
    pups->packetinstancehandle = SNDPKTPLAYI_voicetopackethandle(SNDDRV_getmastervoice(pupip->voice));
    pups->samplechan = SNDDRV_getsamplechan(pupip->voice);
    pups->psample = 0;
    pups->curframe = 0;
    pups->platformver = pupip->platformver;
    pups->totalframes = pupip->totalframes;
    pups->sfn.restorefn = SFILTER_unpackmtpfrestore;
    pups->pDecoder = new Snd::CMTBLKDecf;
    pups->prevframesunpacked = 0;
}
#endif
