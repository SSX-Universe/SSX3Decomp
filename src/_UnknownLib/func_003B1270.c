#include "common.h"

int Get_Bits(); // signature not known yet

INCLUDE_ASM("_UnknownLib/func_003B1270", Get_Bits1);
#ifdef SKIP_ASM
int Get_Bits1(void)
{
    return Get_Bits(1);
}
#endif
