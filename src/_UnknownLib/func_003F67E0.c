#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F67E0", UsbKbdLockState);
#ifdef SKIP_ASM
int UsbKbdLockState(int flags, unsigned int code, int* value)
{
    int found = 1;
    int bit = 0;
    switch (code) {
    case 0x90:
        bit = flags & 1;
        break;
    case 0x14:
        bit = flags & 2;
        break;
    case 0x91:
        bit = flags & 4;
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
