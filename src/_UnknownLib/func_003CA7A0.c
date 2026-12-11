#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CA7A0", SFILTER_ft16init);
#ifdef SKIP_ASM
typedef struct Func003CA7A0Obj {
    /* 0x0 */ void (*unk0)();
    /* 0x4 */ int unk4;
} Func003CA7A0Obj;

extern void SFILTER_ft16();

void SFILTER_ft16init(Func003CA7A0Obj* obj) {
    obj->unk4 = 0;
    obj->unk0 = SFILTER_ft16;
}
#endif
