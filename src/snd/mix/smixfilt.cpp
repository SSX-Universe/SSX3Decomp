// The mixer's custom filters (PSP map libsndd.a smixfilt.c.obj; MOH, GoldenEye and NASCAR list smixfilt.c; MOH has
// MIX_filteradd plain).
#include "common.h"
#include "snd.h"

// A filter descriptor (the PSP's SNDFILTERDEF; names unknown).
struct SNDFILTERDEF {
    int Unknown00;            // passed to the init function
    int Unknown04;            // the size of the filter state
    unsigned short Unknown08; // the priority
    short Unknown0A;
    int (*Unknown0C)(void* state, int param, int channel); // init
    SFILTERFN Unknown10;        // process
    SFILTERRESTOREFN Unknown14; // release
};

INCLUDE_ASM("snd/mix/smixfilt", MIX_filteradd);
#ifdef SKIP_ASM
// Builds a custom filter for a mixer voice from a descriptor and links it into the voice's chain.
void MIX_filteradd(int voice, int channel, SNDFILTERDEF* desc)
{
    SNDMIXVOICE* smv = sndmix.smv + voice;
    SFILTERNODE* node = (SFILTERNODE*)SNDMEMI_allocz(desc->Unknown04);
    desc->Unknown0C(node, desc->Unknown00, channel);
    node->priority = desc->Unknown08;
    node->filterfn = desc->Unknown10;
    node->restorefn = desc->Unknown14;
    node->requester = 0;
    SFILTER_add(&smv->filterhead, node);
}
#endif

INCLUDE_ASM("snd/mix/smixfilt", MIX_filterremove);
#ifdef SKIP_ASM
// Removes the filter of the given priority from a voice's chain: runs its callback, unlinks it and frees it. The chain
// must not be empty.
void MIX_filterremove(int voice, int order)
{
    SNDMIXVOICE* item;
    SFILTERNODE* filter;

    item = &sndmix.smv[voice];
    filter = item->filterhead;
    do {
        if (filter->priority == order) {
            if (filter->restorefn != 0) {
                filter->restorefn(filter);
            }
            SFILTER_remove(&item->filterhead, filter);
            SNDMEMI_free(filter);
            return;
        }
        filter = filter->pfnnext;
    } while (filter != 0);
}
#endif
