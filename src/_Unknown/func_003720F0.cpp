#include "common.h"

INCLUDE_ASM("_Unknown/func_003720F0", func_003720F0__FPUl);
#ifdef SKIP_ASM
// Walks a DMA chain and rebases every REF tag's address onto the chain start, returning the address after the RET
// tag's data (devvy: dma_rebaseChainRefs). Tag ids 0, 2, 4, 5 and 7 don't advance, so a chain with one never ends.
ulong* func_003720F0(ulong* chain)
{
    ulong* tagPtr = chain;
    int done = 0;

    do {
        ulong tag = *tagPtr;
        int id = (int)(tag >> 28) & 7;
        int addr = (long)tag >> 32;
        int qwc = (int)tag & 0xFFFF;

        switch (id) {
        case 0:
        case 2:
        case 4:
        case 5:
        case 7:
            break;
        case 1: // CNT
            tagPtr += 2;
            tagPtr += qwc * 2;
            break;
        case 3: // REF
            *tagPtr = ((ulong)(unsigned int)((char*)chain + addr) << 32) | (*tagPtr & 0xFFFFFFFF);
            tagPtr += 2;
            break;
        case 6: // RET
            tagPtr += 2;
            tagPtr += qwc * 2;
            done = 1;
            break;
        }
    } while (done == 0);
    return tagPtr;
}
#endif
