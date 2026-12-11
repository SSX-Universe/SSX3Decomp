#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C95F0", SFILTER_unpackmtlfrestore);
#ifdef SKIP_ASM
typedef struct Func003C95F0Obj {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ void* unk1C;
} Func003C95F0Obj;

extern void func_003CD1D0(void* handle);

void SFILTER_unpackmtlfrestore(Func003C95F0Obj* obj) {
    if (obj->unk1C != 0) {
        func_003CD1D0(obj->unk1C);
    }
}
#endif
