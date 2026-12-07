#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003BC6B8", SNDpitchbend__Fii);
#ifdef SKIP_ASM
int SNDpitchbend(int handle, int bend)
{
    int voice;
    int key;
    CHANPUB* chan;

    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            chan = &D_0050A8E8.chan[key];
            if (chan->pitchbend == bend || chan->bendrange == 0) {
                return 0;
            }
            chan->pitchbend = bend;
            chan->detunepitch = 0;
            iSNDcalcpitch(key);
            SNDPLATFORM_setpitch(key);
        }
    }
    return voice;
}
#endif
