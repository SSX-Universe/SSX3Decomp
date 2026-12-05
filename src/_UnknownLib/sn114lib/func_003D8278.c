#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D8278", func_003D8278);
#ifdef SKIP_ASM
typedef struct {
    void* bank;
    int value;
} UnkBankEntry;

extern UnkBankEntry D_0044FFB8[];

void func_003D8278(void) {
    int i;

    for (i = 0; i < 8; i++) {
        D_0044FFB8[i].bank = 0;
        D_0044FFB8[i].value = 0;
    }
}
#endif
