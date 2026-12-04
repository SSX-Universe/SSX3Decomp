#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1258", func_003B1258);
#ifdef SKIP_ASM
typedef struct Func003B1258Obj {
    /* 0x0 */ int unk0;
    /* 0x4 */ unsigned int unk4;
} Func003B1258Obj;

extern Func003B1258Obj* D_0050A088[];

unsigned int func_003B1258(int bits) {
    return D_0050A088[0]->unk4 >> (32 - bits);
}
#endif
