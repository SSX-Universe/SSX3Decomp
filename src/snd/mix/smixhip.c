#include "common.h"

INCLUDE_ASM("snd/mix/smixhip", MIX_sethighpass);
#ifdef SKIP_ASM
// One mixer voice's state, 0x60 bytes; only what this function uses is declared.
typedef struct {
    char Unknown00[0x40];
    void* filterhead;      // the head of the voice's filter chain (+0x40; SNDMIXVOICE names)
    char Unknown44[0x18];
    void* phps;            // the high-pass filter node, 0 when none (+0x5C)
} tMixVoice;

// The high-pass filter's 0x120-byte node; only the members this function sets are declared (its SFILTERNODE's names).
typedef struct {
    char Unknown00[4];
    void* restorefn;
    char Unknown08[0x10];
    unsigned short priority;
    char requester;
    char Unknown1B[0x105];
} tHighpassNode;

extern tMixVoice* D_00515D1C; // the mixer's voices
extern unsigned short D_0050A912;    // the output rate

void* SNDMEMI_allocz__Fi(int size);
void SNDMEMI_free__FPv(void* memory);
void SFILTER_add(void* chain, void* node);
void SFILTER_remove(void* chain, void* node);
void SFILTER_createHPFFIR8(void* node);          // prepares a new high-pass node
void SFILTER_modifyHPFFIR8(void* node, int* cfg); // sets cutoff and rate

// Sets a mixer voice's high-pass cutoff, adding or removing its high-pass filter (MIX_sethighpass in DevvyDont's
// decomp; name kept func_): a positive cutoff creates the node on first use (priority 0x50) and passes {cutoff << 8,
// output rate << 8} on; zero or less unlinks and frees it.
void MIX_sethighpass(int voice, int cutoff)
{
    int sp[2];
    tMixVoice* voiceState;
    char* buf;

    voiceState = D_00515D1C + voice;
    if (cutoff > 0) {
        if ((char*)voiceState->phps == 0) {
            tHighpassNode* node = (tHighpassNode*)SNDMEMI_allocz__Fi(0x120);
            voiceState->phps = node;
            node->restorefn = 0;
            ((tHighpassNode*)voiceState->phps)->priority = 0x50;
            ((tHighpassNode*)voiceState->phps)->requester = 0;
            SFILTER_createHPFFIR8(voiceState->phps);
            SFILTER_add(&voiceState->filterhead, voiceState->phps);
        }
        sp[0] = cutoff << 8;
        sp[1] = D_0050A912 << 8;
        SFILTER_modifyHPFFIR8(voiceState->phps, sp);
        return;
    }
    buf = (char*)voiceState->phps;
    if (buf != 0) {
        SFILTER_remove(&voiceState->filterhead, buf);
        SNDMEMI_free__FPv(voiceState->phps);
        voiceState->phps = 0;
    }
}
#endif
