#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D4B00", PATHI_getmastertrack);
#ifdef SKIP_ASM
// A path voice (devvy: sPathVoice); only the fields used here, by offset.
typedef struct {
    char Unknown00[3];
    /* 0x03 */ unsigned char Paused;
    char Unknown04[0x20];
    /* 0x24 */ unsigned int Position;
    char Unknown28[8];
    /* 0x30 */ unsigned int* Record;
    char Unknown34[2];
    /* 0x36 */ short Node;
} tUnknownPathVoice;

// The selected path player (devvy: sPath, PATHI_players[]); only the fields used here, by offset.
typedef struct {
    /* 0x00 */ int LeadingVoice;
    /* 0x04 */ unsigned int LeadingPosition;
    /* 0x08 */ int LeadingBits;
    char Unknown0C[0x4C];
    /* 0x58 */ tUnknownPathVoice* Voices[24];
} tUnknownPathPlayer;

extern tUnknownPathPlayer* D_0044F420;

static inline int IsValidVoice(tUnknownPathVoice* voice)
{
    return voice->Node >= 0 && voice->Record != 0;
}

// Records the selected player's leading voice (devvy: PATHI_findLeadingVoice): the active voice (not paused, with a
// node and a record) with the largest position; index (-1 for none), position and bits 21-26 of its record's first word.
void PATHI_getmastertrack(void)
{
    int i;
    D_0044F420->LeadingVoice = -1;
    D_0044F420->LeadingPosition = 0;
    D_0044F420->LeadingBits = 0;
    for (i = 0; i < 24; i++) {
        tUnknownPathVoice* voice = D_0044F420->Voices[i];
        if (voice != 0 && voice->Paused == 0 && IsValidVoice(voice) &&
            D_0044F420->LeadingPosition < voice->Position) {
            D_0044F420->LeadingPosition = voice->Position;
            D_0044F420->LeadingVoice = i;
            D_0044F420->LeadingBits = (*voice->Record >> 21) & 0x3F;
        }
    }
}
#endif
