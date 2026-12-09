#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8C30", func_003C8C30);
#ifdef SKIP_ASM
// One mixer voice's state, 0x60 bytes; only what this function uses is declared.
typedef struct {
    char Unknown00[0x40];
    char filters[0x1C]; // the head of the voice's filter chain (+0x40)
    void* highpass;     // the high-pass filter node, 0 when none (+0x5C)
} tUnknownMixVoice;

// The high-pass filter's 0x120-byte node; only the members this function sets are declared.
typedef struct {
    char Unknown00[4];
    void* Unknown04;
    char Unknown08[0x10];
    unsigned short Unknown18; // the priority
    char Unknown1A;
    char Unknown1B[0x105];
} tUnknownHighpassNode;

extern tUnknownMixVoice* D_00515D1C; // the mixer's voices
extern unsigned short D_0050A912;    // the output rate

void* SNDMEMI_allocz__Fi(int size);
void SNDMEMI_free__FPv(void* memory);
void func_003C8F48(void* chain, void* node);
void func_003C8FB0(void* chain, void* node);
void func_003CA990(void* node);          // prepares a new high-pass node
void func_003CA9D8(void* node, int* cfg); // sets cutoff and rate

// Sets a mixer voice's high-pass cutoff, adding or removing its high-pass filter (MIX_sethighpass in DevvyDont's
// decomp; name kept func_): a positive cutoff creates the node on first use (priority 0x50) and passes {cutoff << 8,
// output rate << 8} on; zero or less unlinks and frees it.
void func_003C8C30(int voice, int cutoff)
{
    int sp[2];
    tUnknownMixVoice* voiceState;
    char* buf;

    voiceState = D_00515D1C + voice;
    if (cutoff > 0) {
        if ((char*)voiceState->highpass == 0) {
            tUnknownHighpassNode* node = (tUnknownHighpassNode*)SNDMEMI_allocz__Fi(0x120);
            voiceState->highpass = node;
            node->Unknown04 = 0;
            ((tUnknownHighpassNode*)voiceState->highpass)->Unknown18 = 0x50;
            ((tUnknownHighpassNode*)voiceState->highpass)->Unknown1A = 0;
            func_003CA990(voiceState->highpass);
            func_003C8F48(voiceState->filters, voiceState->highpass);
        }
        sp[0] = cutoff << 8;
        sp[1] = D_0050A912 << 8;
        func_003CA9D8(voiceState->highpass, sp);
        return;
    }
    buf = (char*)voiceState->highpass;
    if (buf != 0) {
        func_003C8FB0(voiceState->filters, buf);
        SNDMEMI_free__FPv(voiceState->highpass);
        voiceState->highpass = 0;
    }
}
#endif
