#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C99F8", SFILTER_unpackfgetframe);
#ifdef SKIP_ASM
typedef struct Func003C99F8Obj {
    /* 0x00 */ char unk00[0x20];
    /* 0x20 */ int unk20;
} Func003C99F8Obj;

int SFILTER_unpackfgetframe(const Func003C99F8Obj* obj) {
    return obj->unk20;
}
#endif
