#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C1980", SNDDRV_enableinterrupts);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    char Unknown000[0x1C0];
    int Unknown1C0;
} tUnknown0050A8E8;

extern tUnknown0050A8E8 sndgs;

// Counts one more call and switches interrupts back on (sync before ei, as the PS2 requires).
int SNDDRV_enableinterrupts(void)
{
    sndgs.Unknown1C0++;
    __asm__ volatile("sync");
    __asm__ volatile("ei");
    return 0;
}
#endif
