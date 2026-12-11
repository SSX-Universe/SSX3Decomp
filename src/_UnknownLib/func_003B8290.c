#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B8290", SNDI_fxbusflags);
#ifdef SKIP_ASM
int SNDI_fxbusflags(unsigned long flags)
{
    int result = (flags & 0x40) ? 8 : 0;
    if (flags & 0x10) {
        result |= 4;
    }
    if (flags & 0x20) {
        result |= 0x100;
    }
    return result;
}
#endif
