#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5AC0", SetSndLoadsIopModules__Q23Snd6Systemb);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.loadiopmodules.
Snd::Result Snd::System::SetSndLoadsIopModules(bool loadIopModules)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.loadiopmodules = loadIopModules;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif
