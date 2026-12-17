#ifndef BX_BLOCKMAN_H
#define BX_BLOCKMAN_H

#include "common.h"

// A free block: each one holds a pointer to the next (PSP name; the PSP's debug version also tracks the
// allocation's name, file and line).
struct tMemBlock {
    /* 0x0 */ tMemBlock* Next;
};

// One pool of fixed-size blocks (PSP name and member names; the PSP version adds an allocated list). Size 0x10.
struct tBlockGroup {
    /* 0x0 */ char* MemBlock;
    /* 0x4 */ int MemBlockSize; // bytes
    /* 0x8 */ unsigned int Size; // of one block
    /* 0xC */ tMemBlock* FreeBlocks;
};

// The pools to make.
struct tBlockPoolDesc {
    /* 0x0 */ int NumBlocks;
    /* 0x4 */ int BlockSize;
};

// The fixed-size block allocator (PSP class name). Size 0x14.
class cBlockMan {
public:
    int allignSize(int size); // PSP name (and spelling)
    void init(int numPools, const tBlockPoolDesc* descs, int alignment); // PSP name
    void* alloc(int size); // PSP name
    void free(void* block); // PSP name
    bool isBlock(void* block); // PSP name: whether block lies inside the pools' memory
    void print(); // PSP name; empty in retail

    // PSP names.
    /* 0x00 */ char* Memory;
    /* 0x04 */ int MemorySize;
    /* 0x08 */ tBlockGroup* Groups;
    /* 0x0C */ int NumGroups;
    /* 0x10 */ int Allignment;
};

#endif /* BX_BLOCKMAN_H */
