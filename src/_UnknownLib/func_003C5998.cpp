#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5998", SetResampleQuality__Q23Snd6SystemQ23Snd6Devicef);
#ifdef SKIP_ASM
// The quality is given from 0 to 1 and stored as a percentage.
Snd::Result Snd::System::SetResampleQuality(Device device, float quality)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    switch (device) {
    case DEVICE_MAIN:
        sso.set.resamplequality = quality * 100.0f;
        break;
    case DEVICE_IOP:
        sso.set.iopcpuresamplequality = quality * 100.0f;
        break;
    default:
        return RESULT_ERR_INVOPT;
    }
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif
