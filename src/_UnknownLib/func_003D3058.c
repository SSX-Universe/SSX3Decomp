#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D3058", func_003D3058);
#ifdef SKIP_ASM
int func_002AE478__Fii();

// A buffer size for count entries, rounded to 16 bytes with 16 to spare.
int func_003D3058(int count, int unknown)
{
    int size = func_002AE478__Fii() + 0x110;
    size += count * 16;
    return size / 16 * 16 + 16;
}
#endif
