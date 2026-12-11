#include "common.h"
#include "sndfilter.h"

/* The 16-bit PCM packet filter's state (PSP names). Size 0x34. */
typedef struct UNPACKPFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ short* psample;                  /* the current packet */
    /* 0x20 */ int totalframes;                 /* its frames */
    /* 0x24 */ int curframe;                    /* the position in it */
    /* 0x28 */ int packetinstancehandle;
    /* 0x2C */ int prevframesunpacked;          /* frames played since the last report */
    /* 0x30 */ unsigned char bits16;
    /* 0x31 */ unsigned char samplechan;
    /* 0x32 */ char pad[2];
} UNPACKPFSTATE;

void* memset(void* dest, int value, unsigned int size);

INCLUDE_ASM("snd/mix/suppf", SFILTER_unpackpf);
#ifdef SKIP_ASM
// Converts 16-bit PCM from the packet player to floats. First reports the frames played since the last call, then
// fills the output a packet at a time. Without a packet the rest is zero-filled once anything played. Returns the
// frames produced since the report.
int SFILTER_unpackpf(UNPACKPFSTATE* pups, int framestoup, float* psrcp, float* pdst)
{
    int totalframes;
    int continuation;
    int maxframes;
    if (pups->prevframesunpacked != 0) {
        SNDPKTPLAYI_freeframes__Fiii(pups->packetinstancehandle, pups->samplechan, pups->prevframesunpacked);
        pups->prevframesunpacked = 0;
    }
    while (framestoup > 0) {
        if (pups->curframe >= pups->totalframes) {
            pups->psample = SNDPKTPLAYI_get__FiiPiT2(pups->packetinstancehandle, pups->samplechan, &totalframes,
                                                     &continuation);
            if (pups->psample == 0) {
                if (pups->prevframesunpacked != 0) {
                    memset(pdst, 0, framestoup * 4);
                }
                return pups->prevframesunpacked;
            }
            pups->curframe = 0;
            pups->totalframes = totalframes;
        }
        maxframes = pups->totalframes - pups->curframe;
        if (framestoup < maxframes) {
            maxframes = framestoup;
        }
        if (pups->bits16 != 0) {
            MIXI_convert16tofloat(maxframes, pups->psample + pups->curframe, pdst);
        }
        pdst += maxframes;
        framestoup -= maxframes;
        pups->curframe += maxframes;
        pups->prevframesunpacked += maxframes;
    }
    return pups->prevframesunpacked;
}
#endif

INCLUDE_ASM("snd/mix/suppf", SFILTER_unpackpfinit);
#ifdef SKIP_ASM
void SFILTER_unpackpfinit(UNPACKPFSTATE* pups, UNPACKINITPARAMS* pupip)
{
    pups->sfn.filterfn = (SFILTERFN)SFILTER_unpackpf;
    pups->packetinstancehandle = SNDPKTPLAYI_voicetopackethandle(SNDDRV_getmastervoice(pupip->voice));
    pups->samplechan = SNDDRV_getsamplechan(pupip->voice);
    pups->totalframes = -1;
    pups->psample = 0;
    pups->curframe = 0;
    pups->bits16 = pupip->bits16;
    pups->prevframesunpacked = 0;
}
#endif
