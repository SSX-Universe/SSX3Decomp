#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C83A0", func_003C83A0);
#ifdef SKIP_ASM
typedef struct {
    unsigned char Unknown00;
    unsigned char Unknown01;
    char Unknown02[2];
    float Unknown04[6];
    float Unknown1C[6];
    float Unknown34[2];
    int Unknown3C;
    char Unknown40[0x20];
} tUnknown00515B40Voice;

typedef struct {
    char Unknown000[5];
    unsigned char Unknown005; // the channel count
    char Unknown006[0x1D6];
    tUnknown00515B40Voice* Unknown1DC;
} tUnknown00515B40;

extern tUnknown00515B40 D_00515B40;

// Jumps a voice to its target levels.
void func_003C83A0(int index)
{
    tUnknown00515B40Voice* voice = &D_00515B40.Unknown1DC[index];
    int i;
    voice->Unknown3C = 0;
    voice->Unknown01 = 0;
    {
        float* level = voice->Unknown34;
        for (i = 0; i < 1; i++) {
            level[0] = level[1];
            level++;
        }
    }
    for (i = 0; i < D_00515B40.Unknown005; i++) {
        voice->Unknown04[i] = voice->Unknown1C[i];
    }
    voice->Unknown00 = 2;
}
#endif
