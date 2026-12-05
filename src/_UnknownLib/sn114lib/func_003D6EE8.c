#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6EE8", func_003D6EE8);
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

void func_003D6EE8(UnkSlot_004A4824* slot, int value) {
    unsigned int count = slot->count;
    int skip = 0;
    unsigned char* data;
    unsigned char* ring;
    unsigned char pos;

    if (count != 0) {
        data = SLOT_DATA(slot);
        if (slot->flags & 0x80) {
            skip = (slot->width + 7) / 8 + 1;
        }
        ring = data + skip;
        pos = ring[0];
        if (pos < count) {
            ring[pos + 1] = value;
        }
        pos++;
        if (!(pos < (unsigned int)slot->count)) {
            pos = 0;
        }
        ring[0] = pos;
    }
}
#endif
