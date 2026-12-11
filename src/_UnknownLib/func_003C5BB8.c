#include "common.h"
#include "sndsysopts.h"

INCLUDE_ASM("_UnknownLib/func_003C5BB8", SNDSYS_setroutespufxtoiop);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.routespufxtoiopcpu.
int SNDSYS_setroutespufxtoiop(int value) {
    struct SNDSYSOPTS options;

    SNDSYS_getopts(&options);
    options.set.routespufxtoiopcpu = value;
    SNDSYS_setopts(&options);
    return 0;
}
#endif
