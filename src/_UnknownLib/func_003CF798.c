#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF798", SFILTER_sourceinit);
#ifdef SKIP_ASM
typedef struct Func003CF798Obj {
    /* 0x00 */ void (*unk00)();
    /* 0x04 */ int unk04;
    /* 0x08 */ char unk08[0x14];
    /* 0x1C */ int unk1C;
} Func003CF798Obj;

extern void SFILTER_source();

void SFILTER_sourceinit(Func003CF798Obj* obj, int value) {
    obj->unk1C = value;
    obj->unk04 = 0;
    obj->unk00 = SFILTER_source;
}
#endif
