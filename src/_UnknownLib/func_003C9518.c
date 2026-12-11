#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9518", SFILTER_unpackgetframemtlf);
#ifdef SKIP_ASM
typedef struct Func003C9518Obj {
    /* 0x00 */ char unk00[0x20];
    /* 0x20 */ int unk20;
} Func003C9518Obj;

int SFILTER_unpackgetframemtlf(const Func003C9518Obj* obj) {
    return obj->unk20;
}
#endif
