#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C53A0", SetStealEqualPriorityVoices__Q23Snd6Systemb);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.stealequalpriorityvoices.
Snd::Result Snd::System::SetStealEqualPriorityVoices(bool stealequalpriority)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.stealequalpriorityvoices = stealequalpriority;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif
