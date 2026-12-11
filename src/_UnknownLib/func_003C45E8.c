#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C45E8", SNDDRV_kicktransfers);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    char Unknown000[0xCC0];
    unsigned char Unknown0CC0;
    char Unknown0CC1;
    unsigned char Unknown0CC2;
} tUnknown0050AD00;

extern tUnknown0050AD00 SndDrvPs2;
void SNDDRV_startnexttransfer(int arg);

// Starts the pending transfers (name unknown, SNDDRV_kickTransfers in DevvyDont's decomp): unless called from an
// interrupt (arg set), disables interrupts first and re-enables them after.
void SNDDRV_kicktransfers(int arg)
{
    if (arg == 0) {
        unsigned int status;
        do {
            __asm__ volatile("di");
            __asm__ volatile("sync.p");
            __asm__ volatile("mfc0 %0, $12" : "=r"(status));
        } while (status & 0x10000);
    }
    if (SndDrvPs2.Unknown0CC2 == 0 && ((int)SndDrvPs2.Unknown0CC0 << 24) > 0) {
        SNDDRV_startnexttransfer(arg);
    }
    if (arg == 0) {
        __asm__ volatile("ei");
    }
}
#endif
