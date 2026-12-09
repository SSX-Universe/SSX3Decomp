#include "common.h"

INCLUDE_ASM("_Unknown/func_003A65E8", func_003A65E8);
#ifdef SKIP_ASM
// Sets bit 2, clears the bits outside 0x87 and returns the pointer.
extern "C" unsigned char* func_003A65E8(unsigned char* p)
{
    *p = (*p | 4) & 0x87;
    return p;
}
#endif
