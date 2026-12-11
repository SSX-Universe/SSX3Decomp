#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5FD0", SetFunctionProfiler__Q23Snd6SystemPFv_vT1);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.vec.profileenter and profileleave.
Snd::Result Snd::System::SetFunctionProfiler(void (*enter)(), void (*leave)())
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.vec.profileenter = (void*)enter;
    sso.vec.profileleave = (void*)leave;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif
