#include "common.h"
#include "sndsysopts.h"

INCLUDE_ASM("_UnknownLib/func_003C5AF8", func_003C5AF8);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.iopmodulepath.
int func_003C5AF8(char* value) {
    struct SNDSYSOPTS options;

    SNDSYS_getopts(&options);
    options.set.iopmodulepath = value;
    SNDSYS_setopts(&options);
    return 0;
}
#endif
