#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8148", MIX_setresamplequality);
#ifdef SKIP_ASM
extern char D_00515B4E[];

void MIX_setresamplequality(int value) {
    D_00515B4E[0] = value;
}
#endif
