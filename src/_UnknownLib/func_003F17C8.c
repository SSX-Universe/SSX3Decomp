#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F17C8", func_003F17C8);
#ifdef SKIP_ASM
typedef struct Func003F17C8Obj {
    /* 0x000 */ char unk000[0x4AC];
    /* 0x4AC */ int unk4AC;
    /* 0x4B0 */ int unk4B0;
} Func003F17C8Obj;

void func_003F17C8(Func003F17C8Obj* obj, int value4B0, int value4AC) {
    obj->unk4B0 = value4B0;
    obj->unk4AC = value4AC;
}
#endif
