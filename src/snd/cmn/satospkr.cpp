#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/satospkr", SNDI_equalpower__FP11SNDGAINPAIRiii);

INCLUDE_ASM("snd/cmn/satospkr", SNDI_precalcaztospkrvol__Fv);

INCLUDE_ASM("snd/cmn/satospkr", SNDI_aztospkrvol__FiPf);

INCLUDE_ASM("snd/cmn/satospkr", SNDI_freespkrtable__Fv);
#ifdef SKIP_ASM
void SNDI_freespkrtable()
{
    SNDSYS_entercritical();
    if (sndaztospkr) {
        SNDMEMI_free(sndaztospkr_buf);
    }
    SNDSYS_leavecritical();
}
#endif
