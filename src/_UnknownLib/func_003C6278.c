#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C6278", SNDLINKI_init);
#ifdef SKIP_ASM
typedef struct Func003C6278Obj {
    /* 0x0 */ int unk0;
    /* 0x4 */ int unk4;
    /* 0x8 */ int unk8;
} Func003C6278Obj;

void SNDLINKI_init(Func003C6278Obj* obj) {
    obj->unk0 = 0;
    obj->unk4 = 0;
    obj->unk8 = 0;
}
#endif
