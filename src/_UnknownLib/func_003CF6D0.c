#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF6D0", SFILTER_splitterrestore);
#ifdef SKIP_ASM
typedef struct Func003CF6D0Obj {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ void* unk1C;
} Func003CF6D0Obj;

extern void SNDMEMI_free__FPv(void* handle);

void SFILTER_splitterrestore(Func003CF6D0Obj* obj) {
    if (obj->unk1C != 0) {
        SNDMEMI_free__FPv(obj->unk1C);
    }
}
#endif
