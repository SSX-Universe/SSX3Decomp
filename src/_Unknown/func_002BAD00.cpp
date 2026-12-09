#include "common.h"

INCLUDE_ASM("_Unknown/func_002BAD00", func_002BAD00);
#ifdef SKIP_ASM
// Returns the address of the 0x14-byte element at +0x158.
extern "C" char* func_002BAD00(char* self, int index)
{
    return self + 0x158 + index * 0x14;
}
#endif
