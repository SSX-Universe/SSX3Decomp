#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DA3A8", func_003DA3A8);
#ifdef SKIP_ASM
typedef struct Func003DA3A8Obj {
    /* 0x0 */ char unk0[8];
    /* 0x8 */ unsigned char unk8;
    /* 0x9 */ unsigned char unk9;
} Func003DA3A8Obj;

void func_003DA3A8(const Func003DA3A8Obj* obj, int* out8, int* out9) {
    *out8 = obj->unk8;
    *out9 = obj->unk9;
}
#endif
