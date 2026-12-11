#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5710", SetOutputSampleRate__Q23Snd6SystemQ23Snd6Devicei);
#ifdef SKIP_ASM
Snd::Result Snd::System::SetOutputSampleRate(Device device, int samplerate)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    if (samplerate > 0xFFFF) {
        samplerate = 0xFFFF;
    }
    sso.set.outputrate = (unsigned char)samplerate;
    switch (device) {
    case DEVICE_MAIN:
        sso.set.outputrate = samplerate;
        break;
    case DEVICE_IOP:
        sso.set.outputrateiopcpu = samplerate;
        break;
    default:
        return RESULT_ERR_INVOPT;
    }
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif
