#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B82B8", SNDI_fxrestore);
#ifdef SKIP_ASM
typedef struct {
    short Unknown00;
    int Unknown04;
    int Unknown08;
} tUnknown003B8218;

int SNDI_fxbusflags(int mask);
tUnknown003B8218* SNDI_fxlevelentry(int base, int bit);
int SNDDRV_resetfx(int base, int bit);
void SNDI_fxbuslevel(int mask, int value);

int SNDI_fxrestore(int mask, int value, int first, int second, int third)
{
    int bits;
    int bit;
    int base;
    if (!(mask & 0x1F8)) {
        mask |= 0x1F8;
    }
    bits = SNDI_fxbusflags(mask);
    bit = 4;
    base = mask & ~0x1F8;
    while (bits) {
        if (bit & bits) {
            tUnknown003B8218* entry = SNDI_fxlevelentry(base, bit);
            entry->Unknown00 = first;
            entry->Unknown04 = second;
            entry->Unknown08 = third;
            SNDDRV_resetfx(base, bit);
            bits &= ~bit;
        }
        bit <<= 1;
    }
    SNDI_fxbuslevel(mask, first ? value : 0);
    return 0;
}
#endif
