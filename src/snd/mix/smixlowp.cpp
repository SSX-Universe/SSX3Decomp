#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/mix/smixlowp", MIX_setlowpass);
#ifdef SKIP_ASM
extern SNDMIXVOICE* D_00515D1C; // sndmix.smv

// 98.38%, see docs/problematic_functions.md. Sets a mixer voice's low pass ratio as a fraction of the output rate
// (1.0 or more removes the filter). The rounding add and conversion are in both arms (retail's single copy is
// cross-jumping's merge), so the conversion starts its own block and the 0x100 store stays after it.
void MIX_setlowpass(int voice, float ratio)
{
    SNDMIXVOICE* psmv = D_00515D1C + voice;
    int values[3];
    float half;
    float scaled;
    int rounded;
    if (ratio < 1.0f) {
        if (psmv->plps == 0) {
            psmv->plps = (LPFRCSTATE*)SNDMEMI_allocz(0x28);
            psmv->plps->sfn.restorefn = 0;
            psmv->plps->sfn.priority = 0x28;
            psmv->plps->sfn.requester = 0;
            SFILTER_createLPFRC(psmv->plps);
            SFILTER_add(&psmv->filterhead, &psmv->plps->sfn);
        }
        half = 0.5f;
        values[1] = sndgs.sso.set.outputrate << 8;
        scaled = ratio * (float)sndgs.sso.set.outputrate;
        if (scaled < 0.0f) {
            half = -0.5f;
            half += scaled;
            rounded = (int)half;
        } else {
            half += scaled;
            rounded = (int)half;
        }
        values[0] = rounded << 7;
        values[2] = 0x100;
        SFILTER_modifyLPFRC(psmv->plps, values);
    } else if (psmv->plps != 0) {
        SFILTER_remove(&psmv->filterhead, &psmv->plps->sfn);
        SNDMEMI_free(psmv->plps);
        psmv->plps = 0;
    }
}
#endif
