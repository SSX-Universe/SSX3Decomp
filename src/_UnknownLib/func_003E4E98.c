#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E4E98", func_003E4E98);
#ifdef SKIP_ASM
extern volatile int D_00450DCC[];

int func_003E4E98(void) {
    return D_00450DCC[0];
}
#endif
