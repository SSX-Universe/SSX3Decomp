#include "common.h"
#include "sndsysopts.h"

INCLUDE_ASM("_UnknownLib/func_003C5AF8", SNDSYS_setiopmodulepath);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.iopmodulepath.
int SNDSYS_setiopmodulepath(char* value) {
    struct SNDSYSOPTS options;

    SNDSYS_getopts(&options);
    options.set.iopmodulepath = value;
    SNDSYS_setopts(&options);
    return 0;
}
#endif
