#include "common.h"

INCLUDE_ASM("_Unknown/func_003718E8", waitGifDma__Fv);
#ifdef SKIP_ASM
// Waits for the GIF DMA channel to stop (D2_CHCR at 0x1000A000, bit 8 STR), then writes 4 to GIF_MODE
// (0x10003010).
void waitGifDma()
{
    while (*(volatile unsigned int*)0x1000A000 & 0x100) {
    }
    *(volatile unsigned int*)0x10003010 = 4;
}
#endif
