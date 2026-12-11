#include "common.h"
#include "sndsysopts.h"

INCLUDE_ASM("_UnknownLib/func_003C5AC0", SNDSYS_setloadiopmodules);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.loadiopmodules.
int SNDSYS_setloadiopmodules(int value) {
    struct SNDSYSOPTS options;

    SNDSYS_getopts(&options);
    options.set.loadiopmodules = value;
    SNDSYS_setopts(&options);
    return 0;
}
#endif
