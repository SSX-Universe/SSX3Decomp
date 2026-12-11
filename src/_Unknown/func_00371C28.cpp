#include "common.h"

// EE hardware registers (names from Sony eeregs.h).
#define EE_REG(addr) reinterpret_cast<volatile unsigned int*>(addr)
#define D1_CHCR EE_REG(0x10009000)
#define D1_MADR EE_REG(0x10009010)
#define D1_QWC EE_REG(0x10009020)

INCLUDE_ASM("_Unknown/func_00371C28", dmaRecvVif1Normal__FUiii);
#ifdef SKIP_ASM
// Starts a normal-mode VIF1 DMA of qwc quadwords to madr (CHCR 0x100: direction to memory). An address above
// 0x6FFFFFFF (the scratchpad) becomes its DMA form, (address & 0x3FF0) | 0x80000000. Flag 4 waits for the channel to
// be idle first, flag 2 waits for the transfer to finish. No caller.
void dmaRecvVif1Normal(unsigned int madr, int qwc, int flags)
{
    if (flags & 4) {
        while (*D1_CHCR & 0x100) {
        }
    }
    if (madr > 0x6FFFFFFF) {
        *D1_MADR = (madr & 0x3FF0) | 0x80000000;
    } else {
        *D1_MADR = madr;
    }
    *D1_QWC = qwc;
    *D1_CHCR = 0x100;
    if (flags & 2) {
        while (*D1_CHCR & 0x100) {
        }
    }
}
#endif
