#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/stimemul", SNDCTRL_timemult);
#ifdef SKIP_ASM
int SNDCTRL_timemult(int handle, int value)
{
    int voice = SNDVOICEI_get(handle);

    if (voice >= 0) {
        int key = -1;
        while (iSNDpatchkey(voice, &key)) {
            D_0050A8E8.chan[key].timemult = value;
            SNDPLATFORM_timemult(key, value);
        }
    }
    return 0;
}
#endif
