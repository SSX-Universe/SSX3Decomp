#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1228", func_003B1228);
#ifdef SKIP_ASM
typedef struct {
    int Unknown0;
    int Unknown4;
    int Unknown8;
} tUnknown0050A088;

extern tUnknown0050A088* D_0050A088[];
void func_003B1290(int bits);

void func_003B1228(int value)
{
    tUnknown0050A088* state = D_0050A088[0];
    state->Unknown0 = value;
    state->Unknown8 = 0;
    state->Unknown4 = 0;
    func_003B1290(0);
}
#endif
