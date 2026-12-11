#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9FF8", SFILTER_unpackgetframexaf);
#ifdef SKIP_ASM
typedef struct Func003C9FF8Obj {
    /* 0x00 */ char unk00[0x28];
    /* 0x28 */ int unk28;
} Func003C9FF8Obj;

int SFILTER_unpackgetframexaf(const Func003C9FF8Obj* obj) {
    return obj->unk28;
}
#endif
