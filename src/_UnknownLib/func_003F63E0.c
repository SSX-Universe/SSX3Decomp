#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F63E0", func_003F63E0);
#ifdef SKIP_ASM
extern int D_00526038[];

void func_003F63E0(int value) {
    D_00526038[0] = value;
}
#endif
