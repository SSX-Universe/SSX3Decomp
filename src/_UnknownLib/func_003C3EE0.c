#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C3EE0", SNDPLATFORM_playtimbre__FP15SNDIPATCHHEADERPviiiii);
#ifdef SKIP_ASM
/* The parts of the sound library structures this uses (snd.h is C++ only): SNDIPATCHHEADER, CHANPUB (0x8C bytes),
   sndgs and the sound platform state at SndDrvPs2 (see snd.h for the full layouts). */
typedef struct {
    char Unknown00[2];
    signed char platformver;
    char Unknown03[0x10];
    unsigned char samplerep;
    char Unknown14[0x48];
    int sustainstart;
    int sustainend;
    int* paudioramaddr;
    int sampleoffset[6];
    int loopoffset[6];
    int ptimestretchdata[6];
} tPatchHeader;
typedef struct {
    int handle;
    short voices[6];
    char Unknown10[4];
    int frames;
    char Unknown18[0xB];
    unsigned char numchan;
    unsigned short rendermode;
    char Unknown26[0x66];
} tChan;
typedef struct {
    char Unknown00[0x2F];
    unsigned char voicesiopcpu;
    unsigned char voicesspu;
    char Unknown31[0x18];
    unsigned char outputspdifmode;
    char Unknown4A[0x1A6];
    tChan* chan;
} tSndGlobals;
extern tSndGlobals sndgs;
typedef struct {
    int w;
    int Unknown4;
} tSpuVoice;
typedef struct {
    int w;
    char Unknown4[0xC];
} tMixerVoice;
typedef struct {
    char Unknown000[0x20];
    tSpuVoice a[48];
    tMixerVoice b[1];
} tVoiceTable;
typedef struct {
    int w; /* the sample address */
    char Unknown04[0x1C];
} tVoiceAddress;
typedef struct {
    char Unknown000[0x840];
    tSpuVoice Unknown840[48];      /* copies of the voice keys */
    tSpuVoice Unknown9C0[94];      /* and of the mixer voice keys */
    tVoiceTable* table;
    char UnknownCB4[0xEB0 - 0xCB4];
    tVoiceAddress UnknownEB0[96];
    char Unknown1AB0[8];
    int Unknown1AB8;               /* the key sequence number */
} tSndPlatform;
extern tSndPlatform SndDrvPs2;

void SNDPLATFORM_setpitch__Fi(int key);
void SNDPLATFORM_set3dpos__Fi(int key);
void SNDPLATFORM_setdrylevel(int key);
int SNDPLATFORM_setfxlevel__Fii(int key, int bus);
void MIX_playinit(int voice, int samplerep, int unknown, int data, int loop, int stretch, int numchan, int frames,
                   int sustainstart, int sustainend, int a, int b, int platformver, int channel);
int SNDPLATFORM_timemult__Fii(int key, int timemult);
void SNDDRV_setcliplevel(int key, int amount);
void SNDPLATFORM_lowpass__Fii(int key, int cutoff);
void SNDPLATFORM_highpass(int key, int cutoff);
void MIX_play(int voice);

/* Starts a timbre's voices on a channel through its render path (SPU, IOP CPU or the mixer). */
int SNDPLATFORM_playtimbre__FP15SNDIPATCHHEADERPviiiii(tPatchHeader* patchHeader, int base, int key, int timeMult, int clip, int lowpass, int highpass)
{
    tChan* ch;
    int i;

    ch = &sndgs.chan[key];
    if (ch->rendermode & 8) {
        SNDPLATFORM_setpitch__Fi(key);
        SNDPLATFORM_set3dpos__Fi(key);
        SNDPLATFORM_setdrylevel(key);
        SNDPLATFORM_setfxlevel__Fii(key, 0);
        for (i = 0; i < ch->numchan; i++) {
            SndDrvPs2.UnknownEB0[ch->voices[i]].w = *patchHeader->paudioramaddr + (patchHeader->sampleoffset[i] - patchHeader->sampleoffset[0]);
            SndDrvPs2.Unknown1AB8 += 0x800000;
            SndDrvPs2.table->a[ch->voices[i]].w = SndDrvPs2.UnknownEB0[ch->voices[i]].w | SndDrvPs2.Unknown1AB8;
            SndDrvPs2.Unknown840[ch->voices[i]].w = SndDrvPs2.UnknownEB0[ch->voices[i]].w;
            if (sndgs.outputspdifmode == 2) {
                SndDrvPs2.table->a[ch->voices[i] + 0x18].w = SndDrvPs2.UnknownEB0[ch->voices[i]].w | SndDrvPs2.Unknown1AB8;
                SndDrvPs2.Unknown840[ch->voices[i] + 0x18].w = SndDrvPs2.UnknownEB0[ch->voices[i]].w;
            }
        }
    } else if (ch->rendermode & 0x100) {
        SNDPLATFORM_setpitch__Fi(key);
        SNDPLATFORM_set3dpos__Fi(key);
        SNDPLATFORM_setfxlevel__Fii(key, 0);
        for (i = 0; i < ch->numchan; i++) {
            SndDrvPs2.UnknownEB0[ch->voices[i]].w = *patchHeader->paudioramaddr + (patchHeader->sampleoffset[i] - patchHeader->sampleoffset[0]);
            SndDrvPs2.Unknown1AB8 += 0x800000;
            SndDrvPs2.table->b[ch->voices[i] - sndgs.voicesspu].w = SndDrvPs2.UnknownEB0[ch->voices[i]].w | SndDrvPs2.Unknown1AB8;
            SndDrvPs2.Unknown9C0[ch->voices[i] - sndgs.voicesspu].w = 0;
        }
    } else {
        for (i = 0; i < ch->numchan; i++) {
            MIX_playinit(ch->voices[i] - (sndgs.voicesspu + sndgs.voicesiopcpu), patchHeader->samplerep, 1,
                       base + patchHeader->sampleoffset[i], base + patchHeader->sampleoffset[0] + patchHeader->loopoffset[i], patchHeader->ptimestretchdata[i], ch->numchan, ch->frames,
                       patchHeader->sustainstart, patchHeader->sustainend, 0, 0, patchHeader->platformver, i);
        }
        SNDPLATFORM_setpitch__Fi(ch->voices[0]);
        SNDPLATFORM_set3dpos__Fi(ch->voices[0]);
        SNDPLATFORM_setfxlevel__Fii(ch->voices[0], 0);
        SNDPLATFORM_timemult__Fii(ch->voices[0], timeMult);
        SNDDRV_setcliplevel(ch->voices[0], clip);
        SNDPLATFORM_lowpass__Fii(ch->voices[0], lowpass);
        SNDPLATFORM_highpass(ch->voices[0], highpass);
        for (i = 0; i < ch->numchan; i++) {
            MIX_play(ch->voices[i] - (sndgs.voicesspu + sndgs.voicesiopcpu));
        }
    }
    return 0;
}
#endif
