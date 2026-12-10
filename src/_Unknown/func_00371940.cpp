#include "common.h"
#include "render/dmautil.h"

// One quadword (no source name).
struct tUnknownGifQuad {
    unsigned int Words[4];
} __attribute__((aligned(16)));

// .data: written to the VIF1 FIFO before each GIF DMA (a path 3 unmask).
tUnknownGifQuad D_0044B430 = {{0x6000000, 0x0, 0x0, 0x0}};

INCLUDE_ASM("_Unknown/func_00371940", func_00371940__FPvii);
#ifdef SKIP_ASM
// Starts a normal mode GIF DMA (D2) of qwc quadwords from data: first writes D_0044B430 to the VIF1 FIFO and 4 to
// GIF_MODE (intermittent mode); an address above 0x6FFFFFFF (the scratchpad) becomes its scratchpad form. flags & 4
// waits for the channel to be idle first, flags & 2 waits for the transfer to finish (devvy: dma_sendGifNormal).
void func_00371940(void* data, int qwc, int flags)
{
    unsigned int madr = reinterpret_cast<unsigned int>(data);
    if (flags & 4) {
        while (*reinterpret_cast<volatile unsigned int*>(0x1000A000) & 0x100) {
        }
    }
    *reinterpret_cast<tUnknownGifQuad*>(0x10005000) = D_0044B430;
    *reinterpret_cast<volatile unsigned int*>(0x10003010) = 4;
    if (madr > 0x6FFFFFFF) {
        *reinterpret_cast<volatile unsigned int*>(0x1000A010) = (madr & 0x3FF0) | 0x80000000;
    } else {
        *reinterpret_cast<volatile unsigned int*>(0x1000A010) = madr;
    }
    *reinterpret_cast<volatile unsigned int*>(0x1000A020) = qwc;
    *reinterpret_cast<volatile unsigned int*>(0x1000A000) = 0x101;
    if (flags & 2) {
        while (*reinterpret_cast<volatile unsigned int*>(0x1000A000) & 0x100) {
        }
    }
}
#endif
