#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C85D0", MIX_audioslice);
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

extern tUnknownMixer sndmix;
extern float sndfxsend[]; // the effect send buffer

void* memset(void* dest, int value, int size);
void MIXI_interpolateto0(float* level, float* buffer); // fades a left over level to 0
int SNDMIXI_volramp(tUnknownMixVoice* voice);      // ramps changed gains over the first frames
void MIXI_stop(int voice);                   // stops a voice

// Mixes one slice of the software mixer into the output buffers (MIX_audioslice in the DevvyDont decomp; name kept
// func_): clears the mix buffers, mixes every playing voice into the outputs and the effect send, runs the hook and
// each output's filters.
void MIX_audioslice(float** outs, int frames)
{
    tUnknownMixVoice* voice;
    int i;
    int j;
    int k;
    int framesLeft;
    int framesMixed;

    for (i = 0; i < 1; i++) {
        if (sndmix.Unknown0F[i] != 0 && sndmix.Unknown100[i] != 0.0f) {
            MIXI_interpolateto0(&sndmix.Unknown100[i], sndfxsend);
        }
    }
    for (i = 0; i < sndmix.Unknown05; i++) {
        memset(sndmix.UnknownD0[i], 0, frames * 4);
        if (sndmix.UnknownE8[i] != 0.0f) {
            MIXI_interpolateto0(&sndmix.UnknownE8[i], sndmix.UnknownD0[i]);
        }
    }
    for (j = 0; j < sndmix.Unknown04; j++) {
        voice = &sndmix.Unknown1DC[j];
        if (voice->Unknown00 == 2) {
            if (voice->Unknown01 != 0) {
                k = SNDMIXI_volramp(voice);
                voice->Unknown01 = 0;
                framesLeft = frames - k;
            } else {
                k = 0;
                framesLeft = frames;
            }
            if (framesLeft != 0) {
                framesMixed = voice->Unknown40->Process(voice->Unknown40, framesLeft, sndmix.UnknownB0,
                                                        sndmix.UnknownB4, 0);
                if (framesMixed < 0) {
                    MIXI_stop(j);
                } else if (framesMixed != 0) {
                    voice->Unknown3C = sndmix.UnknownB4[framesMixed - 1];
                    for (i = 0; i < sndmix.Unknown05; i++) {
                        if (voice->Unknown1C[i] != 0.0f) {
                            sndmix.Unknown1E0(framesMixed, sndmix.UnknownB4, sndmix.UnknownD0[i] + k,
                                                  voice->Unknown1C[i]);
                        }
                    }
                    for (i = 0; i < 1; i++) {
                        if (sndmix.Unknown0F[i] != 0 && voice->Unknown38[i] != 0.0f) {
                            sndmix.Unknown1E0(framesMixed, sndmix.UnknownB4, sndfxsend + k,
                                                  voice->Unknown38[i]);
                            *(int*)((char*)sndfxsend + 0x1800) = 0;
                        }
                    }
                }
            }
        }
    }
    if (sndmix.Unknown10 != 0) {
        sndmix.Unknown10(frames);
    }
    for (i = 0; i < sndmix.Unknown05; i++) {
        if (sndmix.Unknown11C[i] != 0) {
            sndmix.Unknown11C[i]->Process(sndmix.Unknown11C[i], frames, sndmix.UnknownD0[i],
                                              sndmix.UnknownB0, 0);
            sndmix.Unknown104[i]->Process(sndmix.Unknown104[i], frames, sndmix.UnknownB0, outs[i], 0);
        } else {
            sndmix.Unknown104[i]->Process(sndmix.Unknown104[i], frames, sndmix.UnknownD0[i], outs[i], 0);
        }
    }
}
#endif
