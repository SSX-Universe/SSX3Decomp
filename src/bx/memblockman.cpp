#include "common.h"
#include "bx/memblockman.h"
#include "bx/memman.h"

INCLUDE_ASM("bx/memblockman", initialize__12cMemBlockMan);

INCLUDE_ASM("bx/memblockman", alloc__12cMemBlockManUiUi);
#ifdef SKIP_ASM
// Allocates from the smallest pool that holds size (and align) bytes, or from the heap.
void* cMemBlockMan::alloc(unsigned int size, unsigned int align)
{
    size = size > align ? size : align;
    if (m_initialized) {
        size += (4 - size % 4) % 4;
        if (size <= 8) {
            return m_container8->alloc(align);
        }
        if (size <= 16) {
            return m_container16->alloc(align);
        }
        if (size <= 32) {
            return m_container32->alloc(align);
        }
        if (size <= 64) {
            return m_container64->alloc(align);
        }
        if (size <= 128) {
            return m_container128->alloc(align);
        }
        if (size <= 256) {
            return m_container256->alloc(align);
        }
        if (size <= 512) {
            return m_container512->alloc(align);
        }
    } else {
        size = 513;
    }
    return cMemMan::internalAlloc(size, align > 7 ? align : 8, 0, 0);
}
#endif

INCLUDE_ASM("bx/memblockman", free__12cMemBlockManPv);

INCLUDE_ASM("bx/memblockman", isMemBlock__12cMemBlockManPCv);
#ifdef SKIP_ASM
bool cMemBlockMan::isMemBlock(const void* p)
{
    if (m_container8->isIn(p)) {
        return true;
    }
    if (m_container16->isIn(p)) {
        return true;
    }
    if (m_container32->isIn(p)) {
        return true;
    }
    if (m_container64->isIn(p)) {
        return true;
    }
    if (m_container128->isIn(p)) {
        return true;
    }
    if (m_container256->isIn(p)) {
        return true;
    }
    return m_container512->isIn(p);
}
#endif

INCLUDE_ASM("bx/memblockman", blockSize__12cMemBlockManPCv);
#ifdef SKIP_ASM
unsigned int cMemBlockMan::blockSize(const void* p)
{
    if (m_container8->isIn(p)) {
        return 8;
    }
    if (m_container16->isIn(p)) {
        return 16;
    }
    if (m_container32->isIn(p)) {
        return 32;
    }
    if (m_container64->isIn(p)) {
        return 64;
    }
    if (m_container128->isIn(p)) {
        return 128;
    }
    if (m_container256->isIn(p)) {
        return 256;
    }
    if (m_container512->isIn(p)) {
        return 512;
    }
    return 0;
}
#endif

INCLUDE_ASM("bx/memblockman", validate__12cMemBlockMan);

INCLUDE_RODATA("bx/memblockman", D_0048DA18);

INCLUDE_RODATA("bx/memblockman", D_0048DA28);

INCLUDE_RODATA("bx/memblockman", D_0048DA38);

INCLUDE_RODATA("bx/memblockman", D_0048DA48);

INCLUDE_RODATA("bx/memblockman", D_0048DA58);

INCLUDE_RODATA("bx/memblockman", D_0048DA68);

INCLUDE_RODATA("bx/memblockman", D_0048DA78);

