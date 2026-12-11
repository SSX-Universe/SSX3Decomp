#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5F70", GetHeapThreshold__Q23Snd6SystemQ23Snd6DevicePf);
#ifdef SKIP_ASM
// Gives the stored percentage as a fraction; only the main heap has one.
Snd::Result Snd::System::GetHeapThreshold(Device device, float* pthreshold)
{
    SNDSYSOPTS sso;
    Result result;
    *pthreshold = 0.0f;
    if (device != DEVICE_MAIN) {
        result = RESULT_ERR_INVOPT;
    } else {
        SNDSYS_getopts(&sso);
        result = RESULT_OK;
        *pthreshold = sso.set.sndheapthreshold * 0.01f;
    }
    return result;
}
#endif
