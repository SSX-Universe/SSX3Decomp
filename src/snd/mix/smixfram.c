#include "common.h"
#include "sndfilter.h"

INCLUDE_ASM("snd/mix/smixfram", MIX_getframe);
#ifdef SKIP_ASM
/* A software mixer voice, SNDMIXVOICE (sndfilter.h); only the members used here, with its PSP names. */
typedef struct {
    char Unknown00[0x44];
    int (*unpackgetframe)(int value);
    int pups;
    char Unknown4C[0x14];
} tUnknown515B40Entry;

int MIX_getframe(int entry)
{
    tUnknown515B40Entry* item = (tUnknown515B40Entry*)sndmix.smv + entry;
    if (item->unpackgetframe) {
        return item->unpackgetframe(item->pups);
    }
    return -1;
}
#endif
