#include "common.h"
#include "realmem.h"

extern "C" {
// Called with a block pointer, the header's size and 0; non-zero when the address is usable (the name looks wrong).
int _CheatParseHex(const void* address, int size, int flags);
}
// Why the last block check failed: 1 bad free link, 2 allocated-class header, 3 no end mark, 4 unknown signature.
extern int D_004A2E74;
extern "C" int func_00252248(MEMBLOCK* block);

INCLUDE_ASM("mem/memvalid", func_00252248);
#ifdef SKIP_ASM
// Whether a free list link points at a block header.
int func_00252248(MEMBLOCK* block)
{
    int valid = 0;

    if (_CheatParseHex(block, sizeof(FREEBLOCK), 0) &&
        (block->signature == 0x4246 || block->signature == 0x4253)) {
        valid = 1;
    } else {
        D_004A2E74 = 1;
    }
    return valid;
}
#endif

INCLUDE_ASM("mem/memvalid", func_002522B0);
#ifdef SKIP_ASM
int func_002522B0(MEMBLOCK* block)
{
    int valid = 0;

    if (block->signature == 0x4253) {
        if (block->type & 0x8000) {
            valid = 1;
        } else {
            D_004A2E74 = 2;
        }
    } else if (block->signature == 0x4246) {
        if (block->type & 0x4000) {
            FREEBLOCK* free = (FREEBLOCK*)block;
            valid = func_00252248((MEMBLOCK*)free->nextfree);
            if (valid) {
                valid = func_00252248((MEMBLOCK*)free->prevfree);
            }
        }
    } else if (block->signature == 0x424D) {
        if (block->type & 0x2000) {
            int offset = block->size;
            offset += (int)block;
            offset += sizeof(MEMBLOCK);
            unsigned char* mark = (unsigned char*)offset;
            if ((mark[0] << 24 | mark[1] << 16 | mark[2] << 8 | mark[3]) == 'BEND') {
                valid = 1;
            } else {
                D_004A2E74 = 3;
            }
        } else {
            valid = 1;
        }
    } else {
        D_004A2E74 = 4;
    }
    return valid;
}
#endif

INCLUDE_ASM("mem/memvalid", MEM_validate);
#ifdef SKIP_ASM
// Always reports the heaps as valid in this build.
int MEM_validate(void)
{
    return 1;
}
#endif
