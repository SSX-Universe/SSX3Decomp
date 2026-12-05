#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6C60", func_003D6C60);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

void func_003D6C60(int count, UnkSlot_004A4824** table) {
    int i;

    D_004A4828 = count;
    D_004A4824 = table;
    if (table != 0) {
        for (i = 0; i < D_004A4828; i++) {
            D_004A4824[i] = 0;
        }
    }
}
#endif
