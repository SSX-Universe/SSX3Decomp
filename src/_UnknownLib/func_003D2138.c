#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D2138", PATHI_eventqueuedaction);
#ifdef SKIP_ASM
typedef struct {
    char Unknown0[8];
    unsigned int Unknown8;
    char UnknownC[4];
} tUnknown003D2138Item;

typedef struct {
    char Unknown00[0xC];
    unsigned char Unknown0C;
    char Unknown0D;
    unsigned short Unknown0E;
    tUnknown003D2138Item Unknown10[1];
} tUnknown003D2138Group;

typedef struct {
    char Unknown00[0xDC];
    tUnknown003D2138Group* UnknownDC[16];
} tUnknown0044F420;

extern tUnknown0044F420* D_0044F420[];

int PATHI_eventqueuedaction(const tUnknown003D2138Group* match, int key)
{
    tUnknown0044F420* state = D_0044F420[0];
    int i;
    for (i = 0; i < 16; i++) {
        tUnknown003D2138Group* group = state->UnknownDC[i];
        if (group && group->Unknown0C == match->Unknown0C) {
            unsigned int j;
            for (j = 0; j < (group->Unknown0E & 0x3F); j++) {
                tUnknown003D2138Item* item = &group->Unknown10[j];
                if (((unsigned char*)item)[9] == key) {
                    return (item->Unknown8 >> 26) & 1;
                }
            }
        }
    }
    return 0;
}
#endif
