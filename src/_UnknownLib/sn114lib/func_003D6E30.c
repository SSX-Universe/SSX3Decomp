#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6E30", func_003D6E30);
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

int func_003D6E30(UnkSlot_004A4824* slot, int value) {
    int count = slot->count;
    int result = 0;
    int skip;
    int idx;
    int i;
    unsigned char* data;
    unsigned char* ring;

    if (count > 0) {
        data = SLOT_DATA(slot);
        skip = 0;
        if (slot->flags & 0x80) {
            skip = (slot->width + 7) / 8 + 1;
        }
        ring = data + skip;
        i = 0;
        idx = ring[0];
        idx--;
        ring++;
        do {
            if (idx < 0) {
                idx = count - 1;
            }
            if (ring[idx] == value) {
                result = i + 1;
                break;
            }
            i++;
            idx--;
        } while (i < count);
    }
    return result;
}
#endif
