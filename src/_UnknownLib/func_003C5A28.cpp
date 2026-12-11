#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C5A28", SNDPLATFORM_getresamplequality__FiPf);
#ifdef SKIP_ASM
// Gets one of the two resample qualities from the system options as a fraction: which = 0 the main CPU's, 1 the
// IOP's; anything else is an error (-5).
int SNDPLATFORM_getresamplequality(int which, float* out)
{
    SNDSYSOPTS options;
    SNDSYS_getopts(&options);
    switch (which) {
    case 0:
        *out = options.set.resamplequality * 0.01f;
        break;
    case 1:
        *out = options.set.iopcpuresamplequality * 0.01f;
        break;
    default:
        return -5;
    }
    return 0;
}
#endif
