#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C5A28", func_003C5A28);
#ifdef SKIP_ASM
// Gets one of the two resample qualities from the system options as a fraction: which = 0 the main CPU's, 1 the
// IOP's; anything else is an error (-5).
extern "C" int func_003C5A28(int which, float* out)
{
    SNDSYSOPTS options;
    int quality;
    SNDSYS_getopts(&options);
    switch (which) {
    case 0:
        quality = options.set.resamplequality;
        break;
    case 1:
        quality = options.set.iopcpuresamplequality;
        break;
    default:
        return -5;
    }
    *out = (float)quality * 0.00999999978f;
    return 0;
}
#endif
