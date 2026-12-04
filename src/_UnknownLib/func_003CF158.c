#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF158", func_003CF158);
#ifdef SKIP_ASM
typedef struct Func003CF158Obj {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ float unk1C;
} Func003CF158Obj;

void func_003CF158(Func003CF158Obj* obj, const int* value) {
    obj->unk1C = *value * (1.0f / 256.0f);
}
#endif
