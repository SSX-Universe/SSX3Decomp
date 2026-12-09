#include "common.h"

INCLUDE_ASM("_Unknown/func_003A6600", func_003A6600);
#ifdef SKIP_ASM
// Clears the flag bits outside 0xC6 and returns the pointer.
extern "C" unsigned char* func_003A6600(unsigned char* p)
{
    *p &= 0xC6;
    return p;
}
#endif
