#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/mix/smixlowp", MIX_setlowpass);
#ifdef SKIP_ASM
extern SNDMIXVOICE* D_00515D1C; // sndmix.smv

// 90.41%, see docs/problematic_functions.md. Sets a mixer voice's low pass ratio as a fraction of the output rate (1.0 or more removes the filter).
void MIX_setlowpass(int voice, float ratio)
{
    SNDMIXVOICE* psmv = D_00515D1C + voice;
    int values[3];
    float scaled;

    if (ratio < 1.0f) {
        if (psmv->plps == 0) {
            psmv->plps = (LPFRCSTATE*)SNDMEMI_allocz(0x28);
            psmv->plps->sfn.restorefn = 0;
            psmv->plps->sfn.priority = 0x28;
            psmv->plps->sfn.requester = 0;
            SFILTER_createLPFRC(psmv->plps);
            SFILTER_add(&psmv->filterhead, &psmv->plps->sfn);
        }
        values[1] = sndgs.sso.set.outputrate << 8;
        scaled = ratio * (float)sndgs.sso.set.outputrate;
        values[0] = (int)(scaled + (scaled < 0.0f ? -0.5f : 0.5f)) << 7;
        values[2] = 0x100;
        SFILTER_modifyLPFRC(psmv->plps, values);
    } else if (psmv->plps != 0) {
        SFILTER_remove(&psmv->filterhead, &psmv->plps->sfn);
        SNDMEMI_free(psmv->plps);
        psmv->plps = 0;
    }
}
#endif
