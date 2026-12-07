#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B82B8", func_003B82B8);
#ifdef SKIP_ASM
typedef struct {
    short Unknown00;
    int Unknown04;
    int Unknown08;
} tUnknown003B8218;

int func_003B8290(int mask);
tUnknown003B8218* func_003B8218(int base, int bit);
int func_003C36A8(int base, int bit);
void func_003B83A0(int mask, int value);

int func_003B82B8(int mask, int value, int first, int second, int third)
{
    int bits;
    int bit;
    int base;
    if (!(mask & 0x1F8)) {
        mask |= 0x1F8;
    }
    bits = func_003B8290(mask);
    bit = 4;
    base = mask & ~0x1F8;
    while (bits) {
        if (bit & bits) {
            tUnknown003B8218* entry = func_003B8218(base, bit);
            entry->Unknown00 = first;
            entry->Unknown04 = second;
            entry->Unknown08 = third;
            func_003C36A8(base, bit);
            bits &= ~bit;
        }
        bit <<= 1;
    }
    func_003B83A0(mask, first ? value : 0);
    return 0;
}
#endif
