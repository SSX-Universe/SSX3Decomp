#include "common.h"
#include "bx/memblockman.h"

INCLUDE_ASM("bx/memblockman", initialize__12cMemBlockMan);

INCLUDE_ASM("bx/memblockman", alloc__12cMemBlockManUiUi);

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

