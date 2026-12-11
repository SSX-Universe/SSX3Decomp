#include "common.h"
#include "sndfilter.h"

/* The part of the sound system's state (sndgs; snd.h's SNDGLOBALSTATE, which is C++) the mixer reads. */
typedef struct tSndGlobalStateMixMem { // descriptive name
    /* 0x00 */ char Unknown00[0x64];
    /* 0x64 */ char* Unknown64;          /* memory the caller gave the library */
    /* 0x68 */ unsigned int Unknown68;   /* and its size */
} tSndGlobalStateMixMem;

extern tSndGlobalStateMixMem sndgs;
extern unsigned char D_0050AA62;      /* in sndgs: the CPU byte the decoders get */
extern unsigned int D_00515D24[];     /* what is left of the given memory */
extern float sndfxsend[];             /* the effect send buffer */

void* SNDMEMI_allocz__Fi(int size);
void SNDMEMI_free__FPv(void* p);
void* memset(void* dest, int value, unsigned int size);
void CODASetNew(void* (*callback)(unsigned int s, const char* n));
void CODASetDelete(void (*callback)(void* p));
void SNDSYS_entercritical(void);
void SNDSYS_leavecritical(void);
void MIXI_initunpack16(void);
void MIXI_initunpackxa(void);
void MIXI_initunpackmt(void);
void MIXI_mixscaled(int frames, float* src, float* dst, float gain);
void SFILTER_ft16init(FT16STATE* ps);
void SFILTER_add(SFILTERNODE** phead, SFILTERNODE* node); /* links a node into a chain by priority */
int SFILTER_timestretchinit(TIMESTRETCHSTATE* ptss, unsigned char* psideband, int voice);
void MIX_reset(void);
void MIX_stop(int voice);

INCLUDE_ASM("snd/mix/smixer", MIXI_interpolateto0);
#ifdef SKIP_ASM
// Fades a leftover level out over the first 16 samples of a buffer (sample i gets level * (16 - i) / 17), then clears
// it (devvy: MIXI_interpolateto0). The level is what voices stopped since the last slice left on that output.
void MIXI_interpolateto0(float* amount, float* buckets)
{
    buckets[0] = (float)(buckets[0] + (*amount * 0.9411765f));
    buckets[1] = (float)(buckets[1] + (*amount * 0.88235295f));
    buckets[2] = (float)(buckets[2] + (*amount * 0.8235294f));
    buckets[3] = (float)(buckets[3] + (*amount * 0.7647059f));
    buckets[4] = (float)(buckets[4] + (*amount * 0.7058824f));
    buckets[5] = (float)(buckets[5] + (*amount * 0.64705884f));
    buckets[6] = (float)(buckets[6] + (*amount * 0.5882353f));
    buckets[7] = (float)(buckets[7] + (*amount * 0.5294118f));
    buckets[8] = (float)(buckets[8] + (*amount * 0.47058824f));
    buckets[9] = (float)(buckets[9] + (*amount * 0.4117647f));
    buckets[10] = (float)(buckets[10] + (*amount * 0.3529412f));
    buckets[11] = (float)(buckets[11] + (*amount * 0.29411766f));
    buckets[12] = (float)(buckets[12] + (*amount * 0.23529412f));
    buckets[13] = (float)(buckets[13] + (*amount * 0.1764706f));
    buckets[14] = (float)(buckets[14] + (*amount * 0.11764706f));
    buckets[15] = (float)(buckets[15] + (*amount * 0.05882353f));
    *amount = 0.0f;
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIXI_interpolatemix);
#ifdef SKIP_ASM
// Mixes 16 samples into a buffer while ramping the gain (MIXI_interpolatemix in the DevvyDont decomp; name kept
// func_): sample i is added with the gain from + (to - from) * (i + 1) / 17.
void MIXI_interpolatemix(float* input, float* accum, float from, float to)
{
    float step = (to - from) * 0.05882353f;
    accum[0] = accum[0] + input[0] * (from + step);
    accum[1] = accum[1] + input[1] * (from + 2.0f * step);
    accum[2] = accum[2] + input[2] * (from + step * 3.0f);
    accum[3] = accum[3] + input[3] * (from + step * 4.0f);
    accum[4] = accum[4] + input[4] * (from + step * 5.0f);
    accum[5] = accum[5] + input[5] * (from + step * 6.0f);
    accum[6] = accum[6] + input[6] * (from + step * 7.0f);
    accum[7] = accum[7] + input[7] * (from + step * 8.0f);
    accum[8] = accum[8] + input[8] * (from + step * 9.0f);
    accum[9] = accum[9] + input[9] * (from + step * 10.0f);
    accum[10] = accum[10] + input[10] * (from + step * 11.0f);
    accum[11] = accum[11] + input[11] * (from + step * 12.0f);
    accum[12] = accum[12] + input[12] * (from + step * 13.0f);
    accum[13] = accum[13] + input[13] * (from + step * 14.0f);
    accum[14] = accum[14] + input[14] * (from + step * 15.0f);
    accum[15] = accum[15] + input[15] * (from + step * 16.0f);
}
#endif

INCLUDE_ASM("snd/mix/smixer", SNDMIX_setmasterlowpass);
#ifdef SKIP_ASM
// The master low-pass filter of the mixer: an empty stub on the PS2 (and in the NASCAR GameCube build).
void SNDMIX_setmasterlowpass(float frequency) {}
#endif

INCLUDE_ASM("snd/mix/smixer", SNDMIXI_volramp);
#ifdef SKIP_ASM
// Plays the first 16 frames of a mixer voice while ramping its gains to their new values: pulls 16 frames through the
// voice's filters; if none come the gains snap to their targets and 0 is returned. Otherwise it keeps the last sample
// and, for the effect send and each output, ramps from the current gain to the wanted one, or mixes at the wanted
// gain when it is unchanged and non-zero.
int SNDMIXI_volramp(SNDMIXVOICE* psmv)
{
    int i;

    if (psmv->filterhead->filterfn(psmv->filterhead, 0x10, sndmix.ptempbuf[0], sndmix.ptempbuf[1], 0) <= 0) {
        for (i = 0; i < 1; i++) {
            psmv->wetbusgainprev[i] = psmv->wetbusgain[i];
        }
        for (i = 0; i < sndmix.mc.Unknown5; i++) {
            psmv->drybusgainprev[i] = psmv->drybusgain[i];
        }
        return 0;
    }
    psmv->lastmixed = sndmix.ptempbuf[1][15];
    for (i = 0; i < 1; i++) {
        if (sndmix.wetbusactive[i] != 0) {
            if (psmv->wetbusgainprev[i] != psmv->wetbusgain[i]) {
                MIXI_interpolatemix(sndmix.ptempbuf[1], sndfxsend, psmv->wetbusgainprev[i], psmv->wetbusgain[i]);
                psmv->wetbusgainprev[i] = psmv->wetbusgain[i];
            } else if (psmv->wetbusgain[i] != 0.0f) {
                sndmix.mix(0x10, sndmix.ptempbuf[1], sndfxsend, psmv->wetbusgain[i]);
            }
        }
    }
    for (i = 0; i < sndmix.mc.Unknown5; i++) {
        if (psmv->drybusgainprev[i] != psmv->drybusgain[i]) {
            MIXI_interpolatemix(sndmix.ptempbuf[1], sndmix.pmixbuf[i], psmv->drybusgainprev[i], psmv->drybusgain[i]);
            psmv->drybusgainprev[i] = psmv->drybusgain[i];
        } else if (psmv->drybusgain[i] != 0.0f) {
            sndmix.mix(0x10, sndmix.ptempbuf[1], sndmix.pmixbuf[i], psmv->drybusgain[i]);
        }
    }
    return 0x10;
}
#endif

INCLUDE_ASM("snd/mix/smixer", SNDI_New);
#ifdef SKIP_ASM
// The CODA decoders' allocator.
void* SNDI_New(unsigned int s, const char* n)
{
    return SNDMEMI_allocz__Fi(s);
}
#endif

INCLUDE_ASM("snd/mix/smixer", SNDI_Delete);
#ifdef SKIP_ASM
void SNDI_Delete(void* p)
{
    SNDMEMI_free__FPv(p);
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_create);
#ifdef SKIP_ASM
// Sets up the mixing buffers and buses from the configuration, taking memory from the caller's block while it lasts.
void MIX_create(struct MIXCONFIG* pmc)
{
    int i;
    char* ptemp;

    CODASetNew(SNDI_New);
    CODASetDelete(SNDI_Delete);
    for (i = 0; i < 1; i++) {
        sndmix.wetbusactive[i] = 0;
    }
    sndmix.mc = *pmc;
    SNDSYS_entercritical();
    ptemp = sndgs.Unknown64;
    D_00515D24[0] = sndgs.Unknown68;
    for (i = 0; i < 2; i++) {
        if (D_00515D24[0] >= 0x2058) {
            D_00515D24[0] -= 0x2058;
            sndmix.punalignedtempbuf[i] = (float*)ptemp;
            sndmix.ptempbuf[i] = (float*)ptemp;
            ptemp += 0x2058;
        } else {
            sndmix.ptempbuf[i] = sndmix.punalignedtempbuf[i] = SNDMEMI_allocz__Fi(0x2058);
        }
        while ((unsigned int)sndmix.ptempbuf[i] & 0x3F) {
            sndmix.ptempbuf[i]++;
        }
    }
    for (i = 0; i < sndmix.mc.Unknown5; i++) {
        if (D_00515D24[0] >= 0x840) {
            D_00515D24[0] -= 0x840;
            sndmix.punalignedmixbuf[i] = (float*)ptemp;
            sndmix.pmixbuf[i] = (float*)ptemp;
            ptemp += 0x840;
        } else {
            sndmix.pmixbuf[i] = sndmix.punalignedmixbuf[i] = SNDMEMI_allocz__Fi(0x840);
        }
        while ((unsigned int)sndmix.pmixbuf[i] & 0x3F) {
            sndmix.pmixbuf[i]++;
        }
    }
    if (sndmix.mc.Unknown4) {
        sndmix.smv = SNDMEMI_allocz__Fi(sndmix.mc.Unknown4 * 0x60);
        memset(sndmix.smv, 0, sndmix.mc.Unknown4 * 0x60);
    }
    SNDSYS_leavecritical();
    MIXI_initunpack16();
    MIXI_initunpackxa();
    MIXI_initunpackmt();
    MIX_reset();
    for (i = 0; i < sndmix.mc.Unknown5; i++) {
        sndmix.outputfilterhead[i] = 0;
        SFILTER_ft16init(&sndmix.ft16s[i]);
        sndmix.ft16s[i].sfn.priority = 0;
        sndmix.ft16s[i].sfn.requester = 0;
        SFILTER_add(&sndmix.outputfilterhead[i], &sndmix.ft16s[i].sfn);
        memset(sndmix.pmixbuf[i], 0, 0x800);
    }
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_destroy);
#ifdef SKIP_ASM
// Frees the buffers of the mixer (one with all of 0x70000000 set came from the caller's block, so it is only
// cleared).
void MIX_destroy(void)
{
    int i;
    unsigned int buffer;
    SNDSYS_entercritical();
    if (sndmix.smv != 0) {
        SNDMEMI_free__FPv(sndmix.smv);
        sndmix.smv = 0;
    }
    for (i = 0; i < 2; i++) {
        buffer = (unsigned int)sndmix.punalignedtempbuf[i];
        if ((buffer & 0x70000000) == 0x70000000) {
            sndmix.punalignedtempbuf[i] = 0;
        } else if (buffer != 0) {
            SNDMEMI_free__FPv((void*)buffer);
            sndmix.punalignedtempbuf[i] = 0;
        }
    }
    for (i = 0; i < sndmix.mc.Unknown5; i++) {
        buffer = (unsigned int)sndmix.punalignedmixbuf[i];
        if ((buffer & 0x70000000) == 0x70000000) {
            sndmix.punalignedmixbuf[i] = 0;
        } else if (buffer != 0) {
            SNDMEMI_free__FPv((void*)buffer);
            sndmix.punalignedmixbuf[i] = 0;
        }
    }
    SNDMIX_setmasterlowpass(2.0f);
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_reset);
#ifdef SKIP_ASM
void MIX_reset(void)
{
    sndmix.mix = MIXI_mixscaled;
    sndmix.outputframeincr = 0x400;
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_setresamplequality);
#ifdef SKIP_ASM
void MIX_setresamplequality(int quality)
{
    sndmix.resamplequality = quality;
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_playinit);
#ifdef SKIP_ASM
// Sets up a mixer voice for playback: clears the voice's state, picks the decoder from the sample format (8, 10, 4, 22,
// 16, 23) and the play type, allocates and initialises it and links it into the filter chain; time-stretch data adds a
// stretcher node.
void MIX_playinit(int voice, int samplerep, int playtype, void* psample, void* ploopstart, void* ptsdata, int numchan,
                  int totalframes, int sustainstart, int sustainend, void* pcoeftable, void* ploopstate, int platformver,
                  int requester)
{
    UNPACKINITPARAMS upip;
    SNDMIXVOICE* psmv;
    int upindex, unpackType;

    psmv = &sndmix.smv[voice];
    psmv->filterhead = 0;
    psmv->pups = 0;
    psmv->prss = 0;
    psmv->phps = 0;
    psmv->Unknown5C = 0;
    psmv->ptss = 0;
    upip.bits16 = 1;
    upip.unpackgetframe = 0;
    upindex = -1;
    if (samplerep == 8) {
        upindex = 0;
    } else if (samplerep == 10) {
        upindex = 1;
    } else if (samplerep == 4) {
        upindex = 2;
    } else if (samplerep == 22) {
        upindex = 3;
    } else if (samplerep == 16) {
        upindex = 4;
    } else if (samplerep == 23) {
        upindex = 5;
    }
    if (playtype == 1) {
        unpackType = 0;
        if (sustainend >= 1) {
            unpackType = 1;
        }
    } else {
        unpackType = 2;
        if (playtype != 0) {
            unpackType = 0;
        }
    }
    if (sndmix.filterunpackinit[upindex][unpackType] != 0) {
        psmv->pups = SNDMEMI_allocz__Fi(sndmix.filterunpacksize[upindex][unpackType]);
        upip.psample = psample;
        upip.ploopstart = ploopstart;
        upip.numchan = numchan;
        upip.platformver = platformver;
        upip.totalframes = totalframes;
        upip.sustainstart = sustainstart;
        upip.sustainend = sustainend;
        upip.cpu = D_0050AA62;
        upip.voice = voice;
        psmv->pups->restorefn = 0;
        psmv->pups->priority = 0xF0;
        psmv->pups->requester = requester;
        sndmix.filterunpackinit[upindex][unpackType](psmv->pups, &upip);
        psmv->unpackgetframe = upip.unpackgetframe;
        SFILTER_add(&psmv->filterhead, psmv->pups);
    }
    if (ptsdata != 0) {
        if (playtype != 0) {
            voice = -1;
        }
        psmv->ptss = SNDMEMI_allocz__Fi(6184);
        psmv->ptss->restorefn = 0;
        psmv->ptss->priority = 200;
        psmv->ptss->requester = requester;
        SFILTER_timestretchinit((TIMESTRETCHSTATE*)psmv->ptss, ptsdata, voice);
        SFILTER_add(&psmv->filterhead, psmv->ptss);
    }
    psmv->status = 1;
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_play);
#ifdef SKIP_ASM
// Starts a voice at its target levels.
void MIX_play(int voice)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];
    int i;
    psmv->lastmixed = 0;
    psmv->gainchanged = 0;
    {
        float* level = psmv->wetbusgainprev;
        for (i = 0; i < 1; i++) {
            level[0] = level[1];
            level++;
        }
    }
    for (i = 0; i < sndmix.mc.Unknown5; i++) {
        psmv->drybusgainprev[i] = psmv->drybusgain[i];
    }
    psmv->status = 2;
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIXI_stop);
#ifdef SKIP_ASM
void MIXI_stop(int voice)
{
    MIX_stop(voice);
    sndmix.mc.Unknown8((void*)voice);
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_stop);
#ifdef SKIP_ASM
// Adds a voice's last levels to what stopped voices leave on the outputs, then frees the voice's filters (running each
// one's restore function first) and marks the voice unused.
void MIX_stop(int voice)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];
    SFILTERNODE* psfn;
    int i;
    for (i = 0; i < 1; i++) {
        sndmix.stoppedvoiceaccwet[i] += psmv->wetbusgainprev[i] * psmv->lastmixed;
    }
    for (i = 0; i < sndmix.mc.Unknown5; i++) {
        sndmix.stoppedvoiceaccdry[i] += psmv->drybusgainprev[i] * psmv->lastmixed;
    }
    do {
        if (psmv->filterhead->restorefn != 0) {
            psmv->filterhead->restorefn(psmv->filterhead);
        }
        psfn = psmv->filterhead->pfnnext;
        SNDMEMI_free__FPv(psmv->filterhead);
        psmv->filterhead = psfn;
    } while (psfn != 0);
    psmv->status = 0;
}
#endif

INCLUDE_ASM("snd/mix/smixer", SNDMIX_setdrygain);
#ifdef SKIP_ASM
void SNDMIX_setdrygain(int voice, int channel, float gain)
{
    sndmix.smv[voice].drybusgain[channel] = gain;
    sndmix.smv[voice].gainchanged = 1;
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_setfxsendlevel);
#ifdef SKIP_ASM
void MIX_setfxsendlevel(int voice, int bus, float gain)
{
    sndmix.smv[voice].wetbusgain[bus] = gain;
    sndmix.smv[voice].gainchanged = 1;
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_audioslice);
#ifdef SKIP_ASM
// Mixes one slice of the software mixer into the output buffers: clears the mix buffers, mixes every playing voice
// into the outputs and the effect send, runs the effect hook and each output's filters.
void MIX_audioslice(float** poutput, int frames)
{
    SNDMIXVOICE* psmv;
    int i;
    int voice;
    int framesramped;
    int framestomix;
    int framesmixed;

    for (i = 0; i < 1; i++) {
        if (sndmix.wetbusactive[i] != 0 && sndmix.stoppedvoiceaccwet[i] != 0.0f) {
            MIXI_interpolateto0(&sndmix.stoppedvoiceaccwet[i], sndfxsend);
        }
    }
    for (i = 0; i < sndmix.mc.Unknown5; i++) {
        memset(sndmix.pmixbuf[i], 0, frames * 4);
        if (sndmix.stoppedvoiceaccdry[i] != 0.0f) {
            MIXI_interpolateto0(&sndmix.stoppedvoiceaccdry[i], sndmix.pmixbuf[i]);
        }
    }
    for (voice = 0; voice < sndmix.mc.Unknown4; voice++) {
        psmv = &sndmix.smv[voice];
        if (psmv->status == 2) {
            if (psmv->gainchanged != 0) {
                framesramped = SNDMIXI_volramp(psmv);
                psmv->gainchanged = 0;
                framestomix = frames - framesramped;
            } else {
                framesramped = 0;
                framestomix = frames;
            }
            if (framestomix != 0) {
                framesmixed = psmv->filterhead->filterfn(psmv->filterhead, framestomix, sndmix.ptempbuf[0],
                                                         sndmix.ptempbuf[1], 0);
                if (framesmixed < 0) {
                    MIXI_stop(voice);
                } else if (framesmixed != 0) {
                    psmv->lastmixed = sndmix.ptempbuf[1][framesmixed - 1];
                    for (i = 0; i < sndmix.mc.Unknown5; i++) {
                        if (psmv->drybusgain[i] != 0.0f) {
                            sndmix.mix(framesmixed, sndmix.ptempbuf[1], sndmix.pmixbuf[i] + framesramped,
                                       psmv->drybusgain[i]);
                        }
                    }
                    for (i = 0; i < 1; i++) {
                        if (sndmix.wetbusactive[i] != 0 && psmv->wetbusgain[i] != 0.0f) {
                            sndmix.mix(framesmixed, sndmix.ptempbuf[1], sndfxsend + framesramped, psmv->wetbusgain[i]);
                            *(int*)((char*)sndfxsend + 0x1800) = 0;
                        }
                    }
                }
            }
        }
    }
    if (sndmix.fxadd != 0) {
        sndmix.fxadd(frames);
    }
    for (i = 0; i < sndmix.mc.Unknown5; i++) {
        if (sndmix.plps[i] != 0) {
            sndmix.plps[i]->filterfn(sndmix.plps[i], frames, sndmix.pmixbuf[i], sndmix.ptempbuf[0], 0);
            sndmix.outputfilterhead[i]->filterfn(sndmix.outputfilterhead[i], frames, sndmix.ptempbuf[0], poutput[i],
                                                 0);
        } else {
            sndmix.outputfilterhead[i]->filterfn(sndmix.outputfilterhead[i], frames, sndmix.pmixbuf[i], poutput[i], 0);
        }
    }
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_audio);
#ifdef SKIP_ASM
// Mixes frames in slices of at most 512, moving each output pointer on by the output frame step.
void MIX_audio(void** poutputpassed, int frames)
{
    char* poutput[8];
    int i;
    for (i = 0; i < sndmix.mc.Unknown5; i++) {
        poutput[i] = poutputpassed[i];
    }
    while (frames > 0) {
        MIX_audioslice((float**)poutput, frames < 0x201 ? frames : 0x200);
        for (i = 0; i < sndmix.mc.Unknown5; i++) {
            poutput[i] += sndmix.outputframeincr;
        }
        frames -= 0x200;
    }
}
#endif
