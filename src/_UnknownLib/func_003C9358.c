#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9358", func_003C9358);
#ifdef SKIP_ASM
typedef struct Func003C9358Obj {
    /* 0x00 */ char unk00[0x20];
    /* 0x20 */ int unk20;
} Func003C9358Obj;

int func_003C9358(const Func003C9358Obj* obj) {
    return obj->unk20;
}
#endif
