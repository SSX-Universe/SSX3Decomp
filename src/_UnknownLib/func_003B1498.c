#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1498", next_start_code);
#ifdef SKIP_ASM
typedef struct {
    int Unknown0;
    int Unknown4;
    int Unknown8;
} tUnknown0050A088;

extern tUnknown0050A088* D_0050A088[];
unsigned int Show_Bits(int bits);
void Flush_Buffer(int bits);

// Aligns to a byte and skips bytes until the next 24 bits are 1.
void next_start_code()
{
    Flush_Buffer(D_0050A088[0]->Unknown8 & 7);
    while (Show_Bits(24) != 1) {
        Flush_Buffer(8);
    }
}
#endif
