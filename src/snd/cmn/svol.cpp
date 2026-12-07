#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/svol", SNDvol);
#ifdef SKIP_ASM
int SNDvol(int handle, int volume)
{
    int voice;
    int chan;

    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        chan = -1;
        while (iSNDpatchkey(voice, &chan)) {
            CHANPUB* c = &D_0050A8E8.chan[chan];

            c->fadePer100Hz = 0;
            if (c->programmedVol == volume << 16) {
                return 0;
            }
            c->programmedVol = volume << 16;
            iSNDcalcvol(chan);
            SNDPLATFORM_setvol(chan);
            if (c->Unknown62[0] > 0) {
                SNDPLATFORM_setfxlevel(c->voices[0], 0);
            }
        }
    }
    return voice;
}
#endif
