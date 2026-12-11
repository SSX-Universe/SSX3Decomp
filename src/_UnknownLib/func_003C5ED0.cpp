#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5ED0", SetHeapFastRam__Q23Snd6SystemPvi);
#ifdef SKIP_ASM
Snd::Result Snd::System::SetHeapFastRam(void* pmem, int size)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.fastramaddr = pmem;
    sso.set.fastramsize = size;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif
