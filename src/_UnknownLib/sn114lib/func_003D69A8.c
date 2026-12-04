#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D69A8", func_003D69A8);
#ifdef SKIP_ASM
typedef struct {
    unsigned short id;
    int value;
} UnkEntry_00450660;

extern UnkEntry_00450660 D_00450660[];

void func_003D69A8(void) {
    long i;

    for (i = 0; i < 8; i++) {
        D_00450660[(int)i].id = 0xFFFF;
        D_00450660[(int)i].value = 0;
    }
}
#endif
