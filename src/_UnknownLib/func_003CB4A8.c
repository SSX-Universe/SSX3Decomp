#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CB4A8", SFILTER_clipsetlevel);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x20];
    short Unknown20[8];
    short Unknown30[8];
    short Unknown40[8];
} tUnknown003CB4A8;

void SFILTER_clipsetlevel(tUnknown003CB4A8* state, int value)
{
    int scaled = value * 32000 >> 15;
    int rest = 0x7FFF - scaled;
    int i;
    state->Unknown20[0] = scaled - 0x8000;
    state->Unknown30[0] = rest;
    state->Unknown40[0] = 0x3FDE00 / (short)rest;
    for (i = 1; i < 8; i++) {
        state->Unknown20[i] = state->Unknown20[0];
        state->Unknown30[i] = state->Unknown30[0];
        state->Unknown40[i] = state->Unknown40[0];
    }
}
#endif
