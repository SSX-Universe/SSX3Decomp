#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CCF40", func_003CCF40);
#ifdef SKIP_ASM
typedef struct Func003CCF40Obj {
    /* 0x00 */ int unk00;
    /* 0x04 */ int unk04;
    /* 0x08 */ int unk08;
    /* 0x0C */ int unk0C;
    /* 0x10 */ char unk10[0x88];
    /* 0x98 */ int unk98;
    /* 0x9C */ int unk9C;
} Func003CCF40Obj;

Func003CCF40Obj* func_003CCF40(Func003CCF40Obj* obj) {
    obj->unk0C = 0;
    obj->unk08 = 0;
    obj->unk04 = 0;
    obj->unk98 = 0;
    obj->unk9C = 0;
    return obj;
}
#endif
