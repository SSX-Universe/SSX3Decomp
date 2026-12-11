#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CA5E8", SFILTER_unpackxapfrestore);
#ifdef SKIP_ASM
typedef struct Func003CA5E8Obj {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ void* unk1C;
} Func003CA5E8Obj;

extern void func_003CCF18(void* handle);

void SFILTER_unpackxapfrestore(Func003CA5E8Obj* obj) {
    if (obj->unk1C != 0) {
        func_003CCF18(obj->unk1C);
    }
}
#endif
