#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F65F8", func_003F65F8);
#ifdef SKIP_ASM
short* func_003F65A0(unsigned int code);

extern short D_00451350[];
extern short D_00451420[];

void func_003F65F8(char* output, const int* flags, int shift, int key)
{
    short* entry;
    unsigned int index;
    if ((*flags & 1) && (index = key - 0x59) < 11) {
        entry = &D_00451420[index];
    } else if (!shift) {
        entry = &D_00451350[key];
    } else {
        entry = func_003F65A0(key);
    }
    *output = ((const char*)entry)[1];
}
#endif
