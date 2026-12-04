#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF298", func_003CF298);
#ifdef SKIP_ASM
typedef struct Func003CF298Obj {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ void* unk1C;
} Func003CF298Obj;

extern void func_003B5E98(void* handle);

void func_003CF298(Func003CF298Obj* obj) {
    if (obj->unk1C != 0) {
        func_003B5E98(obj->unk1C);
    }
}
#endif
