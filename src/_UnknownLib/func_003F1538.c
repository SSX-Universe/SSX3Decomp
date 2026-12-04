#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F1538", func_003F1538);
#ifdef SKIP_ASM
typedef struct Func003F1538Obj {
    /* 0x000 */ char unk000[0x40];
    /* 0x040 */ char unk040[0x100];
    /* 0x140 */ char unk140[1];
} Func003F1538Obj;

void func_003F1538(Func003F1538Obj* obj) {
    obj->unk040[0] = 0;
    obj->unk140[0] = 0;
}
#endif
