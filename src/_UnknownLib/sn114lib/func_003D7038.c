#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D7038", func_003D7038);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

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
