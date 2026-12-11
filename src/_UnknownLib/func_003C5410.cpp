#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5410", SetUpdateRate__Q23Snd6Systemf);
#ifdef SKIP_ASM
// A rate in Hz is stored as a period in milliseconds; a negative value is kept as it is.
Snd::Result Snd::System::SetUpdateRate(float rate)
{
    SNDSYSOPTS sso;
    if (rate >= 0.0f) {
        rate = 1000.0f / rate;
    }
    SNDSYS_getopts(&sso);
    sso.set.updateperiod = rate;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif
