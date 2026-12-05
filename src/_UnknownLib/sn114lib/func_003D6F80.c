#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6F80", func_003D6F80);
#ifdef SKIP_ASM
/* Local until sn114lib.h (#4070) lands. */
typedef struct {
    unsigned short id;    /* 0x0 */
    unsigned short subId; /* 0x2 */
    unsigned char flags;  /* 0x4: low nibble = extra word count, 0x80 = has bitmap */
    unsigned char width;  /* 0x5 */
    unsigned char count;  /* 0x6 */
} UnkSlot_004A4824;

/* Variable-length data after the slot header. */
#define SLOT_DATA(s) ((unsigned char*)(s) + (((s)->width * (((s)->flags & 0xF) + 2) + 15) & 0x3FFC) + ((s)->flags & 0xF) * 4)

extern int D_004A4834; /* gp+0x1744 */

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
