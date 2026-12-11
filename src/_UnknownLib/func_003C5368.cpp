#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5368", SetMaxStreams__Q23Snd6Systemi);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.maxstreams.
Snd::Result Snd::System::SetMaxStreams(int maxstreams)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.maxstreams = maxstreams;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif
