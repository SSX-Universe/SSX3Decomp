#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5FD0", func_003C5FD0);
#ifdef SKIP_ASM
#include "sndsysopts.h"

int func_003C5FD0(void* value1, void* value2)
{
    struct SNDSYSOPTS options;
    SNDSYS_getopts(&options);
    options.vec.profileenter = value1;
    options.vec.profileleave = value2;
    SNDSYS_setopts(&options);
    return 0;
}
#endif
