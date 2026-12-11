#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CBC00", MIX_setfxdest);
#ifdef SKIP_ASM
extern int D_00515B54[];

void MIX_setfxdest(int value) {
    D_00515B54[0] = value;
}
#endif
