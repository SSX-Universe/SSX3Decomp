#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5788", GetOutputSampleRate__Q23Snd6SystemQ23Snd6DevicePi);
#ifdef SKIP_ASM
Snd::Result Snd::System::GetOutputSampleRate(Device device, int* psamplerate)
{
    SNDSYSOPTS sso;
    *psamplerate = 0;
    SNDSYS_getopts(&sso);
    switch (device) {
    case DEVICE_MAIN:
        *psamplerate = sso.set.outputrate;
        break;
    case DEVICE_IOP:
        *psamplerate = sso.set.outputrateiopcpu;
        break;
    default:
        return RESULT_ERR_INVOPT;
    }
    return RESULT_OK;
}
#endif
