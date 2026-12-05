#include "common.h"
#include "realmem.h"
#include "bx/memman.h"
#include "bx/meminfoman.h"

INCLUDE_ASM("mem/memalloc", MEM_allocaligna__FPCciiiib);
#ifdef SKIP_ASM
void* MEM_allocaligna(const char* name, int size, int align, int offset, int flags, bool unknown)
{
    // The alignment goes in the top byte of the flags as log2(align) - 2.
    int alignLog = memlog2(align) - 2 < 0 ? 0 : memlog2(align) - 2;
    return operator new[](size, name, flags | (alignLog << 24) | 0x10000000, offset);
}
#endif

INCLUDE_ASM("mem/memalloc", func_00252A10);

INCLUDE_ASM("mem/memalloc", MEM_allocalign);
#ifdef SKIP_ASM
void* MEM_allocalign(const char* name, int size, int align, int offset, int flags)
{
    return MEM_allocaligna(name, size, align, offset, flags, true);
}
#endif

INCLUDE_ASM("mem/memalloc", func_00252F80);

INCLUDE_ASM("mem/memalloc", MEM_alloc);
#ifdef SKIP_ASM
void* MEM_alloc(const char* name, int size, int flags)
{
    return MEM_allocaligna(name, size, 0x80, 0, flags, true);
}
#endif
