#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BCA28", DTSENC_dmafromspr);
#ifdef SKIP_ASM
void DTSENC_dmafromspr(int a, int b, int count, int flags)
{
    if (*(volatile int*)0x1000D000 & 0x100) {
        while (*(volatile int*)0x1000D000 & 0x100) {
        }
    }
    *(volatile int*)0x1000D010 = b;
    *(volatile int*)0x1000D080 = a;
    *(volatile int*)0x1000D020 = count;
    *(volatile int*)0x1000D000 = 0x100;
    if (flags & 0x10000) {
        if (*(volatile int*)0x1000D000 & 0x100) {
            while (*(volatile int*)0x1000D000 & 0x100) {
            }
        }
    }
}
#endif
