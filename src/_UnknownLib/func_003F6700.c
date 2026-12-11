#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6700", UsbKbdModifierState);
#ifdef SKIP_ASM
int UsbKbdModifierState(int flags, unsigned int code, int* value)
{
    int found = 1;
    int bit = 0;
    switch (code) {
    case 0x11:
        bit = flags & 0x11;
        break;
    case 0x5B:
        bit = flags & 0x08;
        break;
    case 0x5C:
        bit = flags & 0x80;
        break;
    case 0xA3:
        bit = flags & 0x10;
        break;
    case 0xA2:
        bit = flags & 0x01;
        break;
    case 0xA1:
        bit = flags & 0x20;
        break;
    case 0xA5:
        bit = flags & 0x40;
        break;
    case 0x10:
    case 0xA0:
        bit = flags & 0x02;
        break;
    case 0x12:
    case 0xA4:
        bit = flags & 0x04;
        break;
    default:
        found = 0;
        break;
    }
    if (found) {
        *value = bit;
    }
    return found;
}
#endif
