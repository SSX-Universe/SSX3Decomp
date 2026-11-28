#ifndef BX_BLOCKMAN_H
#define BX_BLOCKMAN_H

#include "common.h"

// One pool of fixed-size blocks. Size 0x10.
struct tUnknownBlockPool {
    /* 0x0 */ char* FreeList; // each free block holds a pointer to the next
    /* 0x4 */ int Size; // bytes
    /* 0x8 */ int BlockSize;
    /* 0xC */ char* Blocks;
};

// The pools to make.
struct tUnknownBlockPoolDesc {
    /* 0x0 */ int NumBlocks;
    /* 0x4 */ int BlockSize;
};

// The fixed-size block allocator (PSP class name). Size 0x14.
class cBlockMan {
public:
    int func_00316A20(int size);
    void func_00316A48(int numPools, const tUnknownBlockPoolDesc* descs, int alignment);

    /* 0x00 */ char* Memory;
    /* 0x04 */ int TotalSize;
    /* 0x08 */ tUnknownBlockPool* Pools;
    /* 0x0C */ int NumPools;
    /* 0x10 */ int Alignment;
};

#endif /* BX_BLOCKMAN_H */
