#include "common.h"
#include "sndsysopts.h"

INCLUDE_ASM("_UnknownLib/func_003C5330", func_003C5330);
#ifdef SKIP_ASM
// Reads SNDSYSOPTS.maxbanks.
int func_003C5330(int* maxbanks) {
    struct SNDSYSOPTS options;

    SNDSYS_getopts(&options);
    *maxbanks = options.set.maxbanks;
    return 0;
}
#endif
