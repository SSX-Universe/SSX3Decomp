#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F0800", func_003F0800);
#ifdef SKIP_ASM
typedef struct Func003F0800Obj {
    /* 0x00 */ char unk00[0x8];
    /* 0x08 */ int unk8;
} Func003F0800Obj;

int func_003F0800(const Func003F0800Obj* obj) {
    return obj->unk8;
}
#endif
