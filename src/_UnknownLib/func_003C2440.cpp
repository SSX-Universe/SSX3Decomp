#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C2440", SNDPLATFORM_stop__Fi);
#ifdef SKIP_ASM
int SNDPLATFORM_stop(int key)
{
    CHANPUB* chan = &D_0050A8E8.chan[key];
    int i;

    if (chan->rendermode & 0x8) {
        for (i = 0; i < chan->numchan; i++) {
            D_0050AD00.Unknown0CB0->Unknown020[chan->voices[i]].Unknown0 = 0;
            SNDVOICEI_free(chan->voices[i]);
            if (D_0050A8E8.sso.set.outputspdifmode == 2) {
                D_0050AD00.Unknown0CB0->Unknown020[chan->voices[i] + 24].Unknown0 = 0;
            }
        }
    } else if (chan->rendermode & 0x100) {
        for (i = 0; i < chan->numchan; i++) {
            D_0050AD00.Unknown0CB0->Unknown1A0[chan->voices[i] - D_0050A8E8.sso.set.voicesspu].Unknown0 = 0;
            SNDVOICEI_free(chan->voices[i]);
        }
    } else {
        for (i = 0; i < chan->numchan; i++) {
            func_003C8468(chan->voices[i] - (D_0050A8E8.sso.set.voicesspu + D_0050A8E8.sso.set.voicesiopcpu));
            SNDVOICEI_free(chan->voices[i]);
        }
    }
    return 0;
}
#endif
