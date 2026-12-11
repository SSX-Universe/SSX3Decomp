#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9358", SFILTER_unpackgetframemtf);
#ifdef SKIP_ASM
typedef struct Func003C9358Obj {
    /* 0x00 */ char unk00[0x20];
    /* 0x20 */ int unk20;
} Func003C9358Obj;

int SFILTER_unpackgetframemtf(const Func003C9358Obj* obj) {
    return obj->unk20;
}
#endif
