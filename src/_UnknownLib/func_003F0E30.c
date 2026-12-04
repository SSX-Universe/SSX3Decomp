#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F0E30", func_003F0E30);
#ifdef SKIP_ASM
typedef struct Func003F0E30Obj {
    /* 0x00 */ char unk00[0x4A8];
    /* 0x4A8 */ int unk4A8;
} Func003F0E30Obj;

int func_003F0E30(const Func003F0E30Obj* obj) {
    return obj->unk4A8;
}
#endif
