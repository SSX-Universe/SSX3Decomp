#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C4668", SNDDRV_queuetransfer);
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

extern tUnknown0050AD00 SndDrvPs2;
void SNDDRV_sendblock(int source, int dest, int size, int unknown); // copies to IOP memory
void SNDDRV_kicktransfers(int unknown); // starts the transfers when idle

// Queues one transfer to sound memory and returns its id (devvy SNDDRV_queueTransfer; name kept func_). The size is
// rounded up to 64 bytes; play location 0x100 copies straight to IOP memory. Returns 0 when all 28 slots are taken.
int SNDDRV_queuetransfer(int location, int source, int dest, int size, int priority)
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
    SndDrvPs2.Unknown0CBC++;
    if (SndDrvPs2.Unknown0CBC == 0) {
        SndDrvPs2.Unknown0CBC = 1;
    }
    if (location == 0x100) {
        SNDDRV_sendblock(source, dest, size, 0);
        asm volatile("ei");
        return SndDrvPs2.Unknown0CBC;
    }
    for (i = 0; i < 28; i++) {
        slot = &SndDrvPs2.Unknown0CC8[i];
        if (slot->Unknown00 == 0) {
            SndDrvPs2.Unknown0CC0++;
            slot->Unknown00 = SndDrvPs2.Unknown0CBC;
            slot->Unknown04 = source;
            slot->Unknown08 = dest;
            slot->Unknown0C = size;
            slot->Unknown0E = priority;
            asm volatile("ei");
            SNDDRV_kicktransfers(0);
            return SndDrvPs2.Unknown0CBC;
        }
    }
    asm volatile("ei");
    return 0;
}
#endif
