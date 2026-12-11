#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9010", SFILTER_release);
#ifdef SKIP_ASM
typedef struct Func003C9010Obj {
    /* 0x0 */ int unk0;
    /* 0x4 */ void (*unk4)(void);
} Func003C9010Obj;

int SFILTER_release(Func003C9010Obj* obj) {
    if (obj->unk4 != 0) {
        obj->unk4();
    }
    return 0;
}
#endif
