#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/slowpass", SNDCTRL_lowpass);
#ifdef SKIP_ASM
int SNDCTRL_lowpass(int handle, int value)
{
    int voice = SNDVOICEI_get(handle);

    if (voice >= 0) {
        int key = -1;
        while (iSNDpatchkey(voice, &key)) {
            SNDPLATFORM_lowpass(key, value);
        }
    }
    return voice;
}
#endif
