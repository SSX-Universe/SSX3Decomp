#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CB528", func_003CB528);
#ifdef SKIP_ASM
typedef struct Func003CB528Obj {
    /* 0x0 */ void (*unk0)();
} Func003CB528Obj;

extern void func_003CB328();

void func_003CB528(Func003CB528Obj* obj) {
    obj->unk0 = func_003CB328;
}
#endif
