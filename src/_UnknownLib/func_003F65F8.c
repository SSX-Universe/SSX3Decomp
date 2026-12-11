#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F65F8", UsbKbdKeyToAscii);
#ifdef SKIP_ASM
short* UsbKbdShiftEntry(unsigned int code);

extern short _CharMap1[];
extern short _CharMap3[];

void UsbKbdKeyToAscii(char* output, const int* flags, int shift, int key)
{
    short* entry;
    unsigned int index;
    if ((*flags & 1) && (index = key - 0x59) < 11) {
        entry = &_CharMap3[index];
    } else if (!shift) {
        entry = &_CharMap1[key];
    } else {
        entry = UsbKbdShiftEntry(key);
    }
    *output = ((const char*)entry)[1];
}
#endif
