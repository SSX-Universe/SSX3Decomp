#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6CC0", func_003D6CC0);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

UnkSlot_004A4824* func_003D6CC0(int index) {
    UnkSlot_004A4824* result = 0;

    if (D_004A4820 == SN114LIB_INIT_MAGIC && D_004A4824 != 0) {
        result = D_004A4824[index];
    }
    return result;
}
#endif
