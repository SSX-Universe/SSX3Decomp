#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5660", CapOutputSampleRate__Q23Snd6SystemQ23Snd6DeviceiPi);
#ifdef SKIP_ASM
// The output rate that serves a wanted rate on the main CPU or the IOP.
Snd::Result Snd::System::CapOutputSampleRate(Device device, int requestedsamplerate, int* pclosestsamplerate)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    switch (device) {
    case DEVICE_MAIN:
        if (requestedsamplerate <= 24000) {
            *pclosestsamplerate = 24000;
        } else if (requestedsamplerate <= 36000) {
            *pclosestsamplerate = 36000;
        } else {
            *pclosestsamplerate = 48000;
        }
        break;
    case DEVICE_IOP:
        if (requestedsamplerate <= 24000) {
            *pclosestsamplerate = 24000;
        } else if (requestedsamplerate <= 36000) {
            *pclosestsamplerate = 36000;
        } else {
            *pclosestsamplerate = 48000;
        }
        break;
    default:
        return RESULT_ERR_INVOPT;
    }
    return RESULT_OK;
}
#endif
