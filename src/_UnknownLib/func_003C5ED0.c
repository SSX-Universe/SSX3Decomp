#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5ED0", func_003C5ED0);
#ifdef SKIP_ASM
#include "sndsysopts.h"

int func_003C5ED0(void* value1, int value2)
{
    struct SNDSYSOPTS options;
    SNDSYS_getopts(&options);
    options.set.fastramaddr = value1;
    options.set.fastramsize = value2;
    SNDSYS_setopts(&options);
    return 0;
}
#endif
