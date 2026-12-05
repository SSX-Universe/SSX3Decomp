#include "common.h"
#include "sndsysopts.h"

INCLUDE_ASM("_UnknownLib/func_003C53D8", func_003C53D8);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.randomseed.
int func_003C53D8(unsigned int value) {
    struct SNDSYSOPTS options;

    SNDSYS_getopts(&options);
    options.set.randomseed = value;
    SNDSYS_setopts(&options);
    return 0;
}
#endif
