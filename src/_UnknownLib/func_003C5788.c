#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5788", func_003C5788);
#ifdef SKIP_ASM
#include "sndsysopts.h"

// The output rate of the SPU (0) or IOP CPU (1) voices.
int func_003C5788(int kind, int* rate)
{
    struct SNDSYSOPTS options;
    *rate = 0;
    SNDSYS_getopts(&options);
    switch (kind) {
    case 0:
        *rate = options.set.outputrate;
        break;
    case 1:
        *rate = options.set.outputrateiopcpu;
        break;
    default:
        return -5;
    }
    return 0;
}
#endif
