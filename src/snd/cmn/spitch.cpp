#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/spitch", SNDpitchmult);
#ifdef SKIP_ASM
int SNDpitchmult(int handle, int pitch)
{
    int voice;
    int key;
    CHANPUB* chan;

    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            chan = &D_0050A8E8.chan[key];
            if (chan->progpitch == pitch) {
                return 0;
            }
            chan->progpitch = pitch;
            iSNDcalcpitch(key);
            SNDPLATFORM_setpitch(key);
        }
    }
    return voice;
}
#endif
