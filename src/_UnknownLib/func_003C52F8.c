#include "common.h"
#include "sndsysopts.h"

INCLUDE_ASM("_UnknownLib/func_003C52F8", func_003C52F8);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.maxbanks.
int func_003C52F8(int value) {
    struct SNDSYSOPTS options;

    SNDSYS_getopts(&options);
    options.set.maxbanks = value;
    SNDSYS_setopts(&options);
    return 0;
}
#endif
