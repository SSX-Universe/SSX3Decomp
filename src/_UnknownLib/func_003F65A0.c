#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F65A0", UsbKbdShiftEntry);
#ifdef SKIP_ASM
extern short _CharMap2[];
extern short _CharMap0[];
extern short _CharMap1[];

short* UsbKbdShiftEntry(unsigned int code)
{
    if (code - 0x2E < 8) {
        return &_CharMap2[code];
    }
    if (code - 0x87 >= 5) {
        return &_CharMap1[code];
    }
    return &_CharMap0[code];
}
#endif
