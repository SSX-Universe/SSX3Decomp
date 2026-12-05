#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6F80", func_003D6F80);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

void func_003D6F80(UnkSlot_004A4824* slot) {
    unsigned char* data = SLOT_DATA(slot);
    int n = data[0];
    int width;
    unsigned int r;
    unsigned int first;
    unsigned int bit;
    int remaining;
    unsigned char* p;

    if (n > 0) {
        width = slot->width;
        r = (unsigned int)D_004A4834 % n;
        first = r * width / n;
        remaining = (r + 1) * width / n - first;
        bit = first & 7;
        p = data + (first >> 3) + 1;
        if (remaining > 0) {
            do {
                *p |= 1 << bit;
                bit++;
                if (bit == 8) {
                    bit = 0;
                    p++;
                }
            } while (--remaining != 0);
        }
    }
}
#endif
