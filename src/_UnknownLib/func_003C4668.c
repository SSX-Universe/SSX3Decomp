#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C4668", func_003C4668);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00; // the transfer id, 0 for a free slot
    int Unknown04; // source
    int Unknown08; // destination
    short Unknown0C; // size
    char Unknown0E; // priority
    char Unknown0F;
} tUnknownTransfer; // 0x10

typedef struct {
    char Unknown0000[0xCBC];
    volatile int Unknown0CBC; // the last transfer id (shared with the interrupt-driven transfer code)
    volatile unsigned char Unknown0CC0; // the number of queued transfers
    char Unknown0CC1[7];
    tUnknownTransfer Unknown0CC8[28];
} tUnknown0050AD00;

extern tUnknown0050AD00 D_0050AD00;
void func_003C43C0(int source, int dest, int size, int unknown); // copies to IOP memory
void func_003C45E8(int unknown); // starts the transfers when idle

// Queues one transfer to sound memory and returns its id (devvy SNDDRV_queueTransfer; name kept func_). The size is
// rounded up to 64 bytes; play location 0x100 copies straight to IOP memory. Returns 0 when all 28 slots are taken.
int func_003C4668(int location, int source, int dest, int size, int priority)
{
    int status;
    int i;
    tUnknownTransfer* slot;
    if (size & 0x3F) {
        size += 0x40;
        size &= 0xFFFFFFC0;
    }
    do {
        asm volatile("di");
        asm volatile("sync.p");
        asm volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
    D_0050AD00.Unknown0CBC++;
    if (D_0050AD00.Unknown0CBC == 0) {
        D_0050AD00.Unknown0CBC = 1;
    }
    if (location == 0x100) {
        func_003C43C0(source, dest, size, 0);
        asm volatile("ei");
        return D_0050AD00.Unknown0CBC;
    }
    for (i = 0; i < 28; i++) {
        slot = &D_0050AD00.Unknown0CC8[i];
        if (slot->Unknown00 == 0) {
            D_0050AD00.Unknown0CC0++;
            slot->Unknown00 = D_0050AD00.Unknown0CBC;
            slot->Unknown04 = source;
            slot->Unknown08 = dest;
            slot->Unknown0C = size;
            slot->Unknown0E = priority;
            asm volatile("ei");
            func_003C45E8(0);
            return D_0050AD00.Unknown0CBC;
        }
    }
    asm volatile("ei");
    return 0;
}
#endif
