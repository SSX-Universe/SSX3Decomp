#include "common.h"

INCLUDE_ASM("_Unknown/func_0038F7B0", func_0038F7B0__Fv);
#ifdef SKIP_ASM
// Waits while bit 8 of the hardware register at 0x1000D400 is set.
void func_0038F7B0()
{
    while (*(volatile unsigned int*)0x1000D400 & 0x100) {
    }
}
#endif
