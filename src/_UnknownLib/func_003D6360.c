#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D6360", func_003D6360);
#ifdef SKIP_ASM
typedef struct Func003D6360Obj {
    /* 0x00 */ char unk00[0x15];
    /* 0x15 */ signed char unk15;
    /* 0x16 */ signed char unk16;
} Func003D6360Obj;

void func_003D6360(Func003D6360Obj* obj, int value16, int unused, int value15) {
    obj->unk16 = value16;
    if (value15 >= 0) {
        obj->unk15 = value15;
    }
}
#endif
