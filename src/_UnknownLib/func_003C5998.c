#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5998", func_003C5998);
#ifdef SKIP_ASM
#include "sndsysopts.h"

// Sets the resample quality of the main CPU (0) or IOP CPU (1), given from 0 to 1.
int func_003C5998(int kind, float quality)
{
    struct SNDSYSOPTS options;
    SNDSYS_getopts(&options);
    switch (kind) {
    case 0:
        options.set.resamplequality = quality * 100.0f;
        break;
    case 1:
        options.set.iopcpuresamplequality = quality * 100.0f;
        break;
    default:
        return -5;
    }
    SNDSYS_setopts(&options);
    return 0;
}
#endif
