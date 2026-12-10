#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C85D0", func_003C85D0);
#ifdef SKIP_ASM
// A filter chain node: its process function comes first.
typedef struct tUnknownNode {
    int (*Process)(struct tUnknownNode* self, int frames, void* source, void* dest, int requester);
} tUnknownNode;

// A mixer voice (0x60 bytes).
typedef struct {
    char Unknown00;           // the state: 2 while playing
    signed char Unknown01;    // set when the gains changed
    short Unknown02;
    float Unknown04[6];       // the gains in use, by output
    float Unknown1C[6];       // the gains to ramp to
    float Unknown34[1];       // the effect send in use
    float Unknown38[1];       // the effect send to ramp to
    float Unknown3C;          // the last sample
    tUnknownNode* Unknown40;  // the head of the filter chain
    char Unknown44[0x60 - 0x44];
} tUnknownMixVoice;

typedef struct {
    char Unknown00[4];
    unsigned char Unknown04;  // the number of voices
    unsigned char Unknown05;  // the number of outputs
    char Unknown06[9];
    signed char Unknown0F[1]; // non-zero when that send is on
    void (*Unknown10)(int frames);
    char Unknown14[0xB0 - 0x14];
    float* UnknownB0;
    float* UnknownB4;
    char UnknownB8[0xD0 - 0xB8];
    float* UnknownD0[6];      // the mix buffers
    float UnknownE8[6];       // their left over levels
    float Unknown100[1];      // the send's
    tUnknownNode* Unknown104[6];
    tUnknownNode* Unknown11C[6];
    char Unknown134[0x1DC - 0x134];
    tUnknownMixVoice* Unknown1DC;
    void (*Unknown1E0)(int frames, float* source, float* dest, float gain);
} tUnknownMixer;

extern tUnknownMixer D_00515B40;
extern float D_00515D80[]; // the effect send buffer

void* memset(void* dest, int value, int size);
void func_003C7600(float* level, float* buffer); // fades a left over level to 0
int func_003C7AB0(tUnknownMixVoice* voice);      // ramps changed gains over the first frames
void func_003C8430(int voice);                   // stops a voice

// Mixes one slice of the software mixer into the output buffers (MIX_audioslice in the DevvyDont decomp; name kept
// func_): clears the mix buffers, mixes every playing voice into the outputs and the effect send, runs the hook and
// each output's filters.
void func_003C85D0(float** outs, int frames)
{
    tUnknownMixVoice* voice;
    int i;
    int j;
    int k;
    int framesLeft;
    int framesMixed;

    for (i = 0; i < 1; i++) {
        if (D_00515B40.Unknown0F[i] != 0 && D_00515B40.Unknown100[i] != 0.0f) {
            func_003C7600(&D_00515B40.Unknown100[i], D_00515D80);
        }
    }
    for (i = 0; i < D_00515B40.Unknown05; i++) {
        memset(D_00515B40.UnknownD0[i], 0, frames * 4);
        if (D_00515B40.UnknownE8[i] != 0.0f) {
            func_003C7600(&D_00515B40.UnknownE8[i], D_00515B40.UnknownD0[i]);
        }
    }
    for (j = 0; j < D_00515B40.Unknown04; j++) {
        voice = &D_00515B40.Unknown1DC[j];
        if (voice->Unknown00 == 2) {
            if (voice->Unknown01 != 0) {
                k = func_003C7AB0(voice);
                voice->Unknown01 = 0;
                framesLeft = frames - k;
            } else {
                k = 0;
                framesLeft = frames;
            }
            if (framesLeft != 0) {
                framesMixed = voice->Unknown40->Process(voice->Unknown40, framesLeft, D_00515B40.UnknownB0,
                                                        D_00515B40.UnknownB4, 0);
                if (framesMixed < 0) {
                    func_003C8430(j);
                } else if (framesMixed != 0) {
                    voice->Unknown3C = D_00515B40.UnknownB4[framesMixed - 1];
                    for (i = 0; i < D_00515B40.Unknown05; i++) {
                        if (voice->Unknown1C[i] != 0.0f) {
                            D_00515B40.Unknown1E0(framesMixed, D_00515B40.UnknownB4, D_00515B40.UnknownD0[i] + k,
                                                  voice->Unknown1C[i]);
                        }
                    }
                    for (i = 0; i < 1; i++) {
                        if (D_00515B40.Unknown0F[i] != 0 && voice->Unknown38[i] != 0.0f) {
                            D_00515B40.Unknown1E0(framesMixed, D_00515B40.UnknownB4, D_00515D80 + k,
                                                  voice->Unknown38[i]);
                            *(int*)((char*)D_00515D80 + 0x1800) = 0;
                        }
                    }
                }
            }
        }
    }
    if (D_00515B40.Unknown10 != 0) {
        D_00515B40.Unknown10(frames);
    }
    for (i = 0; i < D_00515B40.Unknown05; i++) {
        if (D_00515B40.Unknown11C[i] != 0) {
            D_00515B40.Unknown11C[i]->Process(D_00515B40.Unknown11C[i], frames, D_00515B40.UnknownD0[i],
                                              D_00515B40.UnknownB0, 0);
            D_00515B40.Unknown104[i]->Process(D_00515B40.Unknown104[i], frames, D_00515B40.UnknownB0, outs[i], 0);
        } else {
            D_00515B40.Unknown104[i]->Process(D_00515B40.Unknown104[i], frames, D_00515B40.UnknownD0[i], outs[i], 0);
        }
    }
}
#endif
