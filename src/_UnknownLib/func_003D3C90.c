#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D3C90", PATHI_routenode);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x34];
    int* Unknown34;
    short* Unknown38;
    char Unknown3C[0xC];
    int* Unknown48;
} tUnknown0044F420;

extern tUnknown0044F420* D_0044F420[];

// Maps a value through the entry's list of (from, to) pairs.
int PATHI_routenode(int index, int value)
{
    tUnknown0044F420* state;
    int list;
    if (index < 0) {
        return value;
    }
    state = D_0044F420[0];
    list = *(unsigned char*)(state->Unknown34 + state->Unknown38[index] + 1);
    if (!list) {
        return value;
    }
    {
        int start = state->Unknown48[list - 1];
        int count = state->Unknown48[list] - start;
        int* pairs = state->Unknown34 + start;
        int i;
        for (i = 0; i < count; i++) {
            int pair = pairs[i];
            if (value == pair >> 16) {
                value = pair & 0xFFFF;
            }
        }
    }
    return value;
}
#endif
