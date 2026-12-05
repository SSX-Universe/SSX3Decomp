#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D66F0", func_003D66F0);
#ifdef SKIP_ASM
typedef struct {
    int key;
    int value;
} UnkPair_0044FFB8;

extern UnkPair_0044FFB8 D_0044FFB8[];

int func_003D66F0(int key, int value) {
    int i;

    if (key == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        if (D_0044FFB8[i].key == key && D_0044FFB8[i].value == value) {
            D_0044FFB8[i].key = 0;
            return 1;
        }
    }
    return 0;
}
#endif
