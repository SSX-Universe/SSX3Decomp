#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sautovol", SNDautovol);
#ifdef SKIP_ASM
int SNDautovol(int handle, int fadeTime, int volume)
{
    int voice;
    int chan;

    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        if (fadeTime <= 0) {
            fadeTime = 1;
        }
        chan = -1;
        volume <<= 16;
        while (iSNDpatchkey(voice, &chan)) {
            CHANPUB* c = &D_0050A8E8.chan[chan];

            c->fadeTargetVol = volume;
            c->fadePer100Hz = (volume - c->programmedVol) / fadeTime;
        }
    }
    return voice;
}
#endif
