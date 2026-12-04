#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C99F8", func_003C99F8);
#ifdef SKIP_ASM
typedef struct Func003C99F8Obj {
    /* 0x00 */ char unk00[0x20];
    /* 0x20 */ int unk20;
} Func003C99F8Obj;

int func_003C99F8(const Func003C99F8Obj* obj) {
    return obj->unk20;
}
#endif
