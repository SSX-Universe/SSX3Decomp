#include "common.h"
#include "sndsysopts.h"

INCLUDE_ASM("_UnknownLib/func_003C5F70", func_003C5F70);
#ifdef SKIP_ASM
// Gives the sound heap threshold of the sound options as a fraction (the stored percentage / 100) in *out;
// -5 if the first argument is nonzero.
extern "C" int func_003C5F70(int invalid, float* out)
{
    SNDSYSOPTS options;
    int result;
    *out = 0.0f;
    if (invalid != 0) {
        result = -5;
    } else {
        SNDSYS_getopts(&options);
        result = 0;
        *out = options.set.sndheapthreshold * 0.01f;
    }
    return result;
}
#endif
