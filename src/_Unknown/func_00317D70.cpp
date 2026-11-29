#include "common.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_00317D70", __nw__FUiPCcii);
#ifdef SKIP_ASM
void* operator new(unsigned int size, const char* name, int flags, int align)
{
    // Bits 24-27 of the flags give an alignment of 4 << n. With 0 there, it's 128 for flag 0x400 and
    // otherwise 16 (8 for blocks under 16 bytes). Written without branches, as retail computes it.
    int alignLog = (flags & 0x0F000000) >> 24;
    int mask = ((flags & 0x400) << 21) >> 31;
    int alignment = mask & 0x80;
    alignment |= (mask + 1) << ((static_cast<int>(size - 0x10) >> 31) + 4);
    mask = (alignLog - 1) >> 31;
    alignment &= mask;
    alignment |= (4 << alignLog) & ~mask;
    MUTEX_lock(&cMemMan::m_mutex);
    void* block = cMemMan::internalAlloc(size, alignment, flags, align);
    MUTEX_unlock(&cMemMan::m_mutex);
    return block;
}
#endif
