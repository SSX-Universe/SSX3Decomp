#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C3178", SNDPLATFORM_lowpass__Fii);
#ifdef SKIP_ASM
// Sets the low-pass cutoff of each of a channel's voices, as a fraction of half the output rate.
void SNDPLATFORM_lowpass(int key, int cutoff)
{
    CHANPUB* chan = &D_0050A8E8.chan[key];
    int i;

    if (chan->rendermode & 4) {
        float ratio = cutoff * (1.0f / (D_0050A8E8.sso.set.outputrate * 0.5f));

        for (i = 0; i < chan->numchan; i++) {
            MIX_setlowpass(chan->voices[i] - (D_0050A8E8.sso.set.voicesspu + D_0050A8E8.sso.set.voicesiopcpu), ratio);
        }
    }
}
#endif
