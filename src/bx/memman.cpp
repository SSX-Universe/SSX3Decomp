#include "common.h"
#include "bx/memman.h"
#include "bx/dynamicmem.h"
#include "realmem.h"
#include <string.h>

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3EB0[] = "dev9";
#endif
int cMemMan::m_initialized = 0;
void* cMemMan::m_heap = 0;
unsigned int cMemMan::m_heapSize = 0;

INCLUDE_ASM("bx/memman", totalUnused__7cMemMan);
#ifdef SKIP_ASM
unsigned int cMemMan::totalUnused()
{
    MUTEX_lock(&m_mutex);
    struct mallinfo info = TheDynamicMemMan.dlmallinfo();
    unsigned int unused = m_heapSize - info.uordblks;
    MUTEX_unlock(&m_mutex);
    return unused;
}
#endif

INCLUDE_ASM("bx/memman", initialize__7cMemManPvUi);
#ifdef SKIP_ASM
void cMemMan::initialize(void* heap, unsigned int size)
{
    MUTEX_create(&m_mutex);
    m_heap = heap;
    m_heapSize = size;
    TheDynamicMemMan.init(heap, size);
    m_initialized = 1;
    cMemBlockMan::initialize();
}
#endif

INCLUDE_ASM("bx/memman", internalAlloc__7cMemManUiUiUiUi);
#ifdef SKIP_ASM
// Small blocks without a header come from the block allocator, everything else from the dynamic heap with at
// least 16-byte alignment. The top bit of flags clears the memory.
void* cMemMan::internalAlloc(unsigned int size, unsigned int align, unsigned int flags, unsigned int headerSize)
{
    void* ptr;
    if (headerSize == 0 && size != 0 && size <= 0x200) {
        ptr = cMemBlockMan::alloc(size, align);
    } else {
        if (align < 16) {
            align = 16;
        }
        if (headerSize != 0) {
            ptr = TheDynamicMemMan.allocAlignHdr(align, size, headerSize);
        } else {
            ptr = TheDynamicMemMan.allocAlign(align, size);
        }
    }
    if (ptr && (flags & 0x80000000)) {
        MEM_clear(ptr, size);
    }
    return ptr;
}
#endif

INCLUDE_ASM("bx/memman", internalFree__7cMemManPv);
#ifdef SKIP_ASM
// Frees a block-pool allocation or a dynamic heap allocation; null is ignored.
void cMemMan::internalFree(void* ptr)
{
    if (ptr != 0) {
        if (cMemBlockMan::isMemBlock(ptr)) {
            cMemBlockMan::free(ptr);
        } else {
            TheDynamicMemMan.free(ptr);
        }
    }
}
#endif

INCLUDE_ASM("bx/memman", internalBlockSize__7cMemManPCv);
#ifdef SKIP_ASM
unsigned int cMemMan::internalBlockSize(const void* ptr)
{
    unsigned int size = cMemBlockMan::blockSize(ptr);
    if (size == 0) {
        size = TheDynamicMemMan.dlmalloc_usable_size((void*)ptr);
    }
    return size;
}
#endif

INCLUDE_ASM("bx/memman", resizeBlock__FPvUi);
#ifdef SKIP_ASM
// Allocates a new block, copies what fits and frees the old one.
void* resizeBlock(void* ptr, unsigned int size)
{
    void* newPtr = new ("resizeBlock", 0x100, 0) char[size];
    memcpy(newPtr, ptr, size < cMemMan::blockSize(ptr) ? size : cMemMan::blockSize(ptr));
    cMemMan::free(ptr);
    return newPtr;
}
#endif

INCLUDE_ASM("bx/memman", validate__7cMemMan);
#ifdef SKIP_ASM
void cMemMan::validate()
{
    MUTEX_lock(&m_mutex);
    cMemBlockMan::validate();
    MUTEX_unlock(&m_mutex);
}
#endif

INCLUDE_RODATA("bx/memman", D_0048DA08);

INCLUDE_ASM("bx/memman", func_00319D08__Fv);
#ifdef SKIP_ASM
void func_00319D08() {}
#endif

INCLUDE_ASM("bx/memman", func_00319D10__Fv);
#ifdef SKIP_ASM
void func_00319D10() {}
#endif

INCLUDE_ASM("bx/memman", betweenModules__Fii);
#ifdef SKIP_ASM
// A PS2-only stub that cAppMan::mainLoop calls with (1, 1) between modules (no PSP counterpart; unnamed).
int betweenModules(int, int)
{
    return 0;
}
#endif
