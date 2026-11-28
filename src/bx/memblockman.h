#ifndef BX_MEMBLOCKMAN_H
#define BX_MEMBLOCKMAN_H

#include "common.h"

// One fixed-size block (PSP template; its alignment argument isn't needed yet).
template <unsigned int Size>
struct TMemBlock {
    char mData[Size];
};

// A pool of equal blocks (PSP template names). Only the blocks, at offset 0, are declared.
template <class TBlock, unsigned int Count>
class TMemContainer {
public:
    TMemContainer(); // out of line, one copy per pool
    void* alloc(unsigned int align);
    void free(void* p);
    bool isIn(const void* p) const
    {
        return static_cast<unsigned int>(static_cast<const char*>(p) - mBlocks[0].mData) < sizeof(mBlocks);
    }

    TBlock mBlocks[Count];
    TBlock* m_freeList; // the next free block; each free block starts with a pointer to the one after it
};

// The small-block allocator that sits underneath cMemMan: one pool per block size (all static, as in the PSP build; the PS2 has no
// 1024-byte pool and its block counts differ).
class cMemBlockMan {
public:
    static void initialize();
    static void* alloc(unsigned int size, unsigned int align);
    static void free(void* ptr);
    static void validate();
    static bool isMemBlock(const void* p);
    static unsigned int blockSize(const void* p); // 0 when no pool holds p

    static bool m_initialized;
    static TMemContainer<TMemBlock<8>, 256>* m_container8;
    static TMemContainer<TMemBlock<16>, 512>* m_container16;
    static TMemContainer<TMemBlock<32>, 768>* m_container32;
    static TMemContainer<TMemBlock<64>, 3200>* m_container64;
    static TMemContainer<TMemBlock<128>, 1200>* m_container128;
    static TMemContainer<TMemBlock<256>, 512>* m_container256;
    static TMemContainer<TMemBlock<512>, 256>* m_container512;
};

template <class TBlock, unsigned int Count>
TMemContainer<TBlock, Count>::TMemContainer()
{
    m_freeList = mBlocks;
    for (unsigned int i = 0; i < Count - 1; i++) {
        *reinterpret_cast<TBlock**>(&mBlocks[i]) = &mBlocks[i + 1];
    }
    *reinterpret_cast<TBlock**>(&mBlocks[Count - 1]) = 0;
}

// Takes the first free block; when the pool is full, asks cMemBlockMan for a block 4 bytes bigger.
template <class TBlock, unsigned int Count>
void* TMemContainer<TBlock, Count>::alloc(unsigned int align)
{
    TBlock* block = m_freeList;
    if (block == 0) {
        return cMemBlockMan::alloc(sizeof(TBlock) + 4, align);
    }
    m_freeList = *reinterpret_cast<TBlock**>(block);
    return block;
}

template <class TBlock, unsigned int Count>
void TMemContainer<TBlock, Count>::free(void* p)
{
    *reinterpret_cast<TBlock**>(p) = m_freeList;
    m_freeList = static_cast<TBlock*>(p);
}

#endif /* BX_MEMBLOCKMAN_H */
