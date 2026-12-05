#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6DB8", func_003D6DB8);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

int func_003D6DB8(unsigned short id, unsigned short subId) {
    short i;

    if (D_004A4824 != 0) {
        for (i = 0; i < D_004A4828; i++) {
            if (D_004A4824[i] != 0 && D_004A4824[i]->id == id && D_004A4824[i]->subId == subId) {
                return i;
            }
        }
    }
    return -1;
}
#endif
