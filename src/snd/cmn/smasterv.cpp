#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/smasterv", SNDmastervol);
#ifdef SKIP_ASM
// Sets the master volume and updates the channels that are playing.
int SNDmastervol(int volume)
{
    int i;

    SNDSYS_entercritical();
    D_0050A8E8.Unknown175 = volume;
    for (i = 0; i < D_0050A8E8.Unknown17E; i++) {
        CHANPUB* chan = &D_0050A8E8.chan[i];

        if (chan->Unknown69 == 1 && chan->handle >= 0) {
            func_003BA7B0(i);
            func_003C2A50(i);
        }
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif
