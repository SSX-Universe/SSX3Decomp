#include "common.h"

INCLUDE_ASM("_Unknown/func_00371A58", func_00371A58__FUiii);
#ifdef SKIP_ASM
// Starts a normal mode VIF0 DMA (D0) of qwc quadwords at madr: an address above 0x6FFFFFFF (the scratchpad) becomes
// its scratchpad form. flags & 4 waits for the channel to be idle first, flags & 2 waits for the transfer to finish
// (devvy: dma_sendVif0Normal).
void func_00371A58(unsigned int madr, int qwc, int flags)
{
    if (flags & 4) {
        while (*(volatile unsigned int*)0x10008000 & 0x100) {
        }
    }
    if (madr > 0x6FFFFFFF) {
        *(volatile unsigned int*)0x10008010 = (madr & 0x3FF0) | 0x80000000;
    } else {
        *(volatile unsigned int*)0x10008010 = madr;
    }
    *(volatile unsigned int*)0x10008020 = qwc;
    *(volatile unsigned int*)0x10008000 = 0x100;
    if (flags & 2) {
        while (*(volatile unsigned int*)0x10008000 & 0x100) {
        }
    }
}
#endif
