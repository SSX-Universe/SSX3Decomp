#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E8AF8", func_003E8AF8);
#ifdef SKIP_ASM
typedef struct Func003E8AF8Obj {
    /* 0x000 */ char unk000[0x2CC];
    /* 0x2CC */ int unk2CC;
} Func003E8AF8Obj;

void func_003E8AF8(Func003E8AF8Obj* obj, int tag) {
    if (tag == 'play') {
        obj->unk2CC = 0;
    }
}
#endif
