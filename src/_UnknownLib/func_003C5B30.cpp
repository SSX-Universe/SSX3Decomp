#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5B30", SetDtsQuality__Q23Snd6Systemf);
#ifdef SKIP_ASM
// Sets the DTS quality (a fraction, 0 to 1, stored as a percentage) in the sound options.
Snd::Result Snd::System::SetDtsQuality(float quality)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.dtsquality = (int)(quality * 100.0f);
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif
