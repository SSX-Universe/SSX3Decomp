#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6D50", func_003D6D50);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

int func_003D6D50(unsigned short id) {
    short i;

    if (D_004A4824 != 0) {
        for (i = 0; i < D_004A4828; i++) {
            if (D_004A4824[i] != 0 && D_004A4824[i]->id == id) {
                return i;
            }
        }
    }
    return -1;
}
#endif
