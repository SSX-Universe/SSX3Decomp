#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_WaitVSync", WaitVSync__15cPS2GraphicsMan);

#ifdef SKIP_ASM
// Waits for the next vertical sync and returns the field being displayed (GS_CSR bit 13).
int cPS2GraphicsMan::WaitVSync()
{
    *reinterpret_cast<volatile unsigned long*>(0x12001000) = 8; // clear the VSync interrupt flag
    if (!(*reinterpret_cast<volatile unsigned long*>(0x12001000) & 8)) {
        unsigned long ready;
        do {
            ready = *reinterpret_cast<volatile unsigned long*>(0x12001000) & 8;
            asm volatile("nop\n"
                         "nop\n"
                         "nop");
        } while (!ready);
    }
    return (*reinterpret_cast<volatile unsigned long*>(0x12001000) >> 13) & 1;
}
#endif
