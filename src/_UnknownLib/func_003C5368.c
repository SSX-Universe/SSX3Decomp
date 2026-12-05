#include "common.h"
#include "sndsysopts.h"

INCLUDE_ASM("_UnknownLib/func_003C5368", func_003C5368);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.maxstreams.
int func_003C5368(int value) {
    struct SNDSYSOPTS options;

    SNDSYS_getopts(&options);
    options.set.maxstreams = value;
    SNDSYS_setopts(&options);
    return 0;
}
#endif
