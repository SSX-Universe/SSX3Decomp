#include "common.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002C2D30", func_002C2D30__FPCcii);
#ifdef SKIP_ASM
// A second copy of the allocator, for the "ISTR" function table (func_002C2E78).
void* func_002C2D30(const char* name, int size, int temporary)
{
    return new ("ISTR data", temporary ? 0x100 : 0, 0) char[size];
}
#endif
