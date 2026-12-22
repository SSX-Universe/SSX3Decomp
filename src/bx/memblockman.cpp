#include "common.h"
#include "bx/memblockman.h"
#include "bx/memman.h"

#ifdef SKIP_ASM
// The pools (gp-addressed commons; the asm build reaches them by address).
TMemContainer<TMemBlock<8>, 256>* cMemBlockMan::m_container8;
TMemContainer<TMemBlock<16>, 512>* cMemBlockMan::m_container16;
TMemContainer<TMemBlock<32>, 768>* cMemBlockMan::m_container32;
TMemContainer<TMemBlock<64>, 3200>* cMemBlockMan::m_container64;
TMemContainer<TMemBlock<128>, 1200>* cMemBlockMan::m_container128;
TMemContainer<TMemBlock<256>, 512>* cMemBlockMan::m_container256;
TMemContainer<TMemBlock<512>, 256>* cMemBlockMan::m_container512;
#endif

INCLUDE_ASM("bx/memblockman", initialize__12cMemBlockMan);
#ifdef SKIP_ASM
void cMemBlockMan::initialize()
{
    m_container8 = new ("m_container8", 0x1000000, 0) TMemContainer<TMemBlock<8>, 256>;
    m_container16 = new ("m_container16", 0x2000000, 0) TMemContainer<TMemBlock<16>, 512>;
    m_container32 = new ("m_container32", 0x3000000, 0) TMemContainer<TMemBlock<32>, 768>;
    m_container64 = new ("m_container64", 0x4000000, 0) TMemContainer<TMemBlock<64>, 3200>;
    m_container128 = new ("m_container128", 0x5000000, 0) TMemContainer<TMemBlock<128>, 1200>;
    m_container256 = new ("m_container256", 0x6000000, 0) TMemContainer<TMemBlock<256>, 512>;
    m_container512 = new ("m_container512", 0x7000000, 0) TMemContainer<TMemBlock<512>, 256>;
    m_initialized = true;
}
#endif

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
#ifdef SKIP_ASM
// Returns a block to the pool that holds it; pointers outside every pool are ignored.
void cMemBlockMan::free(void* ptr)
{
    if (m_container8->isIn(ptr)) {
        m_container8->free(ptr);
    } else if (m_container16->isIn(ptr)) {
        m_container16->free(ptr);
    } else if (m_container32->isIn(ptr)) {
        m_container32->free(ptr);
    } else if (m_container64->isIn(ptr)) {
        m_container64->free(ptr);
    } else if (m_container128->isIn(ptr)) {
        m_container128->free(ptr);
    } else if (m_container256->isIn(ptr)) {
        m_container256->free(ptr);
    } else if (m_container512->isIn(ptr)) {
        m_container512->free(ptr);
    }
}
#endif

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
#ifdef SKIP_ASM
void cMemBlockMan::validate()
{
    if (m_initialized) {
        m_container8->validate();
        m_container16->validate();
        m_container32->validate();
        m_container64->validate();
        m_container128->validate();
        m_container256->validate();
        m_container512->validate();
    }
}
#endif

INCLUDE_RODATA("bx/memblockman", D_0048DA18);

INCLUDE_RODATA("bx/memblockman", D_0048DA28);

INCLUDE_RODATA("bx/memblockman", D_0048DA38);

INCLUDE_RODATA("bx/memblockman", D_0048DA48);

INCLUDE_RODATA("bx/memblockman", D_0048DA58);

INCLUDE_RODATA("bx/memblockman", D_0048DA68);

INCLUDE_RODATA("bx/memblockman", D_0048DA78);

INCLUDE_ASM("bx/memblockman", func_0031A258__Fv);
#ifdef SKIP_ASM
// Returns 0 (a stubbed function).
int func_0031A258(void)
{
    return 0;
}
#endif

INCLUDE_ASM("bx/memblockman", func_0031A260__Fv);
#ifdef SKIP_ASM
void func_0031A260() {}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
bool cMemBlockMan::m_initialized = false;
#endif
