#include "common.h"

INCLUDE_ASM("_Unknown/func_00371B40", dmaSendVif1Normal__FUiii);
#ifdef SKIP_ASM
// Starts a normal mode VIF1 DMA (D1) of qwc quadwords from madr (CHCR 0x101): an address above 0x6FFFFFFF (the
// scratchpad) becomes its scratchpad form. flags & 4 waits for the channel to be idle first, flags & 2 waits for the
// transfer to finish (devvy: dma_sendVif1Normal).
void dmaSendVif1Normal(unsigned int madr, int qwc, int flags)
{
    if (flags & 4) {
        while (*(volatile unsigned int*)0x10009000 & 0x100) {
        }
    }
    if (madr > 0x6FFFFFFF) {
        *(volatile unsigned int*)0x10009010 = (madr & 0x3FF0) | 0x80000000;
    } else {
        *(volatile unsigned int*)0x10009010 = madr;
    }
    *(volatile unsigned int*)0x10009020 = qwc;
    *(volatile unsigned int*)0x10009000 = 0x101;
    if (flags & 2) {
        while (*(volatile unsigned int*)0x10009000 & 0x100) {
        }
    }
}
#endif
