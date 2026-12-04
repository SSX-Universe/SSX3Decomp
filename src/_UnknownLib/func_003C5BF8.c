#include "common.h"
#include "sndsysopts.h"

INCLUDE_ASM("_UnknownLib/func_003C5BF8", func_003C5BF8);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.unkC8.
int func_003C5BF8(int value) {
    struct SNDSYSOPTS options;

    SNDSYS_getopts(&options);
    options.unkC8 = value;
    SNDSYS_setopts(&options);
    return 0;
}
#endif
