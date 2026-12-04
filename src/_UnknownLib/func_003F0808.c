#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F0808", func_003F0808);
#ifdef SKIP_ASM
typedef struct Func003F0808Obj {
    /* 0x000 */ char unk000[0x504];
    /* 0x504 */ int unk504;
    /* 0x508 */ int unk508;
} Func003F0808Obj;

void func_003F0808(Func003F0808Obj* obj, int value504, int value508) {
    obj->unk504 = value504;
    obj->unk508 = value508;
}
#endif
