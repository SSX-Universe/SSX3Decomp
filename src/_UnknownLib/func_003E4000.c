#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E4000", func_003E4000);
#ifdef SKIP_ASM
extern int D_00519C40[];
void func_003E3D78();

int func_003E4000()
{
    if ((D_00519C40[0] & 6) == 6) {
        D_00519C40[0] &= ~6;
        func_003E3D78();
    }
    return 0;
}
#endif
