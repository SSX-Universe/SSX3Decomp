#include "common.h"
#include <string.h>
#include "realmem.h"

INCLUDE_ASM("mem/memfind", func_00251C38);
#ifdef SKIP_ASM
void* func_00251C38(const char* name)
{
    for (int i = 0; i < 64; i++) {
        MEMCLASS* mem = D_004D2438[i & 0x3F];
        if (mem) {
            MEMBLOCK* block = mem->bottomblock;
            do {
                void* data = block + 1;
                const char* blockname = func_00252658(data);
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
