#include "common.h"

INCLUDE_ASM("snd/mix/smixfram", MIX_getframe);
#ifdef SKIP_ASM
/* A software mixer voice, SNDMIXVOICE (sndfilter.h); only the members used here, with its PSP names. */
typedef struct {
    char Unknown00[0x44];
    int (*unpackgetframe)(int value);
    int pups;
    char Unknown4C[0x14];
} tUnknown515B40Entry;

extern tUnknown515B40Entry* D_00515D1C[];

int MIX_getframe(int entry)
{
    tUnknown515B40Entry* item = D_00515D1C[0] + entry;
    if (item->unpackgetframe) {
        return item->unpackgetframe(item->pups);
    }
    return -1;
}
#endif
