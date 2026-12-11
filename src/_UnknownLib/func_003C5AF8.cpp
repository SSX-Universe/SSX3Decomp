#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5AF8", SetIopModulePath__Q23Snd6SystemPCc);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.iopmodulepath.
Snd::Result Snd::System::SetIopModulePath(const char* iopModulePath)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.iopmodulepath = (char*)iopModulePath;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif
