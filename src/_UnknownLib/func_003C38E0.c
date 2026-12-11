#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C38E0", SNDPLATFORM_set3dpos__Fi);
#ifdef SKIP_ASM
// One channel (CHANPUB in snd.h, which this C unit cannot use); only what this function reads.
typedef struct {
    char Unknown00[0x4];
    short voices[6];
    char Unknown10[0xC];
    unsigned short azimuth;
    char Unknown1E[5];
    unsigned char numchan;
    unsigned short rendermode;
    char Unknown26[0x2A];
    unsigned short azimuthOffsets[6]; // 0x50
    char Unknown5C[0x30];
} tUnknownSndChannel; // 0x8C

typedef struct {
    char Unknown00[0x47];
    unsigned char outputchannels;
    unsigned char outputlfe;
    char Unknown49[0x1F0 - 0x49];
    tUnknownSndChannel* chans; // 0x1F0
} tUnknownSndGlobals;

// The speaker gains of a voice; a channel's own record also keeps its last direction at the end.
typedef union {
    float gain[8];
    struct {
        char Unknown00[0x1C];
        short dx;
        short dy;
    } direction;
} tUnknownSndGains;

// The speaker direction and level of each input channel, for each way of laying them out.
typedef struct {
    unsigned short azimuth;
    short level;
} tUnknownSndSource;

typedef struct {
    char Unknown00[0xC];
    int UnknownC;
    int Unknown10;
    char Unknown14[0xC];
} tUnknownSndVoiceState; // 0x20

typedef struct {
    char Unknown000[0xE8C];
    tUnknownSndVoiceState voice[1];
} tUnknownSndPlatform;

extern tUnknownSndGlobals sndgs;
extern tUnknownSndGains D_0050BB98[];
extern tUnknownSndSource D_0050AB20[][6];
extern tUnknownSndPlatform SndDrvPs2;

void SNDDRV_azimuthgains(unsigned int angle, float* out);
void SNDDRV_mirrorgains(int angle, float* x, float* y, int dx, int dy);
void SNDI_aztospkrvol__FiPf(int azimuth, float* gain);
void SNDPLATFORM_setvol__Fi(int key);

// 21.48%: same behaviour, see docs/problematic_functions.md. EA sound library (C; the name is the retail symbol).
// Works out the speaker gains of a channel's voices from its direction, then applies the volume.
void SNDPLATFORM_set3dpos__Fi(int key)
{
    tUnknownSndChannel* ch = &sndgs.chans[key];
    tUnknownSndGains* gains = &D_0050BB98[key];
    float rear[8];
    int i;
    int j;

    if (sndgs.outputchannels == 1) {
        for (i = 0; i < ch->numchan; i++) {
            int voice = ch->voices[i];
            D_0050BB98[voice].gain[1] = 0.7071068f;
            D_0050BB98[voice].gain[0] = 0.7071068f;
        }
        if (ch->numchan == 6) {
            SndDrvPs2.voice[ch->voices[5]].UnknownC = 0;
            SndDrvPs2.voice[ch->voices[5]].Unknown10 = 0;
        }
        SNDPLATFORM_setvol__Fi(key);
        return;
    }

    if (ch->numchan == 1) {
        if (sndgs.outputlfe) {
            gains->gain[sndgs.outputchannels] = 0.0f;
        }
        if (ch->rendermode & 0x40) {
            SNDDRV_azimuthgains(ch->azimuth, gains->gain);
            SNDDRV_mirrorgains(ch->azimuth, &gains->gain[1], &gains->gain[0], gains->direction.dx, gains->direction.dy);
            gains->direction.dx = (int)(gains->gain[1] * 32767.0f);
            gains->direction.dy = (int)(gains->gain[0] * 32767.0f);
        } else {
            SNDI_aztospkrvol__FiPf(ch->azimuth, gains->gain);
        }
        if (sndgs.outputchannels == 5 && (ch->rendermode & 8)) {
            SNDI_aztospkrvol__FiPf((unsigned short)(ch->azimuth - 0x8000), rear);
            gains->gain[4] = rear[2];
            gains->gain[1] = rear[3];
        }
    } else {
        int layout = 0;

        if (sndgs.outputchannels == 5 && !sndgs.outputlfe) {
            layout = ch->numchan == 6 ? 1 : 0;
        } else if (sndgs.outputchannels == 4) {
            layout = (unsigned char)(ch->numchan - 5) <= 1 ? 2 : 0;
        } else if (sndgs.outputchannels == 2) {
            if (ch->rendermode & 0x40) {
                layout = ch->numchan == 6;
            } else if ((unsigned char)(ch->numchan - 5) < 2) {
                layout = 3;
            } else {
                layout = ch->numchan == 4 ? 5 : 0;
            }
        }

        for (i = 0; i < ch->numchan; i++) {
            if (i == 5 && sndgs.outputlfe) {
                for (j = 0; j < sndgs.outputchannels; j++) {
                    D_0050BB98[ch->voices[i]].gain[j] = 0.0f;
                }
                D_0050BB98[ch->voices[i]].gain[j] = 1.0f;
            } else if (ch->rendermode & 0x40) {
                SNDDRV_azimuthgains((unsigned short)(ch->azimuthOffsets[i] + D_0050AB20[layout][i].azimuth),
                              D_0050BB98[ch->voices[i]].gain);
            } else {
                SNDI_aztospkrvol__FiPf(ch->azimuthOffsets[i] + (short)D_0050AB20[layout][i].azimuth,
                                       D_0050BB98[ch->voices[i]].gain);
                if (ch->numchan >= 5 && i == 1 && sndgs.outputchannels == 5 && (ch->rendermode & 8)) {
                    SNDI_aztospkrvol__FiPf(0x8000, rear);
                    D_0050BB98[ch->voices[1]].gain[4] = rear[2];
                    D_0050BB98[ch->voices[1]].gain[1] = rear[3];
                }
            }
            if (sndgs.outputchannels + sndgs.outputlfe) {
                float level = D_0050AB20[layout][i].level;
                for (j = 0; j < sndgs.outputchannels + sndgs.outputlfe; j++) {
                    D_0050BB98[ch->voices[i]].gain[j] = D_0050BB98[ch->voices[i]].gain[j] * level / 32767.0f;
                }
            }
            if ((ch->rendermode & 0x40) &&
                (unsigned int)(ch->azimuthOffsets[i] + (short)D_0050AB20[layout][i].azimuth - 0x4001) < 0x7FFF) {
                D_0050BB98[ch->voices[i]].gain[0] = -D_0050BB98[ch->voices[i]].gain[0];
            }
        }
    }
    SNDPLATFORM_setvol__Fi(key);
}
#endif
