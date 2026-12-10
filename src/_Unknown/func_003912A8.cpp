#include "common.h"
#include "eekernel.h"

INCLUDE_ASM("_Unknown/func_003912A8", func_003912A8__Fv);
#ifdef SKIP_ASM
// The VU0 microprogram chain (data, no source name).
extern char D_0043BD00[];

// Uploads the VU0 microprogram chain D_0043BD00 through the VIF0 DMA channel (D0) and waits for it (devvy:
// vu0_uploadProgramChainA).
void func_003912A8()
{
    while (*(volatile unsigned int*)0x10008000 & 0x100) {
    }
    *(volatile unsigned int*)0x10008030 = (unsigned int)D_0043BD00;
    *(volatile unsigned int*)0x10008020 = 0;
    *(volatile unsigned int*)0x10008000 = 0x104;
    while (*(volatile unsigned int*)0x10008000 & 0x100) {
    }
    FlushCache(0);
}
#endif
