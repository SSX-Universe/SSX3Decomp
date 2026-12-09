#include "common.h"

INCLUDE_ASM("_Unknown/func_00316C60", func_00316C60);
#ifdef SKIP_ASM
// One block of a pool the unnamed owner manages: the memory it covers and the head of its free list.
struct tUnknownPoolBlock {
    /* 0x0 */ int Start;
    /* 0x4 */ int Size;
    /* 0x8 */ int Unknown8;
    /* 0xC */ void* FreeHead;
};

// The unnamed owner: a table of pool blocks.
struct tUnknownPool {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Unknown4;
    /* 0x8 */ tUnknownPoolBlock* Blocks;
    /* 0xC */ int NumBlocks;
};

// Puts a freed item back on the free list of the block that holds it (unnamed).
extern "C" void func_00316C60(tUnknownPool* pool, void** item)
{
    for (int i = 0; i < pool->NumBlocks; i++) {
        tUnknownPoolBlock* block = &pool->Blocks[i];
        int offset = reinterpret_cast<int>(item) - block->Start;
        if (offset >= 0 && offset < block->Size) {
            *item = block->FreeHead;
            pool->Blocks[i].FreeHead = item;
            return;
        }
    }
}
#endif
