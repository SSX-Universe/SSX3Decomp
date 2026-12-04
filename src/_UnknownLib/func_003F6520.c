#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6520", func_003F6520);
#ifdef SKIP_ASM
typedef struct Func003F6520Data {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ unsigned char unk10[1];
} Func003F6520Data;

extern Func003F6520Data D_00525F80[];

int func_003F6520(int index) {
    return D_00525F80[0].unk10[index] != 0;
}
#endif
