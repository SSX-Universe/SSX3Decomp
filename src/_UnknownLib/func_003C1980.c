#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C1980", func_003C1980);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    char Unknown000[0x1C0];
    int Unknown1C0;
} tUnknown0050A8E8;

extern tUnknown0050A8E8 D_0050A8E8;

// Counts one more call and switches interrupts back on (sync before ei, as the PS2 requires).
int func_003C1980(void)
{
    D_0050A8E8.Unknown1C0++;
    __asm__ volatile("sync");
    __asm__ volatile("ei");
    return 0;
}
#endif
