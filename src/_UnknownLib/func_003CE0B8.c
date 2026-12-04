#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CE0B8", func_003CE0B8);
#ifdef SKIP_ASM
typedef struct Func003CE0B8Obj {
    /* 0x000 */ int unk000;
    /* 0x004 */ int unk004;
    /* 0x008 */ char unk008[0xD3C];
    /* 0xD44 */ int unkD44;
    /* 0xD48 */ char unkD48[0x14];
    /* 0xD5C */ int unkD5C;
} Func003CE0B8Obj;

void func_003CE0B8(Func003CE0B8Obj* obj, const int* values) {
    obj->unk004 = values[0];
    obj->unkD5C = values[2];
    obj->unkD44 = values[1];
}
#endif
