#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C93F8", SFILTER_unpackmtfrestore);
#ifdef SKIP_ASM
typedef struct Func003C93F8Obj {
    /* 0x00 */ char unk00[0x28];
    /* 0x28 */ void* unk28;
} Func003C93F8Obj;

extern void func_003CD1D0(void* handle);

void SFILTER_unpackmtfrestore(Func003C93F8Obj* obj) {
    if (obj->unk28 != 0) {
        func_003CD1D0(obj->unk28);
    }
}
#endif
