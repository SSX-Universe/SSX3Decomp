#include "common.h"
#include "sndsysopts.h"

INCLUDE_ASM("_UnknownLib/func_003C5B30", SNDSYS_setdtsquality);
#ifdef SKIP_ASM
// Sets the DTS quality (a fraction, 0 to 1, stored as a percentage) in the sound options.
extern "C" int SNDSYS_setdtsquality(float quality)
{
    SNDSYSOPTS options;
    SNDSYS_getopts(&options);
    options.set.dtsquality = (int)(quality * 100.0f);
    SNDSYS_setopts(&options);
    return 0;
}
#endif
