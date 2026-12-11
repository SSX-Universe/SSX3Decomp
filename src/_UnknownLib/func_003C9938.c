#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9938", SFILTER_unpackmtpfrestore);
#ifdef SKIP_ASM
typedef struct Func003C9938Obj {
    /* 0x00 */ char unk00[0x34];
    /* 0x34 */ void* unk34;
} Func003C9938Obj;

extern void func_003CD1D0(void* handle);

void SFILTER_unpackmtpfrestore(Func003C9938Obj* obj) {
    if (obj->unk34 != 0) {
        func_003CD1D0(obj->unk34);
    }
}
#endif
