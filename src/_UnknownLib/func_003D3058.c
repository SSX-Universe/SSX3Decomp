#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D3058", PATH_streammemsize);
#ifdef SKIP_ASM
int PATHI_memsize__Fii();

// A buffer size for count entries, rounded to 16 bytes with 16 to spare.
int PATH_streammemsize(int count, int unknown)
{
    int size = PATHI_memsize__Fii() + 0x110;
    size += count * 16;
    return size / 16 * 16 + 16;
}
#endif
