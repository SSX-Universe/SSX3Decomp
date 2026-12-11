#include "common.h"
#include "sndfilter.h"

INCLUDE_ASM("_UnknownLib/func_003C8EC0", MIX_filterremove);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x40];
    SFILTERNODE* Unknown40; // head of the filter chain
    char Unknown44[0x1C];
} tUnknownVoice; // 0x60

extern tUnknownVoice* D_00515D1C; // the mixer's voices
void SFILTER_remove(SFILTERNODE** head, SFILTERNODE* filter);
void SNDMEMI_free__FPv(void* ptr);

// Removes the filter of the given order from a voice's chain: runs its callback, unlinks it and frees it. The chain
// must not be empty.
void MIX_filterremove(int voice, int order)
{
    tUnknownVoice* item;
    SFILTERNODE* filter;

    item = &D_00515D1C[voice];
    filter = item->Unknown40;
    do {
        if (filter->priority == order) {
            if (filter->restorefn != 0) {
                filter->restorefn(filter);
            }
            SFILTER_remove(&item->Unknown40, filter);
            SNDMEMI_free__FPv(filter);
            return;
        }
        filter = filter->pfnnext;
    } while (filter != 0);
}
#endif
