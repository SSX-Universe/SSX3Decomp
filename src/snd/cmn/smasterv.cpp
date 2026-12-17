#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/smasterv", SNDmastervol);
#ifdef SKIP_ASM
// Sets the master volume and updates the channels that are playing.
int SNDmastervol(int volume)
{
    int i;

    SNDSYS_entercritical();
    sndgs.Unknown175 = volume;
    for (i = 0; i < sndgs.voicestotal; i++) {
        CHANPUB* chan = &sndgs.chan[i];

        if (chan->status == 1 && chan->handle >= 0) {
            iSNDcalcvol(i);
            SNDPLATFORM_setvol(i);
        }
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif
