#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DA6B0", func_003DA6B0);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

void func_003DA6B0(UnkSlot_004A4824* s, int bit) {
    unsigned char* p = SLOT_DATA(s) + (bit / 8 + 1);
    *p &= ~(1 << (bit % 8));
}
#endif
