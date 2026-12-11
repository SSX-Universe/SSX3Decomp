#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B13A8", Get_Bits32);
#ifdef SKIP_ASM
unsigned int Show_Bits(int bits);
void Flush_Buffer32();

unsigned int Get_Bits32()
{
    unsigned int value = Show_Bits(32);
    Flush_Buffer32();
    return value;
}
#endif
