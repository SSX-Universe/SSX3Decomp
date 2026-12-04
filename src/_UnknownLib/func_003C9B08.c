#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9B08", func_003C9B08);
#ifdef SKIP_ASM
typedef struct Func003C9B08Obj {
    /* 0x00 */ char unk00[0x20];
    /* 0x20 */ int unk20;
} Func003C9B08Obj;

int func_003C9B08(const Func003C9B08Obj* obj) {
    return obj->unk20;
}
#endif
