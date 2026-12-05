#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6EE8", func_003D6EE8);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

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
