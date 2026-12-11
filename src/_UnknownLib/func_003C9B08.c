#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9B08", SFILTER_unpacklfgetframe);
#ifdef SKIP_ASM
typedef struct Func003C9B08Obj {
    /* 0x00 */ char unk00[0x20];
    /* 0x20 */ int unk20;
} Func003C9B08Obj;

int SFILTER_unpacklfgetframe(const Func003C9B08Obj* obj) {
    return obj->unk20;
}
#endif
