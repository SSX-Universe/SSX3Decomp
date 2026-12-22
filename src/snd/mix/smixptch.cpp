#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/mix/smixptch", MIX_setpitch);
#ifdef SKIP_ASM
// Sets a mixer voice's pitch (capped at 0x20000), creating its resampler on first use.
void MIX_setpitch(int voice, int pitch)
{
    SNDMIXVOICE* psmv;
    if (pitch > 0x20000) {
        pitch = 0x20000;
    }
    psmv = sndmix.smv + voice;
    if (psmv->prss == 0) {
        int method;
        psmv->prss = (RSFSTATE*)SNDMEMI_allocz(0x38);
        method = sndmix.resamplequality >= 0x32;
        psmv->prss->sfn.restorefn = 0;
        psmv->prss->sfn.priority = 0xA0;
        psmv->prss->sfn.requester = 0;
        SFILTER_rsfinit(psmv->prss, sndgs.Unknown17A, method);
        SFILTER_add(&psmv->filterhead, &psmv->prss->sfn);
    }
    SFILTER_rsfsetpitch(psmv->prss, pitch);
}
#endif
