#include "common.h"

INCLUDE_ASM("_Unknown/func_00371D10", dmaToScratchpad__FPvT0ii);
#ifdef SKIP_ASM
// Copies qwc quadwords from main memory at madr to the scratchpad offset sadr with the toSPR DMA channel (D9).
// flags & 4 waits for the channel to be idle first, flags & 2 waits for the transfer to finish. Devvy:
// dma_copyToScratchpad.
void dmaToScratchpad(void* madr, void* sadr, int qwc, int flags)
{
    if (flags & 4) {
        while (*(volatile unsigned int*)0x1000D400 & 0x100) {
        }
    }
    *(volatile unsigned int*)0x1000D410 = (unsigned int)madr;
    *(volatile unsigned int*)0x1000D480 = (unsigned int)sadr & 0x3FFF;
    *(volatile unsigned int*)0x1000D420 = qwc;
    *(volatile unsigned int*)0x1000D400 = 0x100;
    if (flags & 2) {
        while (*(volatile unsigned int*)0x1000D400 & 0x100) {
        }
    }
}
#endif
