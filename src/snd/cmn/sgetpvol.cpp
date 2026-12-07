#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sgetpvol", SNDCTRL_getprogvol);
#ifdef SKIP_ASM
int SNDCTRL_getprogvol(int handle)
{
    int voice = SNDVOICEI_get(handle);
    if (voice < 0) {
        return -8;
    }
    return D_0050A8E8.chan[voice].programmedVol >> 16;
}
#endif
