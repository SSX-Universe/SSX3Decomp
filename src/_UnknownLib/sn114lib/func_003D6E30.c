#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6E30", func_003D6E30);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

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
