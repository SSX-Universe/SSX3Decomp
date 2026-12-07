#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5880", func_003C5880);
#ifdef SKIP_ASM
#include "sndsysopts.h"

// Sets the voice count of the main CPU (0), IOP CPU (1) or SPU (2).
int func_003C5880(int kind, int voices)
{
    struct SNDSYSOPTS options;
    SNDSYS_getopts(&options);
    switch (kind) {
    case 0:
        options.set.voicesmaincpu = voices;
        break;
    case 1:
        options.set.voicesiopcpu = voices;
        break;
    case 2:
        options.set.voicesspu = voices;
        break;
    default:
        return -5;
    }
    SNDSYS_setopts(&options);
    return 0;
}
#endif
