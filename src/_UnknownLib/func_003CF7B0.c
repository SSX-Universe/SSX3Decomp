#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF7B0", SFILTER_nodeinit);
#ifdef SKIP_ASM
typedef struct Func003CF7B0Obj {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ int unk08;
    /* 0x0C */ int unk0C;
    /* 0x10 */ int unk10;
    /* 0x14 */ int unk14;
    /* 0x18 */ char unk18[3];
    /* 0x1B */ char unk1B;
    /* 0x1C */ int unk1C;
} Func003CF7B0Obj;

int SFILTER_nodeinit(Func003CF7B0Obj* obj) {
    obj->unk08 = 0;
    obj->unk0C = 0;
    obj->unk10 = 0;
    obj->unk14 = 0;
    obj->unk1B = 0;
    obj->unk1C = 0;
    return 0;
}
#endif
