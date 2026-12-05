#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6CF8", func_003D6CF8);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

int func_003D6CF8(int index, unsigned int value) {
    int result = 0;

    if (D_004A4824 != 0 && index >= 0) {
        UnkSlot_004A4824* slot = D_004A4824[index];
        if (slot->limit != 0xFFFF) {
            result = value < slot->limit;
        }
    }
    return result;
}
#endif
