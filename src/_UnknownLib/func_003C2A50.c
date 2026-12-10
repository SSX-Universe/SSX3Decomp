#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C2A50", SNDPLATFORM_setvol__Fi);
#ifdef SKIP_ASM
/* The parts of the sound library structures this uses (snd.h is C++ only): CHANPUB (0x8C bytes), sndgs and the sound
   platform state at D_0050AD00 (see snd.h for the full layouts). */
typedef struct {
    int handle;
    short voices[6];
    char Unknown10[0x13];
    unsigned char numchan;
    unsigned short rendermode;
    char Unknown26[0x22];
    float finalvol;
    char Unknown4C[0x13];
    signed char drylevel;
    char Unknown60[0x2C];
} tChan;
typedef struct {
    char Unknown00[0x2F];
    unsigned char voicesiopcpu;
    unsigned char voicesspu;
    char Unknown31[0x16];
    unsigned char outputchannels;
    unsigned char outputlfe;
    unsigned char outputspdifmode;
    char Unknown4A[0x1A6];
    tChan* chan;
} tSndGlobals;
extern tSndGlobals sndgs;
typedef struct {
    char Unknown0[6];
    signed char l;
    signed char r;
} tSpuVoice;
typedef struct {
    char Unknown0[6];
    signed char c[10];
} tMixerVoice;
typedef struct {
    char Unknown000[0x20];
    tSpuVoice a[48];
    tMixerVoice b[1];
} tVoiceTable;
typedef struct {
    float p[5]; /* a gain per speaker */
    char Unknown14[0xC];
} tSpeakers;
typedef struct {
    char Unknown000[0xCB0];
    tVoiceTable* table;
    char UnknownCB4[0xE98 - 0xCB4];
    tSpeakers speakers[1];
} tSndPlatform;
extern tSndPlatform D_0050AD00;
extern tSpeakers D_0050BB98[]; /* the same speaker gains */
void func_003C8560(int voice, int output, float gain); /* the mixer voices dry gain (unnamed) */

/* Applies a channel's volume and speaker gains to each of its voices (SNDDRV_applyVolume in the DevvyDont decomp). */
void SNDPLATFORM_setvol__Fi(int key)
{
    tChan* ch;
    float sc;
    int i;
    int j;
    int outputCount;

    ch = &sndgs.chan[key];
    if (ch->rendermode & 8) {
        for (i = 0; i < ch->numchan; i++) {
            if (sndgs.outputspdifmode != 2) {
                D_0050AD00.table->a[ch->voices[i]].l = D_0050AD00.speakers[ch->voices[i]].p[1] * ch->finalvol * 127.0f;
                D_0050AD00.table->a[ch->voices[i]].r = D_0050AD00.speakers[ch->voices[i]].p[0] * ch->finalvol * 127.0f;
            } else {
                if (sndgs.outputchannels == 4) {
                    D_0050AD00.table->a[ch->voices[i]].l = D_0050AD00.speakers[ch->voices[i]].p[3] * ch->finalvol * 127.0f;
                    D_0050AD00.table->a[ch->voices[i]].r = D_0050AD00.speakers[ch->voices[i]].p[0] * ch->finalvol * 127.0f;
                    D_0050AD00.table->a[ch->voices[i] + 0x18].l = D_0050AD00.speakers[ch->voices[i]].p[2] * ch->finalvol * 127.0f;
                    D_0050AD00.table->a[ch->voices[i] + 0x18].r = D_0050AD00.speakers[ch->voices[i]].p[1] * ch->finalvol * 127.0f;
                } else {
                    D_0050AD00.table->a[ch->voices[i]].l = D_0050AD00.speakers[ch->voices[i]].p[4] * ch->finalvol * 127.0f;
                    D_0050AD00.table->a[ch->voices[i]].r = D_0050AD00.speakers[ch->voices[i]].p[1] * ch->finalvol * 127.0f;
                    D_0050AD00.table->a[ch->voices[i] + 0x18].l = D_0050AD00.speakers[ch->voices[i]].p[3] * ch->finalvol * 127.0f;
                    D_0050AD00.table->a[ch->voices[i] + 0x18].r = D_0050AD00.speakers[ch->voices[i]].p[2] * ch->finalvol * 127.0f;
                }
            }
        }
    } else if (ch->rendermode & 0x100) {
        outputCount = sndgs.outputchannels + sndgs.outputlfe;
        sc = ch->finalvol * (float)ch->drylevel * 0.0078740157186985016f;
        for (i = 0; i < ch->numchan; i++) {
            for (j = 0; j < outputCount; j++) {
                D_0050AD00.table->b[ch->voices[i] - sndgs.voicesspu].c[j] = sc * D_0050AD00.speakers[ch->voices[i]].p[j] * 127.0f;
            }
        }
    } else {
        outputCount = sndgs.outputchannels + sndgs.outputlfe;
        sc = ch->finalvol * (float)ch->drylevel * 0.0078740157186985016f;
        for (i = 0; i < ch->numchan; i++) {
            for (j = 0; j < outputCount; j++) {
                func_003C8560(ch->voices[i] - (sndgs.voicesspu + sndgs.voicesiopcpu), j, sc * D_0050BB98[ch->voices[i]].p[j]);
            }
        }
    }
}
#endif
