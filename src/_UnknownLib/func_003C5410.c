#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5410", func_003C5410);
#ifdef SKIP_ASM
#include "sndsysopts.h"

// A rate in Hz is stored as a period in milliseconds; a negative value is kept as it is.
int func_003C5410(float value)
{
    struct SNDSYSOPTS options;
    if (value >= 0.0f) {
        value = 1000.0f / value;
    }
    SNDSYS_getopts(&options);
    options.set.updateperiod = value;
    SNDSYS_setopts(&options);
    return 0;
}
#endif
