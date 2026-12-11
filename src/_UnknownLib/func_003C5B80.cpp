#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5B80", SetRouteMainFxToIop__Q23Snd6Systemb);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.routemaincpufxtoiopcpu.
Snd::Result Snd::System::SetRouteMainFxToIop(bool enable)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.routemaincpufxtoiopcpu = enable;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif
