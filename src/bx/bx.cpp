#include "common.h"
#include "bx/memman.h"
#include "bx/bx.h"
#include "filesys.h"
#include "bx/bxutil.h"

INCLUDE_ASM("bx/bx", bxSetOutputChannels__FUi);
#ifdef SKIP_ASM

void bxSetOutputChannels(unsigned int mask)
{
    OutputChannelMask = mask;
}
#endif

INCLUDE_ASM("bx/bx", bxGetOutputChannels__Fv);
#ifdef SKIP_ASM
unsigned int bxGetOutputChannels()
{
    return OutputChannelMask;
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
unsigned int OutputChannelMask = 1;
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int newmbdefault = 0;
#endif

INCLUDE_ASM("bx/bx", __builtin_new);
#ifdef SKIP_ASM
void* operator new(unsigned int size)
{
    return operator new(size, "default", newmbdefault, 0);
}
#endif

INCLUDE_ASM("bx/bx", __builtin_vec_new);
#ifdef SKIP_ASM
void* operator new[](unsigned int size)
{
    return operator new(size, D_004A3E88, newmbdefault, 0);
}
#endif

INCLUDE_ASM("bx/bx", __nw__FUiPCcii);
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

INCLUDE_ASM("bx/bx", __vn__FUiPCcii);
#ifdef SKIP_ASM
void* operator new[](unsigned int size, const char* name, int flags, int align)
{
    return operator new(size, name, flags, align);
}
#endif

INCLUDE_ASM("bx/bx", __builtin_delete);
#ifdef SKIP_ASM
void operator delete(void* ptr)
{
    cMemMan::free(ptr);
}
#endif

INCLUDE_ASM("bx/bx", __builtin_vec_delete);
#ifdef SKIP_ASM
void operator delete[](void* ptr)
{
    cMemMan::free(ptr);
}
#endif

INCLUDE_ASM("bx/bx", syncMemMan__Fv);
#ifdef SKIP_ASM
// Unnamed: takes and releases the memory manager's mutex (waits for any allocation in progress).
void syncMemMan()
{
    MUTEX_lock(&cMemMan::m_mutex);
    MUTEX_unlock(&cMemMan::m_mutex);
}
#endif

INCLUDE_ASM("bx/bx", checkHeap__Fv);
#ifdef SKIP_ASM
// Unnamed: checks the memory manager's heap (no caller found; see docs/unnamed_symbols.md).
void checkHeap()
{
    cMemMan::validate();
}
#endif

INCLUDE_ASM("bx/bx", BXFILE_exists);
#ifdef SKIP_ASM
int BXFILE_exists(const char* filename)
{
    tFileInfo info;
    return FILESYS_bypassqueuefileinfo(filename, 1, &info) == 1;
}
#endif

INCLUDE_ASM("bx/bx", BXFILE_sizez__FPCc);
#ifdef SKIP_ASM
int BXFILE_sizez(const char* filename)
{
    tFileInfo info;
    info.Size = 0;
    bool notFound = FILESYS_bypassqueuefileinfo(filename, 1, &info) != 1;
    if (notFound) {
        return 0;
    }
    return info.Size;
}
#endif

INCLUDE_ASM("bx/bx", BXFILE_size);
#ifdef SKIP_ASM
int BXFILE_size(const char* filename)
{
    tFileInfo info;
    info.Size = 0;
    FILESYS_bypassqueuefileinfo(filename, 1, &info);
    return info.Size;
}
#endif

INCLUDE_ASM("bx/bx", func_00317FC0__Fv);
#ifdef SKIP_ASM
void func_00317FC0() {}
#endif

INCLUDE_ASM("bx/bx", func_00317FC8__Fv);
#ifdef SKIP_ASM
void func_00317FC0();

void func_00317FC8()
{
    func_00317FC0();
}
#endif
