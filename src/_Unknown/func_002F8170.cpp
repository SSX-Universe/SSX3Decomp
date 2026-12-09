#include "common.h"

INCLUDE_ASM("_Unknown/func_002F8170", func_002F8170);
#ifdef SKIP_ASM
// Tests a bit of a 64-bit mask.
extern "C" int func_002F8170(unsigned long* flags, int bit)
{
    unsigned long mask = 1;
    mask <<= bit;
    return (*flags & mask) != 0;
}
#endif
