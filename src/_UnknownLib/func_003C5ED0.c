#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5ED0", SNDSYS_setfastram);
#ifdef SKIP_ASM
#include "sndsysopts.h"

int SNDSYS_setfastram(void* value1, int value2)
{
    struct SNDSYSOPTS options;
    SNDSYS_getopts(&options);
    options.set.fastramaddr = value1;
    options.set.fastramsize = value2;
    SNDSYS_setopts(&options);
    return 0;
}
#endif
