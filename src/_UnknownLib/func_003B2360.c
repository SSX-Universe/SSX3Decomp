#include "common.h"

int Get_Bits(); // signature not known yet

INCLUDE_ASM("_UnknownLib/func_003B2360", marker_bit);
#ifdef SKIP_ASM
int marker_bit(void)
{
    return Get_Bits(1);
}
#endif
