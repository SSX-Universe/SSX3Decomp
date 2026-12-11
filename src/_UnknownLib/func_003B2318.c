#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B2318", extra_bit_information);
#ifdef SKIP_ASM
int Get_Bits1();
void Flush_Buffer(int bits);

// Skips bytes while Get_Bits1 is nonzero; returns how many.
int extra_bit_information()
{
    int count = 0;
    while (Get_Bits1()) {
        Flush_Buffer(8);
        count++;
    }
    return count;
}
#endif
