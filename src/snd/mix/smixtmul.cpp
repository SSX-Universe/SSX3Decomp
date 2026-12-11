#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/mix/smixtmul", MIX_settimemult);
#ifdef SKIP_ASM
extern SNDMIXVOICE* D_00515D1C; // sndmix.smv

// Passes a voice's time multiplier to its time stretcher, if it has one.
void MIX_settimemult(int voice, int timemult)
{
    SNDMIXVOICE* psmv = D_00515D1C + voice;
    TIMESTRETCHSTATE* ptss = (TIMESTRETCHSTATE*)psmv->ptss;
    if (ptss) {
        SFILTER_timestretchsetratio(ptss, timemult);
    }
}
#endif
