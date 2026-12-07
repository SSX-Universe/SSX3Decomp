#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5660", func_003C5660);
#ifdef SKIP_ASM
#include "sndsysopts.h"

// The output rate that serves a wanted rate on the SPU (0) or IOP CPU (1).
int func_003C5660(int kind, int rate, int* output)
{
    struct SNDSYSOPTS options;
    SNDSYS_getopts(&options);
    switch (kind) {
    case 0:
        if (rate <= 24000) {
            *output = 24000;
        } else if (rate <= 36000) {
            *output = 36000;
        } else {
            *output = 48000;
        }
        break;
    case 1:
        if (rate <= 24000) {
            *output = 24000;
        } else if (rate <= 36000) {
            *output = 36000;
        } else {
            *output = 48000;
        }
        break;
    default:
        return -5;
    }
    return 0;
}
#endif
