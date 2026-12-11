#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5F18", SetHeapThreshold__Q23Snd6SystemQ23Snd6Devicef);
#ifdef SKIP_ASM
// The threshold is given from 0 to 1 and stored as a percentage; only the main heap has one.
Snd::Result Snd::System::SetHeapThreshold(Device device, float threshold)
{
    SNDSYSOPTS sso;
    Result result;
    if (device) {
        result = RESULT_ERR_INVOPT;
    } else {
        SNDSYS_getopts(&sso);
        sso.set.sndheapthreshold = threshold * 100.0f;
        SNDSYS_setopts(&sso);
        result = RESULT_OK;
    }
    return result;
}
#endif
