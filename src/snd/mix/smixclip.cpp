// descriptive file name: the mixer's clip control (MIX_setclip, PS2-only like SFILTER_clip in snd/mix/sfclip). It sits
// between smixtmul and smixhip with the other MIX_set* files; no FIFA/MOH/NASCAR/GoldenEye/PSP entry names it.
#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/mix/smixclip", MIX_setclip);
#ifdef SKIP_ASM
// Adds, updates or removes a mixer voice's clipping filter: a positive level creates the node on first use (priority
// 0x78) and sets the level; zero or less unlinks and frees it.
void MIX_setclip(int voice, int level)
{
    SNDMIXVOICE* smv = sndmix.smv + voice;
    if (level > 0) {
        if (smv->Unknown54 == 0) {
            CLIPSTATE* n = (CLIPSTATE*)SNDMEMI_allocz(0x50);
            smv->Unknown54 = n;
            n->sfn.restorefn = 0;
            ((CLIPSTATE*)smv->Unknown54)->sfn.priority = 0x78;
            SFILTER_clipinit((CLIPSTATE*)smv->Unknown54);
            SFILTER_add(&smv->filterhead, (SFILTERNODE*)smv->Unknown54);
        }
        SFILTER_clipsetlevel((CLIPSTATE*)smv->Unknown54, level);
        return;
    }
    if (smv->Unknown54 != 0) {
        SFILTER_remove(&smv->filterhead, (SFILTERNODE*)smv->Unknown54);
        SNDMEMI_free(smv->Unknown54);
        smv->Unknown54 = 0;
    }
}
#endif
