#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C57F0", func_003C57F0);
#ifdef SKIP_ASM
#include "sndsysopts.h"

// One of the capability bytes at 6, 7 and 8, by the same kinds as func_003C5880.
int func_003C57F0(int kind, int* output)
{
    struct SNDSYSOPTS options;
    *output = 0;
    SNDSYS_getopts(&options);
    switch (kind) {
    case 0:
        *output = (unsigned char)options.cap[6];
        break;
    case 1:
        *output = (unsigned char)options.cap[7];
        break;
    case 2:
        *output = (unsigned char)options.cap[8];
        break;
    default:
        return -5;
    }
    return 0;
}
#endif
