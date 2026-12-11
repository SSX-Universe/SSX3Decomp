#include "common.h"
#include <string.h>
#include "realmem.h"

INCLUDE_ASM("mem/memfind", MEM_find);
#ifdef SKIP_ASM
void* MEM_find(const char* name)
{
    for (int i = 0; i < 64; i++) {
        MEMCLASS* mem = memclass[i & 0x3F];
        if (mem) {
            MEMBLOCK* block = mem->bottomblock;
            do {
                void* data = block + 1;
                const char* blockname = MEM_name(data);
                if (blockname && strcasecmp(blockname, name) == 0) {
                    return data;
                }
                block = block->next;
            } while (block);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("mem/memfind", func_00251CF0);
#ifdef SKIP_ASM
int func_00251CF0(void)
{
    return 0;
}
#endif

INCLUDE_ASM("mem/memfind", func_00251CF8);
#ifdef SKIP_ASM
int func_00251CF8(void)
{
    return 0;
}
#endif

INCLUDE_ASM("mem/memfind", func_00251D00__Fv);
#ifdef SKIP_ASM
void func_00251D00() {}
#endif
