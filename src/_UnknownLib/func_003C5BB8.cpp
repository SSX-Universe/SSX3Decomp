#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5BB8", SetRouteHardwareFxToIop__Q23Snd6Systemb);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.routespufxtoiopcpu.
Snd::Result Snd::System::SetRouteHardwareFxToIop(bool enable)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.routespufxtoiopcpu = enable;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif
