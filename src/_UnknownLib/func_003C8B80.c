#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8B80", MIX_setclip);
#ifdef SKIP_ASM
// One mixer voice's state, 0x60 bytes; only what this function uses is declared.
typedef struct {
    char Unknown00[0x40];
    char filters[0x14]; // the head of the voice's filter chain (+0x40)
    void* clip;         // the clipping filter node, 0 when none (+0x54)
    char Unknown58[8];
} tUnknownMixVoice;

// The clipping filter's 0x50-byte node; only the members this function sets are declared.
typedef struct {
    char Unknown00[4];
    void* Unknown04;
    char Unknown08[0x10];
    unsigned short Unknown18; // the priority
    char Unknown1A[0x36];
} tUnknownClipNode;

extern tUnknownMixVoice* D_00515D1C; // the mixer's voices

// The sound library's functions (C++ names mangled), the filter chain and the clip filter's helpers.
void* SNDMEMI_allocz__Fi(int size);
void SNDMEMI_free__FPv(void* memory);
void SFILTER_add(void* chain, void* node); // links a node into the chain by priority
void SFILTER_remove(void* chain, void* node); // unlinks it
void SFILTER_clipsetlevel(void* node, int level);   // sets the clip level
void SFILTER_clipinit(void* node);              // prepares a new clip node

// Adds, updates or removes a mixer voice's clipping filter (MIX_setClipFilter in DevvyDont's decomp; name kept
// func_): a positive level creates the node on first use (priority 0x78) and sets the level; zero or less unlinks and
// frees it.
void MIX_setclip(int voice, int level)
{
    tUnknownMixVoice* voiceState = D_00515D1C + voice;
    if (level > 0) {
        if (voiceState->clip == 0) {
            tUnknownClipNode* n = (tUnknownClipNode*)SNDMEMI_allocz__Fi(0x50);
            voiceState->clip = n;
            n->Unknown04 = 0;
            ((tUnknownClipNode*)voiceState->clip)->Unknown18 = 0x78;
            SFILTER_clipinit(voiceState->clip);
            SFILTER_add(voiceState->filters, voiceState->clip);
        }
        SFILTER_clipsetlevel(voiceState->clip, level);
        return;
    }
    if (voiceState->clip != 0) {
        SFILTER_remove(voiceState->filters, voiceState->clip);
        SNDMEMI_free__FPv(voiceState->clip);
        voiceState->clip = 0;
    }
}
#endif
