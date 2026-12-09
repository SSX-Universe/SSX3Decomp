#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C27E0", SNDPLATFORM_setfxlevel);
#ifdef SKIP_ASM
/* 98.88%, see docs/problematic_functions.md. */
/* The parts of the sound library structures this uses (snd.h is C++ only): CHANPUB (0x8C bytes), sndgs and the sound
   platform state at D_0050AD00 (see snd.h for the full layouts). */
typedef struct {
    int handle;
    short voices[6];
    char Unknown10[0x14];
    unsigned short rendermode;
    char Unknown26[0x22];
    float finalvol;
    char Unknown4C[0x14];
    char Unknown60[2];
    short Unknown62;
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

extern tSndPlatform D_0050AD00;
void func_003C8598(int voice, int bus, float level); /* the mixer voices fx level (unnamed) */

/* Applies the level SNDI_calcfxlevel worked out for an fx bus to each of the channels voices. SPU voices (rendermode
   8) only have the send switched on or off in the voice mask (the second cores copy too when outputspdifmode is 2);
   rendermode 0x100 voices get a byte level (finalvol * level scaled to 127) in the voice table; the rest go to the
   mixer as a 0 to 1 level. The voices count is the byte at 0x23. */
int SNDPLATFORM_setfxlevel(int key, int bus)
{
    tChan* chan = &sndgs.chan[key];
    int i;

    if (chan->rendermode & 8) {
        for (i = 0; i < *((unsigned char*)chan + 0x23); i++) {
            if (chan->Unknown62 != 0) {
                *(unsigned long*)D_0050AD00.table |= 1UL << chan->voices[i];
            } else {
                *(unsigned long*)D_0050AD00.table &= ~(1UL << chan->voices[i]);
            }
            if (sndgs.outputspdifmode == 2) {
                if (chan->Unknown62 != 0) {
                    *(unsigned long*)D_0050AD00.table |= 1UL << (chan->voices[i] + 24);
                } else {
                    *(unsigned long*)D_0050AD00.table &= ~(1UL << (chan->voices[i] + 24));
                }
            }
        }
    } else if (chan->rendermode & 0x100) {
        int level = (int)(chan->finalvol * (&chan->Unknown62)[bus] * (127.0f / 32767.0f));
        for (i = 0; i < *((unsigned char*)chan + 0x23); i++) {
            D_0050AD00.table[0x1AC + (bus + ((chan->voices[i] - sndgs.voicesspu) << 4))] = level;
        }
    } else {
        float level = chan->finalvol * (&chan->Unknown62)[bus] / 32767.0f;
        for (i = 0; i < *((unsigned char*)chan + 0x23); i++) {
            func_003C8598(chan->voices[i] - (sndgs.voicesspu + sndgs.voicesiopcpu), bus, level);
        }
    }
    return 0;
}
#endif
