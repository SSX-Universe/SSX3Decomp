#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5908", func_003C5908);
#ifdef SKIP_ASM
#include "sndsysopts.h"

// The voice count of the main CPU (0), IOP CPU (1) or SPU (2).
int func_003C5908(int kind, int* voices)
{
    struct SNDSYSOPTS options;
    SNDSYS_getopts(&options);
    switch (kind) {
    case 0:
        *voices = options.set.voicesmaincpu;
        break;
    case 1:
        *voices = options.set.voicesiopcpu;
        break;
    case 2:
        *voices = options.set.voicesspu;
        break;
    default:
        return -5;
    }
    return 0;
}
#endif
