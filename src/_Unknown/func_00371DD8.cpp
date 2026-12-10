#include "common.h"

INCLUDE_ASM("_Unknown/func_00371DD8", dmaFromScratchpad__FPvT0ii);
#ifdef SKIP_ASM
// Copies qwc quadwords from the scratchpad offset sadr to main memory at madr with the fromSPR DMA channel (D8).
// flags & 4 waits for the channel to be idle first, flags & 2 waits for the transfer to finish. Devvy:
// dma_copyFromScratchpad.
void dmaFromScratchpad(void* sadr, void* madr, int qwc, int flags)
{
    if (flags & 4) {
        while (*(volatile unsigned int*)0x1000D000 & 0x100) {
        }
    }
    *(volatile unsigned int*)0x1000D010 = (unsigned int)madr;
    *(volatile unsigned int*)0x1000D080 = (unsigned int)sadr & 0x3FFF;
    *(volatile unsigned int*)0x1000D020 = qwc;
    *(volatile unsigned int*)0x1000D000 = 0x100;
    if (flags & 2) {
        while (*(volatile unsigned int*)0x1000D000 & 0x100) {
        }
    }
}
#endif
