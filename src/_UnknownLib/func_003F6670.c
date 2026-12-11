#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6670", UsbKbdConvertRaw);
#ifdef SKIP_ASM
int func_0040D268(int shift, int arg1, int arg2, int key);

extern unsigned char _CharKeys[];

void UsbKbdConvertRaw(char* output, const int* flags, int shift, int key)
{
    unsigned int index = key - 0x54;
    if (index < 16) {
        if ((unsigned int)key < 0x59 || (flags[0] & 1)) {
            output[1] = _CharKeys[index];
        } else {
            output[1] = 0;
        }
    } else {
        int c = func_0040D268(shift, flags[1], flags[0], (unsigned short)key);
        if (c < 0x100) {
            output[1] = c;
        } else {
            output[1] = 0;
        }
    }
}
#endif
