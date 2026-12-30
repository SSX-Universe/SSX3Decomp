#include "common.h"
#include "bx/blockman.h"
#include "bx/memman.h"

INCLUDE_ASM("bx/blockman", initBlockManRecord__FPi);
#ifdef SKIP_ASM
// Clears four words and sets the fifth to 0x10; returns the record.
int* initBlockManRecord(int* record)
{
    record[0] = 0;
    record[4] = 0x10;
    record[1] = 0;
    record[2] = 0;
    record[3] = 0;
    return record;
}
#endif

INCLUDE_ASM("bx/blockman", allignSize__9cBlockMani);
#ifdef SKIP_ASM
// Rounds size up to a multiple of the alignment.
int cBlockMan::allignSize(int size)
{
    return Allignment * ((size + Allignment - 1) / Allignment);
}
#endif

INCLUDE_ASM("bx/blockman", init__9cBlockManiPC14tBlockPoolDesci);
#ifdef SKIP_ASM
// Allocates one buffer holding the pool table and every pool's blocks, and links each pool's blocks into a
// free list.
void cBlockMan::init(int numPools, const tBlockPoolDesc* descs, int alignment)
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
        int j = 0;
        if (j < descs[pool].NumBlocks - 1) {
            const int stride = blockSize; // const: GCC keeps it in its own register, as retail does
            do {
                reinterpret_cast<tMemBlock*>(blocks + j * stride)->Next =
                    reinterpret_cast<tMemBlock*>(blocks + (j + 1) * stride);
                j++;
            } while (j < descs[pool].NumBlocks - 1);
        }
        reinterpret_cast<tMemBlock*>(blocks + blockSize * (descs[pool].NumBlocks - 1))->Next = 0;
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
// Puts a block back on the free list of the pool whose memory holds it.
void cBlockMan::free(void* block)
{
    int i;
    int offset;
    tBlockGroup* group;

    for (i = 0; i < NumGroups; i++) {
        // The group is addressed in integer arithmetic (and again for the store): retail's register allocation.
        group = reinterpret_cast<tBlockGroup*>((i << 4) + reinterpret_cast<int>(Groups));
        offset = reinterpret_cast<int>(block) - reinterpret_cast<int>(group->MemBlock);
        if (offset >= 0 && offset < group->MemBlockSize) {
            static_cast<tMemBlock*>(block)->Next = group->FreeBlocks;
            reinterpret_cast<tBlockGroup*>((i << 4) + reinterpret_cast<int>(Groups))->FreeBlocks = static_cast<tMemBlock*>(block);
            return;
        }
    }
}
#endif

INCLUDE_ASM("bx/blockman", print__9cBlockMan);
#ifdef SKIP_ASM
// Prints the pools' usage in the PSP debug build; empty in retail.
void cBlockMan::print() {}
#endif
