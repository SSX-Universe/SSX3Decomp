#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CA360", SFILTER_unpackxalfrestore);
#ifdef SKIP_ASM
typedef struct Func003CA360Obj {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ void* unk1C;
} Func003CA360Obj;

extern void __dl__Q23Snd12CEAXABLKDecfPv(void* handle);

void SFILTER_unpackxalfrestore(Func003CA360Obj* obj) {
    if (obj->unk1C != 0) {
        __dl__Q23Snd12CEAXABLKDecfPv(obj->unk1C);
    }
}
#endif
