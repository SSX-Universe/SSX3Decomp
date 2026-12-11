#include "common.h"
#include "sndsysopts.h"

INCLUDE_ASM("_UnknownLib/func_003C5B80", SNDSYS_setroutemaincpufxtoiop);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.routemaincpufxtoiopcpu.
int SNDSYS_setroutemaincpufxtoiop(int value) {
    struct SNDSYSOPTS options;

    SNDSYS_getopts(&options);
    options.set.routemaincpufxtoiopcpu = value;
    SNDSYS_setopts(&options);
    return 0;
}
#endif
