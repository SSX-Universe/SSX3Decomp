#include "common.h"
#include "bx/memman.h"
#include "bx/dlmall.h"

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

INCLUDE_ASM("bx/memman", cMemMan_internalResizeBlock);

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

