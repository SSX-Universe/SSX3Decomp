#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B8700", SNDCTRL_drylevel);
#ifdef SKIP_ASM
/* include/snd.h is C++ only, so what this function uses is declared here (names from the PSP build; the callees
   with C++ names use their compiler names). */
typedef struct {
    char Unknown00[0x5F];
    unsigned char drylevel;
    char Unknown60[0x2C];
} tUnknownSndChannel; /* size 0x8C */

typedef struct {
    char Unknown000[0x1F0];
    tUnknownSndChannel* chan; /* indexed by channel number */
} tUnknownSndGlobals;

extern tUnknownSndGlobals sndgs;

int SNDVOICEI_get__Fi(int sound);
int iSNDpatchkey__FiPi(int voice, int* channel);
void SNDPLATFORM_setdrylevel(int channel);

/* Sets a sound's dry level: stores it in every channel the sound's voice patch key walks and applies it to the
   driver (SNDPLATFORM_setdrylevel, PSP SNDDRV_applyDryLevel). Returns the voice index, negative for a dead handle. */
int SNDCTRL_drylevel(int sound, int drylevel)
{
    int voice;
    int channel;

    voice = SNDVOICEI_get__Fi(sound);
    if (voice >= 0) {
        channel = -1;
        while (iSNDpatchkey__FiPi(voice, &channel) != 0) {
            sndgs.chan[channel].drylevel = drylevel;
            SNDPLATFORM_setdrylevel(channel);
        }
    }
    return voice;
}
#endif
