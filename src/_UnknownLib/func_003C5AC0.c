#include "common.h"
#include "sndsysopts.h"

INCLUDE_ASM("_UnknownLib/func_003C5AC0", func_003C5AC0);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.loadiopmodules.
int func_003C5AC0(int value) {
    struct SNDSYSOPTS options;

    SNDSYS_getopts(&options);
    options.set.loadiopmodules = value;
    SNDSYS_setopts(&options);
    return 0;
}
#endif
