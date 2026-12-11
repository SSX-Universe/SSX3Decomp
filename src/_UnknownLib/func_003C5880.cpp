#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5880", SetVoices__Q23Snd6SystemQ23Snd6Devicei);
#ifdef SKIP_ASM
Snd::Result Snd::System::SetVoices(Device device, int voices)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    switch (device) {
    case DEVICE_MAIN:
        sso.set.voicesmaincpu = voices;
        break;
    case DEVICE_IOP:
        sso.set.voicesiopcpu = voices;
        break;
    case DEVICE_HARDWARE:
        sso.set.voicesspu = voices;
        break;
    default:
        return RESULT_ERR_INVOPT;
    }
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif
