#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D9A40", func_003D9A40);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

void func_003D9A40(void) {
    int i;

    STATE.key = -1;
    STATE.value = 0;
    STATE.w8 = 0;
    for (i = 0; i < 8; i++) {
        STATE.records[i].w0 = 0;
        STATE.records[i].w4 = 0;
        STATE.records[i].b8 = 0;
        STATE.records[i].b9 = 0;
        STATE.records[i].bB = 0;
    }
    for (i = 0; i < 48; i++) {
        STATE.entries[i].a = -1;
        STATE.entries[i].b = -1;
        STATE.entries[i].c = 0;
        STATE.entries[i].d = 0;
    }
}
#endif
