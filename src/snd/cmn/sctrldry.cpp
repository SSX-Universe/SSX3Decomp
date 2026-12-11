#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sctrldry", SNDCTRL_drylevel);
#ifdef SKIP_ASM
// Sets a sound's dry level: stores it in every channel the sound's voice patch key walks and applies it to the
// driver (SNDPLATFORM_setdrylevel, PSP SNDDRV_applyDryLevel). Returns the voice index, negative for a dead handle.
int SNDCTRL_drylevel(int sound, int drylevel)
{
    int voice;
    int channel;

    voice = SNDVOICEI_get(sound);
    if (voice >= 0) {
        channel = -1;
        while (iSNDpatchkey(voice, &channel) != 0) {
            sndgs.chan[channel].drylevel = drylevel;
            SNDPLATFORM_setdrylevel(channel);
        }
    }
    return voice;
}
#endif
