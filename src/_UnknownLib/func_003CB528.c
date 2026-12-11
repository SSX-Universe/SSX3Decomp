#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CB528", SFILTER_clipinit);
#ifdef SKIP_ASM
typedef struct Func003CB528Obj {
    /* 0x0 */ void (*unk0)();
} Func003CB528Obj;

extern void SFILTER_clip();

void SFILTER_clipinit(Func003CB528Obj* obj) {
    obj->unk0 = SFILTER_clip;
}
#endif
