#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5F18", func_003C5F18);
#ifdef SKIP_ASM
#include "sndsysopts.h"

int func_003C5F18(int busy, float fraction)
{
    struct SNDSYSOPTS options;
    int result;
    if (busy) {
        result = -5;
    } else {
        SNDSYS_getopts(&options);
        options.set.sndheapthreshold = fraction * 100.0f;
        SNDSYS_setopts(&options);
        result = 0;
    }
    return result;
}
#endif
