#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5E08", func_003C5E08);
#ifdef SKIP_ASM
int SNDSYS_restore();
extern int D_0044E1C0[];

int func_003C5E08()
{
    SNDSYS_restore();
    D_0044E1C0[0] = 0;
    return 0;
}
#endif
