#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C09B8", func_003C09B8);
#ifdef SKIP_ASM
typedef struct {
    char Unknown0000[0x1AAE];
    unsigned short Unknown1AAE; // a byte size; the transfer counts it in 16-byte units
    char Unknown1AB0[0x6C];
    int Unknown1B1C; // DMA registers 0x1000D010, D080, D020, D410, D430, D480 and D420, as they were
    int Unknown1B20;
    int Unknown1B24;
    int Unknown1B28;
    int Unknown1B2C;
    int Unknown1B30;
    int Unknown1B34;
    int Unknown1B38; // the address the transfer goes to
} tUnknown0050AD00;

extern tUnknown0050AD00 D_0050AD00;
extern int D_0050A94C[];
extern void func_003C4A38(int a, int b, int count, int flags);

// Saves the DMA channel registers (0x1000D010, D080, D020, D410, D430, D480, D420) in the sound platform state
// and starts a transfer of its size / 16 units, waiting for it to finish.
void func_003C09B8(void)
{
    D_0050AD00.Unknown1B1C = *(volatile int*)0x1000D010;
    D_0050AD00.Unknown1B20 = *(volatile int*)0x1000D080;
    D_0050AD00.Unknown1B24 = *(volatile int*)0x1000D020;
    D_0050AD00.Unknown1B28 = *(volatile int*)0x1000D410;
    D_0050AD00.Unknown1B2C = *(volatile int*)0x1000D430;
    D_0050AD00.Unknown1B30 = *(volatile int*)0x1000D480;
    D_0050AD00.Unknown1B34 = *(volatile int*)0x1000D420;
    func_003C4A38(D_0050A94C[0], D_0050AD00.Unknown1B38, D_0050AD00.Unknown1AAE >> 4, 0x10000);
}
#endif
