#include "common.h"
#include "eekernel.h"

INCLUDE_ASM("_UnknownLib/func_003E3AD8", func_003E3AD8);
#ifdef SKIP_ASM
extern int D_00519C4C[];

int func_003E3AD8(void) {
    return iSignalSema(D_00519C4C[0]);
}
#endif
