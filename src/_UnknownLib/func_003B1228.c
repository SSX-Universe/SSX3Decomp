#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1228", Initialize_Buffer);
#ifdef SKIP_ASM
typedef struct {
    int Unknown0;
    int Unknown4;
    int Unknown8;
} tUnknown0050A088;

extern tUnknown0050A088* D_0050A088[];
void Flush_Buffer(int bits);

void Initialize_Buffer(int value)
{
    tUnknown0050A088* state = D_0050A088[0];
    state->Unknown0 = value;
    state->Unknown8 = 0;
    state->Unknown4 = 0;
    Flush_Buffer(0);
}
#endif
