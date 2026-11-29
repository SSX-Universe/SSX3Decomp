#include "common.h"

INCLUDE_ASM("_Unknown/func_002C2E40", func_002C2E40__FPCUs);
#ifdef SKIP_ASM
// The length of a 16-bit string.
int func_002C2E40(const unsigned short* string)
{
    int length = 0;
    while (*string++) {
        length++;
    }
    return length;
}
#endif
