#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E7F58", func_003E7F58);
#ifdef SKIP_ASM
typedef struct Func003E7F58Obj {
    /* 0x00 */ char unk00[0x18];
    /* 0x18 */ int unk18;
    /* 0x1C */ unsigned int unk1C;
    /* 0x20 */ int unk20;
} Func003E7F58Obj;

void func_003E7F58(Func003E7F58Obj* obj) {
    obj->unk18 = 0;
    obj->unk1C = 0xFFFFFFFF;
    obj->unk20 = 0;
}
#endif
