#include "common.h"

INCLUDE_ASM("_Unknown/func_002C2E40", istrWideLength__FPCUs);
#ifdef SKIP_ASM
// The length of a 16-bit string.
int istrWideLength(const unsigned short* string)
{
    int length = 0;
    while (*string++) {
        length++;
    }
    return length;
}
#endif
