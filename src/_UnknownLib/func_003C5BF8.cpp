#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5BF8", SetAbortHandler__Q23Snd6SystemPFPCc_v);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.vec.abortmsg.
Snd::Result Snd::System::SetAbortHandler(void (*abortMessage)(const char*))
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.vec.abortmsg = (void (*)(char*))abortMessage;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif
