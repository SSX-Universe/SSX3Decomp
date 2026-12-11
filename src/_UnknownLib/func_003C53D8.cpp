#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C53D8", SetRandomSeed__Q23Snd6SystemUi);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.randomseed.
Snd::Result Snd::System::SetRandomSeed(unsigned int seed)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.randomseed = seed;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif
