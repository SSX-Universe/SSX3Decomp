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
    void validate(); // empty on the PS2 (out of line, one copy per pool)
    bool isIn(const void* p) const
    {
        return static_cast<unsigned int>(static_cast<const char*>(p) - mBlocks[0].mData) < sizeof(mBlocks);
    }

    TBlock mBlocks[Count];
    void* FreeList; // head of the free blocks, each pointing to the next
};

// Links every block into the free list.
template <class TBlock, unsigned int Count>
TMemContainer<TBlock, Count>::TMemContainer()
{
    FreeList = mBlocks;
    for (unsigned int i = 0; i < Count - 1; i++) {
        *reinterpret_cast<void**>(&mBlocks[i]) = &mBlocks[i + 1];
    }
    *reinterpret_cast<void**>(&mBlocks[Count - 1]) = 0;
}

// Pushes a block back on the free list.
template <class TBlock, unsigned int Count>
void TMemContainer<TBlock, Count>::free(void* p)
{
    *static_cast<void**>(p) = FreeList;
    FreeList = p;
}

// Checks the pool; does nothing in this build.
template <class TBlock, unsigned int Count>
void TMemContainer<TBlock, Count>::validate()
{
}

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

// Takes the first free block; when the pool is empty, asks cMemBlockMan for a block 4 bytes bigger.
// The free list is tested and then read again through a pointer to it: that is what makes the big pools (FreeList past
// a 16-bit offset) come out in retail's order.
template <class TBlock, unsigned int Count>
void* TMemContainer<TBlock, Count>::alloc(unsigned int align)
{
    if (FreeList != 0) {
        void** head = &FreeList;
        void* block = *head;
        *head = *static_cast<void**>(block);
        return block;
    }
    return cMemBlockMan::alloc(sizeof(TBlock) + 4, align);
}

#endif /* BX_MEMBLOCKMAN_H */
