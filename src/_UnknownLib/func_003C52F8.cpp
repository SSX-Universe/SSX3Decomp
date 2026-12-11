#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C52F8", SetMaxBanks__Q23Snd6Systemi);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.maxbanks.
Snd::Result Snd::System::SetMaxBanks(int banks)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.maxbanks = banks;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif
