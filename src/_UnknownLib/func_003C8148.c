#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8148", func_003C8148);
#ifdef SKIP_ASM
extern char D_00515B4E[];

void func_003C8148(int value) {
    D_00515B4E[0] = value;
}
#endif
