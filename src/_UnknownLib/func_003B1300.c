#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1300", Get_Bits);
#ifdef SKIP_ASM
unsigned int Show_Bits(int bits);
void Flush_Buffer(int bits);

// Reads the next bits and moves past them.
int Get_Bits(int bits)
{
    int value = Show_Bits(bits);
    Flush_Buffer(bits);
    return value;
}
#endif
