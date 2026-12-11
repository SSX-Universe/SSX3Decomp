#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C57F0", CapVoices__Q23Snd6SystemQ23Snd6DevicePi);
#ifdef SKIP_ASM
// The most voices each device can have (the capability bytes at 6, 7 and 8).
Snd::Result Snd::System::CapVoices(Device device, int* pvoices)
{
    SNDSYSOPTS sso;
    *pvoices = 0;
    SNDSYS_getopts(&sso);
    switch (device) {
    case DEVICE_MAIN:
        *pvoices = (unsigned char)sso.cap[6];
        break;
    case DEVICE_IOP:
        *pvoices = (unsigned char)sso.cap[7];
        break;
    case DEVICE_HARDWARE:
        *pvoices = (unsigned char)sso.cap[8];
        break;
    default:
        return RESULT_ERR_INVOPT;
    }
    return RESULT_OK;
}
#endif
