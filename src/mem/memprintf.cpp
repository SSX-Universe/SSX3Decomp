#include "common.h"
#include "realmem.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2E58[] = "";
char D_004A2E60[] = "FREE";
char D_004A2E68[] = "unknown";
char D_004A2E70[] = "\n";
#endif

// Block status names by checksentinel's result (unnamed table).
extern const char* const sentinelnames[]; // descriptive name

INCLUDE_ASM("mem/memprintf", MEM_printclassf);
#ifdef SKIP_ASM

void MEM_printclassf(int classID, const char* format, void (*print)(const char* format, ...))
{
    MEMCLASS* mem;
    MEMBLOCK* block;
    int total = 0;
    int crc = 0;
    print("Type         Name                      Address        Size      Actual Type  CRC Sentinel\n");
    print("--------------------------------------------------------------------------------------\n");
    mem = memclass[classID & 0x3F];
    if (mem == 0) {
        print("Not initialized\n");
        return;
    }
    for (block = mem->bottomblock; block != 0; block = block->next) {
        void* data = block + 1;
        const char* name = MEM_name(data);
        const char* owner;
        if (name == 0) {
            name = "";
        }
        owner = func_00252660(data);
        if (owner == 0) {
            owner = "";
        }
        if (block->type & 0x4000) {
            int size = block->size;
            if (size > 16 && !(block->type & 0x8000)) {
                crc = MEM_crc16((char*)block + sizeof(FREEBLOCK), size - sizeof(FREEBLOCK), 0xFBEA);
            }
            total += size;
            print(format, "FREE", "   SPACE ", data, size, (char*)block->next - (char*)block, block->type, crc,
                  sentinelnames[checksentinel(block)], "");
        } else {
            crc = 0;
            if (block->size != 0 && !(block->type & 0x8000)) {
                crc = MEM_crc16(data, block->size, 0xFBEA);
            }
            print(format, "unknown", name, data, block->size, (char*)block->next - (char*)block, block->type, crc,
                  sentinelnames[checksentinel(block)], owner);
        }
        print("\n");
    }
    print("\nTOTAL FREE MEMORY: %ld ($%08lx)\n", total, total);
    print("--------------------------------------------------------------------------------------\n");
}
#endif

INCLUDE_RODATA("mem/memprintf", D_004800E0);

INCLUDE_RODATA("mem/memprintf", D_00480140);

INCLUDE_RODATA("mem/memprintf", D_00480198);

INCLUDE_RODATA("mem/memprintf", D_004801B0);

INCLUDE_RODATA("mem/memprintf", D_004801C0);

#ifdef SKIP_ASM
// mem/memvalid's last check result: retail has it here, after this unit's strings (the matching build takes it
// from this unit's asm piece).
int gMemValidError = 0;
#endif

INCLUDE_RODATA("mem/memprintf", sentinelnames);
#ifdef SKIP_ASM
// Retail has the strings in small data after mem/memalloc's.
const char* const sentinelnames[] = {"BAD", "ok", "-"};
#endif

