#include "common.h"
#include "realmem.h"

extern "C" {
// The data of the block that holds address, or 0 when no memory class has it or the block is free.
void* MEM_findcontaining(const void* address);
}

INCLUDE_ASM("mem/memcontain", MEM_findcontaining);
#ifdef SKIP_ASM
// The goto loop and the separate bottom-block load give retail's branches and registers.
void* MEM_findcontaining(const void* address)
{
    for (int i = 0; i < 64; i++) {
        MEMCLASS* mem = D_004D2438[i & 0x3F];
        if (mem) {
            MEMBLOCK* block = mem->bottomblock;
            block = block->next;
            // An empty do/while(0), as a compiled-out macro would leave: it aligns the loop label as retail does.
            do {
            } while (0);
        next:
            if (block != 0) {
                char* data = reinterpret_cast<char*>(block + 1);
                if (address >= data && address < data + block->size) {
                    if (!(block->type & 0xC000)) {
                        return data;
                    }
                } else {
                    block = block->next;
                    goto next;
                }
            }
        }
    }
    return 0;
}
#endif
