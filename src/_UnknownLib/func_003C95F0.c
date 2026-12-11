#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C95F0", SFILTER_unpackmtlfrestore);
#ifdef SKIP_ASM
typedef struct Func003C95F0Obj {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ void* unk1C;
} Func003C95F0Obj;

extern void __dl__Q23Snd10CMTBLKDecfPv(void* handle);

void SFILTER_unpackmtlfrestore(Func003C95F0Obj* obj) {
    if (obj->unk1C != 0) {
        __dl__Q23Snd10CMTBLKDecfPv(obj->unk1C);
    }
}
#endif
