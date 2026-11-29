#include "common.h"
#include "bx/memman.h"
#include "util/gamelinkalloc.h"

INCLUDE_ASM("_Unknown/func_002C28C0", func_002C28C0__FPCcii);
#ifdef SKIP_ASM
// The allocator in func_002C2BD8's function table. The caller's name isn't used.
void* func_002C28C0(const char* name, int size, int temporary)
{
    return new ("GAMELINK data", temporary ? 0x100 : 0, 0) char[size];
}
#endif
