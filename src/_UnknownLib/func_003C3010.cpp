#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C3010", SNDPLATFORM_timemult__Fii);
#ifdef SKIP_ASM
int SNDPLATFORM_timemult(int key, int timemult)
{
    CHANPUB* chan = &D_0050A8E8.chan[key];
    int i;

    if (chan->rendermode & 4) {
        for (i = 0; i < chan->numchan; i++) {
            MIX_settimemult(chan->voices[i] - (D_0050A8E8.sso.set.voicesspu + D_0050A8E8.sso.set.voicesiopcpu), timemult);
        }
    }
    return 0;
}
#endif
