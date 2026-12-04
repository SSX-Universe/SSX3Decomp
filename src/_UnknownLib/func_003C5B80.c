#include "common.h"
#include "sndsysopts.h"

INCLUDE_ASM("_UnknownLib/func_003C5B80", func_003C5B80);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.routemaincpufxtoiopcpu.
int func_003C5B80(int value) {
    struct SNDSYSOPTS options;

    SNDSYS_getopts(&options);
    options.routemaincpufxtoiopcpu = value;
    SNDSYS_setopts(&options);
    return 0;
}
#endif
