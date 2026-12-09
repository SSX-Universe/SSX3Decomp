#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8468", func_003C8468);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names); see func_003C7D00 and func_003C8018 for the mixer.
typedef struct tUnknownNode {
    char Unknown00[4];
    void (*Unknown04)(struct tUnknownNode* node);
    struct tUnknownNode* Unknown08;
} tUnknownNode;

typedef struct {
    char Unknown00;
    char Unknown01[3];
    float Unknown04[12];
    float Unknown34[2];
    float Unknown3C;
    tUnknownNode* Unknown40;
    char Unknown44[0x1C];
} tUnknownVoice; // 0x60 bytes

typedef struct {
    char Unknown000[5];
    unsigned char Unknown005; // the number of buses
    char Unknown006[0xE8 - 6];
    float UnknownE8[6];
    float Unknown100[2];
    char Unknown108[0x1DC - 0x108];
    tUnknownVoice* Unknown1DC;
} tUnknown00515B40;

extern tUnknown00515B40 D_00515B40;

void SNDMEMI_free__FPv(void* memory);

// Mixes a voice's levels into the mixer's, then frees the voice's list of nodes (calling each one's function first)
// and marks the voice unused.
void func_003C8468(int index)
{
    tUnknownVoice* voice = &D_00515B40.Unknown1DC[index];
    tUnknownNode* node;
    int i;
    for (i = 0; i < 1; i++) {
        D_00515B40.Unknown100[i] += voice->Unknown34[i] * voice->Unknown3C;
    }
    for (i = 0; i < D_00515B40.Unknown005; i++) {
        D_00515B40.UnknownE8[i] += voice->Unknown04[i] * voice->Unknown3C;
    }
    do {
        if (voice->Unknown40->Unknown04 != 0) {
            voice->Unknown40->Unknown04(voice->Unknown40);
        }
        node = voice->Unknown40->Unknown08;
        SNDMEMI_free__FPv(voice->Unknown40);
        voice->Unknown40 = node;
    } while (node != 0);
    voice->Unknown00 = 0;
}
#endif
