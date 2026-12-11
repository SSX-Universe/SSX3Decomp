#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF128", SFILTER_amplfinit);
#ifdef SKIP_ASM
typedef struct Func003CF128Obj {
    /* 0x00 */ void (*unk00)();
    /* 0x04 */ int unk04;
    /* 0x08 */ int unk08;
    /* 0x0C */ int unk0C;
    /* 0x10 */ int unk10;
    /* 0x14 */ int unk14;
    /* 0x18 */ char unk18[3];
    /* 0x1B */ char unk1B;
    /* 0x1C */ int unk1C;
} Func003CF128Obj;

extern void SFILTER_amplf();

int SFILTER_amplfinit(Func003CF128Obj* obj) {
    obj->unk08 = 0;
    obj->unk00 = SFILTER_amplf;
    obj->unk0C = 0;
    obj->unk10 = 0;
    obj->unk14 = 0;
    obj->unk1B = 0;
    obj->unk04 = 0;
    obj->unk1C = 0;
    return 0;
}
#endif
