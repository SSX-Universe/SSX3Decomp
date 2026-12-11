#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5DF0", SNDSYS_isinitialized);
#ifdef SKIP_ASM
extern signed char D_0050AA5C[];

int SNDSYS_isinitialized(void) {
    return D_0050AA5C[0] == 1;
}
#endif
