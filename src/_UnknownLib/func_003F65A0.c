#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F65A0", func_003F65A0);
#ifdef SKIP_ASM
extern short D_004513DC[];
extern short D_0045133A[];
extern short D_00451350[];

short* func_003F65A0(unsigned int code)
{
    if (code - 0x2E < 8) {
        return &D_004513DC[code];
    }
    if (code - 0x87 >= 5) {
        return &D_00451350[code];
    }
    return &D_0045133A[code];
}
#endif
