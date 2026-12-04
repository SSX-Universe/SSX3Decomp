#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DB978", func_003DB978);
#ifdef SKIP_ASM
typedef struct Func003DB978Obj {
    /* 0x0 */ int unk0;
    /* 0x4 */ int unk4;
    /* 0x8 */ int unk8;
    /* 0xC */ unsigned char unkC;
    /* 0xD */ unsigned char unkD;
    /* 0xE */ unsigned char unkE;
    /* 0xF */ unsigned char unkF;
} Func003DB978Obj;

void func_003DB978(Func003DB978Obj* obj) {
    obj->unk4 = -1;
    obj->unk0 = 0;
    obj->unk8 = 0;
    obj->unkC = 0xFF;
    obj->unkD = 0xFF;
    obj->unkE = 0xFF;
    obj->unkF = 0xFF;
}
#endif
