#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5908", GetVoices__Q23Snd6SystemQ23Snd6DevicePi);
#ifdef SKIP_ASM
Snd::Result Snd::System::GetVoices(Device device, int* pvoices)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    switch (device) {
    case DEVICE_MAIN:
        *pvoices = sso.set.voicesmaincpu;
        break;
    case DEVICE_IOP:
        *pvoices = sso.set.voicesiopcpu;
        break;
    case DEVICE_HARDWARE:
        *pvoices = sso.set.voicesspu;
        break;
    default:
        return RESULT_ERR_INVOPT;
    }
    return RESULT_OK;
}
#endif
