#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5DF0", func_003C5DF0);
#ifdef SKIP_ASM
extern signed char D_0050AA5C[];

int func_003C5DF0(void) {
    return D_0050AA5C[0] == 1;
}
#endif
