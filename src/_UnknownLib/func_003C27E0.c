#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C27E0", SNDPLATFORM_setfxlevel);
#ifdef SKIP_ASM
/* The parts of the sound library structures this uses (snd.h is C++ only): CHANPUB (0x8C bytes), sndgs and the sound
   platform state at SndDrvPs2 (see snd.h for the full layouts). */
typedef struct {
    int handle;
    short voices[6];
    char Unknown10[0x13];
    unsigned char numchan;
    unsigned short rendermode;
    char Unknown26[0x22];
    float finalvol;
    char Unknown4C[0x14];
    char Unknown60[2];
    short fxsend[1];
    char Unknown64[0x28];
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
    char Unknown000[0xCB0];
    char* table; /* the voice table (see snd.h tUnknownSndVoiceTable) */
} tSndPlatform;

extern tSndPlatform SndDrvPs2;
typedef struct {
    char Unknown000[0x1AC];
    char v[1][16]; /* the send levels of each mixer voice */
} tVoiceLevels;
void MIX_setfxsendlevel(int voice, int bus, float level); /* the mixer voices fx level (unnamed) */

/* Applies the level SNDI_calcfxlevel worked out for an fx bus to each of the channels voices. SPU voices (rendermode
   8) only have the send switched on or off in the voice mask (the second cores copy too when outputspdifmode is 2);
   rendermode 0x100 voices get a byte level (finalvol * level scaled to 127) in the voice table; the rest go to the
   mixer as a 0 to 1 level. */
int SNDPLATFORM_setfxlevel(int key, int bus)
{
    tChan* chan = &sndgs.chan[key];
    int i;

    if (chan->rendermode & 8) {
        for (i = 0; i < chan->numchan; i++) {
            if (chan->fxsend[0] != 0) {
                *(unsigned long*)SndDrvPs2.table |= 1UL << chan->voices[i];
            } else {
                *(unsigned long*)SndDrvPs2.table &= ~(1UL << chan->voices[i]);
            }
            if (sndgs.outputspdifmode == 2) {
                if (chan->fxsend[0] != 0) {
                    *(unsigned long*)SndDrvPs2.table |= 1UL << (chan->voices[i] + 24);
                } else {
                    *(unsigned long*)SndDrvPs2.table &= ~(1UL << (chan->voices[i] + 24));
                }
            }
        }
    } else if (chan->rendermode & 0x100) {
        int level = (int)(chan->finalvol * chan->fxsend[bus] * (127.0f / 32767.0f));
        for (i = 0; i < chan->numchan; i++) {
            ((tVoiceLevels*)SndDrvPs2.table)->v[chan->voices[i] - sndgs.voicesspu][bus] = level;
        }
    } else {
        float level = chan->finalvol * chan->fxsend[bus] / 32767.0f;
        for (i = 0; i < chan->numchan; i++) {
            MIX_setfxsendlevel(chan->voices[i] - (sndgs.voicesspu + sndgs.voicesiopcpu), bus, level);
        }
    }
    return 0;
}
#endif
