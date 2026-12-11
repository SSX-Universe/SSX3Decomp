#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5330", GetMaxBanks__Q23Snd6SystemPi);
#ifdef SKIP_ASM
Snd::Result Snd::System::GetMaxBanks(int* pbanks)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    *pbanks = sso.set.maxbanks;
    return RESULT_OK;
}
#endif
