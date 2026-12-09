#include "common.h"
#include "sndsysopts.h"

INCLUDE_ASM("_UnknownLib/func_003C5B30", func_003C5B30);
#ifdef SKIP_ASM
// Sets the DTS quality (a fraction, 0 to 1, stored as a percentage) in the sound options.
extern "C" int func_003C5B30(float quality)
{
    SNDSYSOPTS options;
    SNDSYS_getopts(&options);
    options.set.dtsquality = (int)(quality * 100.0f);
    SNDSYS_setopts(&options);
    return 0;
}
#endif
