#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CA358", SFILTER_unpackgetframexalf);
#ifdef SKIP_ASM
typedef struct Func003CA358Obj {
    /* 0x00 */ char unk00[0x20];
    /* 0x20 */ int unk20;
} Func003CA358Obj;

int SFILTER_unpackgetframexalf(const Func003CA358Obj* obj) {
    return obj->unk20;
}
#endif
