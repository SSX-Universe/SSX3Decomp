#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D7038", func_003D7038);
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

void func_003D7038(UnkSlot_004A4824* slot) {
    unsigned char* data = SLOT_DATA(slot);
    int n;
    int i;

    if (data[0] != 0) {
        n = (slot->width + 7) / 8;
        for (i = 1; i <= n; i++) {
            data[i] = 0;
        }
    }
}
#endif
