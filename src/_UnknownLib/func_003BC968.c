#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BC968", DTSENC_dmatospr);
#ifdef SKIP_ASM
void DTSENC_dmatospr(int a, int b, int count, int flags)
{
    if (*(volatile int*)0x1000D400 & 0x100) {
        while (*(volatile int*)0x1000D400 & 0x100) {
        }
    }
    *(volatile int*)0x1000D410 = a;
    *(volatile int*)0x1000D480 = b;
    *(volatile int*)0x1000D420 = count;
    *(volatile int*)0x1000D400 = 0x100;
    if (flags & 0x10000) {
        if (*(volatile int*)0x1000D400 & 0x100) {
            while (*(volatile int*)0x1000D400 & 0x100) {
            }
        }
    }
}
#endif
