#include "common.h"
#include "sndsysopts.h"

INCLUDE_ASM("_UnknownLib/func_003C5BF8", func_003C5BF8);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.vec.abortmsg.
int func_003C5BF8(void* value) {
    struct SNDSYSOPTS options;

    SNDSYS_getopts(&options);
    options.vec.abortmsg = value;
    SNDSYS_setopts(&options);
    return 0;
}
#endif
