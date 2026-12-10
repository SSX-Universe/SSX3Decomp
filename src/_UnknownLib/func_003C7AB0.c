#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C7AB0", func_003C7AB0);
#ifdef SKIP_ASM
// A voice's filter chain object: the first word is the pull function.
typedef struct tUnknownSource {
    int (*Pull)(struct tUnknownSource* self, int frames, float* out0, void* out1, int flag);
} tUnknownSource;

// A mixer voice's state.
typedef struct {
    char Unknown00[4];
    float Current[6];     // the gains in use, by output
    float Wanted[6];      // the gains to ramp to
    float SendCurrent[1]; // the effect send
    float SendWanted[1];
    float Last;           // the last sample
    tUnknownSource* Source;
} tUnknownVoice;

typedef struct {
    char Unknown00[0x3C];
    float Last;
} tUnknownTempBuffer;

typedef struct {
    char Unknown00[5];
    unsigned char Outputs;
    char Unknown06[9];
    signed char Sends[1]; // non-zero when that send is on
    char Unknown10[0xB0 - 0x10];
    float* TempBuffer0;
    tUnknownTempBuffer* TempBuffer1;
    char UnknownB8[0xD0 - 0xB8];
    void* MixBuffers[6];
    char UnknownE8[0x1E0 - 0xE8];
    void (*Mix)(int frames, tUnknownTempBuffer* source, void* dest, float gain);
} tUnknownMixer;

extern tUnknownMixer D_00515B40;
extern char D_00515D80[]; // the effect send buffer

void func_003C7828(tUnknownTempBuffer* source, void* dest, float from, float to); // mixes with a gain ramp

// Plays the first 16 frames of a mixer voice while ramping its gains to their new values (SNDMIXI_volramp in
// DevvyDont's decomp; name kept func_): pulls 16 frames through the voice's source; if none come the gains snap to
// their targets and 0 is returned. Otherwise it keeps the last sample and, for the effect send and each output, ramps
// from the current gain to the wanted one, or mixes at the wanted gain when it is unchanged and non-zero.
int func_003C7AB0(tUnknownVoice* voice)
{
    int i;

    if (voice->Source->Pull(voice->Source, 0x10, D_00515B40.TempBuffer0, D_00515B40.TempBuffer1, 0) <= 0) {
        for (i = 0; i < 1; i++) {
            voice->SendCurrent[i] = voice->SendWanted[i];
        }
        for (i = 0; i < D_00515B40.Outputs; i++) {
            voice->Current[i] = voice->Wanted[i];
        }
        return 0;
    }
    voice->Last = D_00515B40.TempBuffer1->Last;
    for (i = 0; i < 1; i++) {
        if (D_00515B40.Sends[i] != 0) {
            if (voice->SendCurrent[i] != voice->SendWanted[i]) {
                func_003C7828(D_00515B40.TempBuffer1, D_00515D80, voice->SendCurrent[i], voice->SendWanted[i]);
                voice->SendCurrent[i] = voice->SendWanted[i];
            } else if (voice->SendWanted[i] != 0.0f) {
                D_00515B40.Mix(0x10, D_00515B40.TempBuffer1, D_00515D80, voice->SendWanted[i]);
            }
        }
    }
    for (i = 0; i < D_00515B40.Outputs; i++) {
        if (voice->Current[i] != voice->Wanted[i]) {
            func_003C7828(D_00515B40.TempBuffer1, D_00515B40.MixBuffers[i], voice->Current[i], voice->Wanted[i]);
            voice->Current[i] = voice->Wanted[i];
        } else if (voice->Wanted[i] != 0.0f) {
            D_00515B40.Mix(0x10, D_00515B40.TempBuffer1, D_00515B40.MixBuffers[i], voice->Wanted[i]);
        }
    }
    return 0x10;
}
#endif
