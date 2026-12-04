#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CE0D8", func_003CE0D8);
#ifdef SKIP_ASM
typedef struct Func003CE0D8Obj {
    /* 0x000 */ char unk000[0xD64];
    /* 0xD64 */ int unkD64;
} Func003CE0D8Obj;

void func_003CE0D8(Func003CE0D8Obj* obj, int value) {
    obj->unkD64 = value;
}
#endif
