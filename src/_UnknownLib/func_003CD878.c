#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CD878", func_003CD878);
#ifdef SKIP_ASM
// The MicroTalk decoder state.
typedef struct {
    unsigned char* Unknown000; // the bit reader
    unsigned int Unknown004;
    int Unknown008;
    int Unknown00C;            // the mode
    int Unknown010;            // the voicing threshold
    float Unknown014[64];      // the gain steps
    float Unknown114[12];      // the filter coefficients
    float Unknown144[12];      // the filter history
    float Unknown174[324];     // the adaptive codebook
    float Unknown684[432];     // the frame
} tUnknownTalkState;

extern float _3Snd$coeff_table[]; // Snd::coeff_table

unsigned int func_003CD1F8(tUnknownTalkState* reader, int count);                      // reads count bits
void func_003CD2B0(tUnknownTalkState* reader, int voiced, float* out, int stride);     // reads the excitation
void func_003CD518(float* p);                                                          // interpolates every other sample
void func_003CD690(tUnknownTalkState* object, int index, int count);                   // runs the synthesis filter

// Decodes one MicroTalk frame (432 samples) in 4 subframes (decodemut in the DevvyDont decomp; name kept func_).
void func_003CD878(tUnknownTalkState* ctx)
{
    float exc[118];
    float delta[12];
    int i;
    int j;
    int idx;
    int voiced;
    int pos;
    float pitchGain;
    float fixedGain;
    int align;
    int zero;
    int base;

    idx = func_003CD1F8(ctx, 6);
    voiced = idx < ctx->Unknown010;
    delta[0] = (_3Snd$coeff_table[idx] - ctx->Unknown114[0]) * 0.25f;
    for (j = 1; j < 4; j++)
        delta[j] = (_3Snd$coeff_table[func_003CD1F8(ctx, 6)] - ctx->Unknown114[j]) * 0.25f;
    for (j = 4; j < 12; j++)
        delta[j] = (_3Snd$coeff_table[func_003CD1F8(ctx, 5) + 16] - ctx->Unknown114[j]) * 0.25f;

    for (i = 0; i < 4; i++) {
        pos = (i + 2) * 108 - func_003CD1F8(ctx, 8);
        pitchGain = (float)(unsigned int)func_003CD1F8(ctx, 4) * 0.06666667014360428f;
        fixedGain = ctx->Unknown014[func_003CD1F8(ctx, 6)];
        if (ctx->Unknown00C == 0) {
            func_003CD2B0(ctx, voiced, &exc[5], 1);
        } else {
            align = func_003CD1F8(ctx, 1);
            zero = func_003CD1F8(ctx, 1);
            func_003CD2B0(ctx, voiced, &exc[5 + align], 2);
            if (zero) {
                for (j = 0; j < 108; j += 2)
                    exc[j + 6 - align] = 0.0f;
            } else {
                for (j = 0; j < 5; j++)
                    exc[j] = 0.0f;
                for (j = 113; j < 118; j++)
                    exc[j] = 0.0f;
                func_003CD518(exc + 6 - align);
                fixedGain *= 0.5f;
            }
        }
        base = i * 108;
        for (j = 0; j < 108; j++)
            ctx->Unknown684[base + j] = pitchGain * ctx->Unknown174[pos + j] + fixedGain * exc[5 + j];
    }

    __builtin_memcpy(ctx->Unknown174, &ctx->Unknown684[108], sizeof(ctx->Unknown174));

    for (j = 0; j < 12; j++)
        ctx->Unknown114[j] += delta[j];
    func_003CD690(ctx, 0, 1);
    for (j = 0; j < 12; j++)
        ctx->Unknown114[j] += delta[j];
    func_003CD690(ctx, 12, 1);
    for (j = 0; j < 12; j++)
        ctx->Unknown114[j] += delta[j];
    func_003CD690(ctx, 24, 1);
    for (j = 0; j < 12; j++)
        ctx->Unknown114[j] += delta[j];
    func_003CD690(ctx, 36, 33);
}
#endif
