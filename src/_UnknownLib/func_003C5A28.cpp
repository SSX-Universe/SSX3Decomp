#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5A28", GetResampleQuality__Q23Snd6SystemQ23Snd6DevicePf);
#ifdef SKIP_ASM
// Gives the resample quality of the main CPU or the IOP as a fraction.
Snd::Result Snd::System::GetResampleQuality(Device device, float* pQuality)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    switch (device) {
    case DEVICE_MAIN:
        *pQuality = sso.set.resamplequality * 0.01f;
        break;
    case DEVICE_IOP:
        *pQuality = sso.set.iopcpuresamplequality * 0.01f;
        break;
    default:
        return RESULT_ERR_INVOPT;
    }
    return RESULT_OK;
}
#endif
