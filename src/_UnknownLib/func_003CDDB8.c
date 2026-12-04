#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CDDB8", func_003CDDB8);
#ifdef SKIP_ASM
typedef struct Func003CDDB8Obj {
    /* 0x000 */ char unk000[0xD44];
    /* 0xD44 */ int unkD44;
    /* 0xD48 */ char unkD48[8];
    /* 0xD50 */ short unkD50;
    /* 0xD52 */ short unkD52;
    /* 0xD54 */ int unkD54;
    /* 0xD58 */ int unkD58;
    /* 0xD5C */ int unkD5C;
    /* 0xD60 */ int unkD60;
    /* 0xD64 */ int unkD64;
} Func003CDDB8Obj;

Func003CDDB8Obj* func_003CDDB8(Func003CDDB8Obj* obj) {
    obj->unkD44 = 0;
    obj->unkD64 = 1;
    obj->unkD54 = 0;
    obj->unkD58 = 0;
    obj->unkD50 = 0;
    obj->unkD52 = 0;
    obj->unkD5C = 0;
    obj->unkD60 = 0;
    return obj;
}
#endif
