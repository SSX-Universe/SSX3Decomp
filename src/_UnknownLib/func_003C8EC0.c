#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8EC0", MIX_filterremove);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct tUnknownFilter tUnknownFilter;
struct tUnknownFilter {
    char Unknown00[0x4];
    void (*Unknown04)(tUnknownFilter* filter); // run before the filter is unlinked
    tUnknownFilter* Unknown08;                 // the next filter in the voice's chain
    char Unknown0C[0xC];
    unsigned short Unknown18;                  // the order it was added with
};

typedef struct {
    char Unknown00[0x40];
    tUnknownFilter* Unknown40; // head of the filter chain
    char Unknown44[0x1C];
} tUnknownVoice; // 0x60

extern tUnknownVoice* D_00515D1C; // the mixer's voices
void SFILTER_remove(tUnknownFilter** head, tUnknownFilter* filter);
void SNDMEMI_free__FPv(void* ptr);

// Removes the filter of the given order from a voice's chain: runs its callback, unlinks it and frees it. The chain
// must not be empty.
void MIX_filterremove(int voice, int order)
{
    tUnknownVoice* item;
    tUnknownFilter* filter;

    item = &D_00515D1C[voice];
    filter = item->Unknown40;
    do {
        if (filter->Unknown18 == order) {
            if (filter->Unknown04 != 0) {
                filter->Unknown04(filter);
            }
            SFILTER_remove(&item->Unknown40, filter);
            SNDMEMI_free__FPv(filter);
            return;
        }
        filter = filter->Unknown08;
    } while (filter != 0);
}
#endif
