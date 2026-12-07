#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5710", func_003C5710);
#ifdef SKIP_ASM
#include "sndsysopts.h"

// Sets the output rate of the SPU (0) or IOP CPU (1) voices.
int func_003C5710(int kind, int rate)
{
    struct SNDSYSOPTS options;
    SNDSYS_getopts(&options);
    if (rate > 0xFFFF) {
        rate = 0xFFFF;
    }
    options.set.outputrate = (unsigned char)rate;
    switch (kind) {
    case 0:
        options.set.outputrate = rate;
        break;
    case 1:
        options.set.outputrateiopcpu = rate;
        break;
    default:
        return -5;
    }
    SNDSYS_setopts(&options);
    return 0;
}
#endif
