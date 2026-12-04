#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CBC00", func_003CBC00);
#ifdef SKIP_ASM
extern int D_00515B54[];

void func_003CBC00(int value) {
    D_00515B54[0] = value;
}
#endif
