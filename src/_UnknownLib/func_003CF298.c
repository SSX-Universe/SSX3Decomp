#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF298", SFILTER_mixerrestore);
#ifdef SKIP_ASM
typedef struct Func003CF298Obj {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ void* unk1C;
} Func003CF298Obj;

extern void SNDMEMI_free__FPv(void* handle);

void SFILTER_mixerrestore(Func003CF298Obj* obj) {
    if (obj->unk1C != 0) {
        SNDMEMI_free__FPv(obj->unk1C);
    }
}
#endif
