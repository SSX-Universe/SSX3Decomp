#include "common.h"
#include "bx/blockman.h"
#include "bx/memman.h"

INCLUDE_ASM("bx/blockman", allignSize__9cBlockMani);
#ifdef SKIP_ASM
// Rounds size up to a multiple of the alignment.
int cBlockMan::allignSize(int size)
{
    return Allignment * ((size + Allignment - 1) / Allignment);
}
#endif

INCLUDE_ASM("bx/blockman", init__9cBlockManiPC21tUnknownBlockPoolDesci);
#ifdef SKIP_ASM
// Allocates one buffer holding the pool table and every pool's blocks, and links each pool's blocks into a
// free list.
// 96.42% (same behaviour): see docs/problematic_functions.md.
void cBlockMan::init(int numPools, const tUnknownBlockPoolDesc* descs, int alignment)
{
    Allignment = alignment;
    int tableSize = allignSize(numPools * sizeof(tBlockGroup));
    MemorySize = tableSize;
    for (int i = 0; i < numPools; i++) {
        MemorySize += descs[i].NumBlocks * allignSize(descs[i].BlockSize);
    }
    char* memory = new ("BlockManMem", 0, 0) char[MemorySize];
    Memory = memory;
    Groups = reinterpret_cast<tBlockGroup*>(memory);
    NumGroups = numPools;
    char* blocks = memory + tableSize;
    for (int pool = 0; pool < numPools; pool++) {
        int blockSize = allignSize(descs[pool].BlockSize);
        int poolSize = descs[pool].NumBlocks * blockSize;
        Groups[pool].Size = blockSize;
        Groups[pool].FreeBlocks = reinterpret_cast<tMemBlock*>(blocks);
        Groups[pool].MemBlock = blocks;
        Groups[pool].MemBlockSize = poolSize;
        for (int j = 0; j < descs[pool].NumBlocks - 1; j++) {
            *reinterpret_cast<char**>(blocks + j * blockSize) = blocks + (j + 1) * blockSize;
        }
        *reinterpret_cast<char**>(blocks + (descs[pool].NumBlocks - 1) * blockSize) = 0;
        blocks += poolSize;
    }
}
#endif

INCLUDE_ASM("bx/blockman", isBlock__9cBlockManPv);
#ifdef SKIP_ASM
bool cBlockMan::isBlock(void* block)
{
    int offset = static_cast<char*>(block) - Memory;
    return offset > 0 && offset < MemorySize;
}
#endif

INCLUDE_RODATA("bx/blockman", D_0048D840);

INCLUDE_ASM("bx/blockman", alloc__9cBlockMani);
#ifdef SKIP_ASM
// Takes a free block from the first pool whose blocks are big enough and still has one; 0 when none does.
void* cBlockMan::alloc(int size)
{
    for (int i = 0; i < NumGroups; i++) {
        if (Groups[i].Size >= size && Groups[i].FreeBlocks) {
            tMemBlock* block = Groups[i].FreeBlocks;
            Groups[i].FreeBlocks = block->Next;
            return block;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("bx/blockman", free__9cBlockManPv);
#ifdef SKIP_ASM
// 98.3%: same logic, register allocation differs (docs/problematic_functions.md).
// Puts a block back on the free list of the pool whose memory holds it.
void cBlockMan::free(void* block)
{
    for (int i = 0; i < NumGroups; i++) {
        tBlockGroup* group = &Groups[i];
        int offset = reinterpret_cast<int>(block) - reinterpret_cast<int>(group->MemBlock);
        if (offset >= 0 && offset < group->MemBlockSize) {
            static_cast<tMemBlock*>(block)->Next = group->FreeBlocks;
            Groups[i].FreeBlocks = static_cast<tMemBlock*>(block);
            return;
        }
    }
}
#endif
