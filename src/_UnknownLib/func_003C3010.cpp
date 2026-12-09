#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C3010", SNDPLATFORM_timemult__Fii);
#ifdef SKIP_ASM
int SNDPLATFORM_timemult(int key, int timemult)
{
    CHANPUB* chan = &sndgs.chan[key];
    int i;

    if (chan->rendermode & 4) {
        for (i = 0; i < chan->numchan; i++) {
            MIX_settimemult(chan->voices[i] - (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu), timemult);
        }
    }
    return 0;
}
#endif
