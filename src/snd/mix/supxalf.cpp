#include "common.h"
#include "snd.h"
#include "sndblkdecf.h"
#include <string.h>

/* The EA-XA looped decoder filter's state (PSP names). Size 0x54. */
typedef struct UNPACKXALFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ Snd::CEAXABLKDecf* pDecoder;
    /* 0x20 */ int curframe;
    /* 0x24 */ int loopstart;
    /* 0x28 */ int loopend;
    /* 0x2C */ unsigned char* ploop;
    /* 0x30 */ int platformver;
    /* 0x34 */ unsigned char* psample;
    /* 0x38 */ int totalframes;
    /* 0x3C */ int startblockmet;     /* the history at the sustain start is saved */
    /* 0x40 */ int feddatabeforess;   /* the data before the sustain start has been fed */
    /* 0x44 */ int sustainstart;
    /* 0x48 */ int sustainend;
    /* 0x4C */ float sustainstarts1;  /* the saved history */
    /* 0x50 */ float sustainstarts2;
} UNPACKXALFSTATE;

INCLUDE_ASM("snd/mix/supxalf", SFILTER_unpackxalf__FPviT0T0i);
#ifdef SKIP_ASM
// Decodes frames of a looped EA-XA ADPCM sample: codec versions below 3 refeed 28-frame blocks around the sustain
// loop, restoring the decoder history; later versions refeed the loop data.
int SFILTER_unpackxalf(void* pstate, int framestoup, void* psrcp, void* pdstpv, int requester)
{
    UNPACKXALFSTATE* pups = (UNPACKXALFSTATE*)pstate;
    float* pdstp = (float*)pdstpv;
    int retVal = 0;
    int framesdecoded;
    float* ptmpdst = pdstp;
    Snd::XAFSTATE xas;
    struct {
        int Unknown0[2];
        float tmpbuf[30];
    } scratch;
    float* ptmpbuf;

    if (pups->platformver < 3) {
        int k;
        if (pups->feddatabeforess == 0) {
            k = pups->sustainstart / 0x1C;
            k = k * 0x1C;
            pups->pDecoder->Feed(pups->psample, k * 4, k);
            pups->feddatabeforess = 1;
        }
        while (framestoup != 0) {
            framesdecoded = pups->pDecoder->Decode(&ptmpdst, framestoup);
            ptmpdst += framesdecoded;
            retVal += framesdecoded;
            pups->curframe += framesdecoded;
            if (framesdecoded < framestoup) {
                int tmpframecnt;
                int framestoend;
                framestoup -= framesdecoded;
                tmpframecnt = pups->sustainstart % 0x1C;
                pups->curframe = pups->sustainstart - tmpframecnt;
                framestoend = pups->sustainend - pups->curframe + 1;
                pups->pDecoder->Feed(pups->psample + (pups->curframe / 0x1C) * 15,
                                               framestoend * 4, framestoend);
                if (pups->startblockmet == 0) {
                    xas = pups->pDecoder->GetState();
                    pups->sustainstarts1 = xas.sample1;
                    pups->sustainstarts2 = xas.sample2;
                    framesdecoded = pups->pDecoder->Decode(&ptmpdst, framestoup);
                    ptmpdst += framesdecoded;
                    pups->curframe += framesdecoded;
                    pups->startblockmet = 1;
                    retVal += framesdecoded;
                    framestoup -= framesdecoded;
                } else {
                    xas.sample1 = pups->sustainstarts1;
                    xas.sample2 = pups->sustainstarts2;
                    pups->pDecoder->SetState(&xas);
                    ptmpbuf = scratch.tmpbuf;
                    framesdecoded = pups->pDecoder->Decode(&ptmpbuf, tmpframecnt);
                    pups->curframe += framesdecoded;
                }
            } else {
                framestoup -= framesdecoded;
            }
        }
        return retVal;
    }
    while (framestoup > 0) {
        framesdecoded = pups->pDecoder->Decode(&ptmpdst, framestoup);
        ptmpdst += framesdecoded;
        framestoup -= framesdecoded;
        pups->curframe += framesdecoded;
        retVal += framesdecoded;
        if (framesdecoded < framestoup) {
            int framestoend = pups->loopend - pups->loopstart + 1;
            pups->curframe = pups->loopstart;
            pups->pDecoder->Feed(pups->ploop, framestoend * 4, framestoend);
        }
    }
    return retVal;
}
#endif

INCLUDE_ASM("snd/mix/supxalf", SFILTER_unpackgetframexalf__FPv);
#ifdef SKIP_ASM
int SFILTER_unpackgetframexalf(void* pstate)
{
    return ((UNPACKXALFSTATE*)pstate)->curframe;
}
#endif

INCLUDE_ASM("snd/mix/supxalf", SFILTER_unpackxalfrestore__FPv);
#ifdef SKIP_ASM
void SFILTER_unpackxalfrestore(void* pstate)
{
    UNPACKXALFSTATE* pups = (UNPACKXALFSTATE*)pstate;
    if (pups->pDecoder != 0) {
        delete pups->pDecoder;
    }
}
#endif

INCLUDE_ASM("snd/mix/supxalf", SFILTER_unpackxalfinit__FPvP16UNPACKINITPARAMS);
#ifdef SKIP_ASM
void SFILTER_unpackxalfinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKXALFSTATE* pups = (UNPACKXALFSTATE*)pstate;
    pups->sfn.filterfn = SFILTER_unpackxalf;
    pups->sfn.restorefn = SFILTER_unpackxalfrestore;
    pups->ploop = (unsigned char*)pupip->ploopstart;
    pups->curframe = 0;
    pups->platformver = pupip->platformver;
    pups->loopstart = pupip->sustainstart;
    pups->loopend = pupip->sustainend;
    pups->pDecoder = new Snd::CEAXABLKDecf;
    pupip->unpackgetframe = SFILTER_unpackgetframexalf;
    if (pups->platformver < 3) {
        pups->psample = (unsigned char*)pupip->psample;
        pups->totalframes = pupip->totalframes;
        pups->startblockmet = 0;
        pups->feddatabeforess = 0;
        pups->sustainstart = pupip->sustainstart;
        pups->sustainend = pupip->sustainend;
    } else {
        pups->pDecoder->Feed(pupip->psample, pups->loopstart * 4, pups->loopstart);
    }
}
#endif
