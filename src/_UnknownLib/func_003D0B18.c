#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D0B18", PATHI_addaction);
#ifdef SKIP_ASM
typedef struct {
    int Unknown0;
    int Unknown4;
    int Unknown8;
    int UnknownC;
} tUnknownEntry; // 16 bytes

typedef struct {
    char Unknown00[0xC];
    unsigned int Unknown0C; // bits 16-21: the write index
    tUnknownEntry Unknown10[64];
} tUnknownQueue;

// Appends an entry to the queue's ring of 64 and moves the write index on (name unknown).
void PATHI_addaction(tUnknownQueue* queue, const tUnknownEntry* entry)
{
    tUnknownEntry* ring = queue->Unknown10;
    unsigned int index = (queue->Unknown0C >> 16) & 0x3F;
    queue->Unknown0C = (queue->Unknown0C & 0xFFC0FFFF) | (((index + 1) & 0x3F) << 16);
    ring[index] = *entry;
}
#endif
