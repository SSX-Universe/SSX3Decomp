#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CD190", func_003CD190);
#ifdef SKIP_ASM
typedef struct Func003CD190Obj {
    /* 0x00 */ char unk00[0x98];
    /* 0x98 */ float unk98;
    /* 0x9C */ float unk9C;
} Func003CD190Obj;

void func_003CD190(Func003CD190Obj* obj, const float* xy) {
    obj->unk98 = xy[0];
    obj->unk9C = xy[1];
}
#endif
