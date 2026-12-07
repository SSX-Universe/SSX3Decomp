#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C54C0", func_003C54C0);
#ifdef SKIP_ASM
#include "sndsysopts.h"

int func_003C54C0(int kind, int* supported)
{
    struct SNDSYSOPTS options;
    *supported = 0;
    SNDSYS_getopts(&options);
    switch (kind) {
    case 1:
        if ((unsigned char)options.cap[5] >= 2) {
            *supported = 1;
        }
        break;
    case 0:
    case 4:
    case 5:
    case 8:
        *supported = 1;
        break;
    }
    return 0;
}
#endif
