#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E8FB8", func_003E8FB8);
#ifdef SKIP_ASM
typedef struct Func003E8FB8Obj {
    /* 0x0 */ char unk0[8];
    /* 0x8 */ unsigned int unk8;
} Func003E8FB8Obj;

unsigned int func_003E8FB8(Func003E8FB8Obj* obj) {
    unsigned int bits = obj->unk8;
    unsigned int rest = bits & (bits - 1);
    obj->unk8 = rest;
    return bits ^ rest;
}
#endif
