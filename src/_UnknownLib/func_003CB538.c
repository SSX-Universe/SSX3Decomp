#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CB538", func_003CB538);
#ifdef SKIP_ASM
typedef struct Func003CB538Obj {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ int unk1C;
} Func003CB538Obj;

void func_003CB538(Func003CB538Obj* obj, int value) {
    obj->unk1C = value;
}
#endif
