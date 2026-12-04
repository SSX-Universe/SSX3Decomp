#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF798", func_003CF798);
#ifdef SKIP_ASM
typedef struct Func003CF798Obj {
    /* 0x00 */ void (*unk00)();
    /* 0x04 */ int unk04;
    /* 0x08 */ char unk08[0x14];
    /* 0x1C */ int unk1C;
} Func003CF798Obj;

extern void func_003CF740();

void func_003CF798(Func003CF798Obj* obj, int value) {
    obj->unk1C = value;
    obj->unk04 = 0;
    obj->unk00 = func_003CF740;
}
#endif
