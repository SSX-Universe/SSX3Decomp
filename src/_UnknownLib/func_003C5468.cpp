#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5468", GetUpdateRate__Q23Snd6SystemPf);
#ifdef SKIP_ASM
Snd::Result Snd::System::GetUpdateRate(float* prate)
{
    SNDSYSOPTS sso;
    float period;
    SNDSYS_getopts(&sso);
    period = sso.set.updateperiod;
    *prate = period;
    if (period >= 0.0f) {
        *prate = 1000.0f / period;
    }
    return RESULT_OK;
}
#endif
