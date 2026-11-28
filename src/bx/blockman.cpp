#include "common.h"
#include "bx/blockman.h"
#include "bx/memman.h"

INCLUDE_ASM("bx/blockman", func_00316A20__9cBlockMani);
#ifdef SKIP_ASM
// Rounds size up to a multiple of the alignment.
int cBlockMan::func_00316A20(int size)
{
    return Alignment * ((size + Alignment - 1) / Alignment);
}
#endif

INCLUDE_ASM("bx/blockman", func_00316A48__9cBlockManiPC21tUnknownBlockPoolDesci);
#ifdef SKIP_ASM
// Allocates one buffer holding the pool table and every pool's blocks, and links each pool's blocks into a
// free list.
// 96.42% (same behaviour): see docs/problematic_functions.md.
void cBlockMan::func_00316A48(int numPools, const tUnknownBlockPoolDesc* descs, int alignment)
{
    Alignment = alignment;
    int tableSize = func_00316A20(numPools * sizeof(tUnknownBlockPool));
    TotalSize = tableSize;
    for (int i = 0; i < numPools; i++) {
        TotalSize += descs[i].NumBlocks * func_00316A20(descs[i].BlockSize);
    }
    char* memory = new ("BlockManMem", 0, 0) char[TotalSize];
    Memory = memory;
    Pools = reinterpret_cast<tUnknownBlockPool*>(memory);
    NumPools = numPools;
    char* blocks = memory + tableSize;
    for (int pool = 0; pool < numPools; pool++) {
        int blockSize = func_00316A20(descs[pool].BlockSize);
        int poolSize = descs[pool].NumBlocks * blockSize;
        Pools[pool].BlockSize = blockSize;
        Pools[pool].Blocks = blocks;
        Pools[pool].FreeList = blocks;
        Pools[pool].Size = poolSize;
        for (int j = 0; j < descs[pool].NumBlocks - 1; j++) {
            *reinterpret_cast<char**>(blocks + j * blockSize) = blocks + (j + 1) * blockSize;
        }
        *reinterpret_cast<char**>(blocks + (descs[pool].NumBlocks - 1) * blockSize) = 0;
        blocks += poolSize;
    }
}
#endif

INCLUDE_ASM("bx/blockman", func_00316BE0);

INCLUDE_RODATA("bx/blockman", D_0048D840);

