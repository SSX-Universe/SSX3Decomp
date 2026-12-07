#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5468", func_003C5468);
#ifdef SKIP_ASM
#include "sndsysopts.h"

int func_003C5468(float* rate)
{
    struct SNDSYSOPTS options;
    float period;
    SNDSYS_getopts(&options);
    period = options.set.updateperiod;
    *rate = period;
    if (period >= 0.0f) {
        *rate = 1000.0f / period;
    }
    return 0;
}
#endif
