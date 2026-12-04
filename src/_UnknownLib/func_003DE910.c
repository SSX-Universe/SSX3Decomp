#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003DE910", func_003DE910);
#ifdef SKIP_ASM
typedef struct Func003DE910Data {
    /* 0x0 */ int unk0;
    /* 0x4 */ int unk4;
    /* 0x8 */ int unk8;
} Func003DE910Data;

extern Func003DE910Data D_00450C10[];

void func_003DE910(int value4, int value8) {
    D_00450C10[0].unk4 = value4;
    D_00450C10[0].unk8 = value8;
}
#endif
