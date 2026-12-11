#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8D00", MIX_setlowpass);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    char Unknown00[0x4];
    int Unknown04;
    char Unknown08[0x10];
    short Unknown18;
    char Unknown1A;
    char Unknown1B[0xD];
} tUnknownFilter; // 0x28

typedef struct {
    char Unknown00[0x40];
    char Unknown40[0x18];
    tUnknownFilter* Unknown58; // the low pass filter, created on demand
    char Unknown5C[0x4];
} tUnknownVoice; // 0x60

typedef struct {
    char Unknown00[0x2A];
    unsigned short Unknown2A; // the output rate
} tUnknown0050A8E8;

extern tUnknownVoice* D_00515D1C;
extern tUnknown0050A8E8 sndgs;
void* SNDMEMI_allocz__Fi(int size);
int SNDMEMI_free__FPv(); // signature not known yet
void SFILTER_createLPFRC(tUnknownFilter* filter);
void SFILTER_modifyLPFRC(tUnknownFilter* filter, int* values);
void SFILTER_add(char* list, tUnknownFilter* filter);
void SFILTER_remove(char* list, tUnknownFilter* filter);

// 90.41%, see docs/problematic_functions.md. Sets a mixer voice's low pass cutoff as a fraction of the output rate (1.0 or more removes the filter).
void MIX_setlowpass(int voice, float cutoff)
{
    tUnknownVoice* item = D_00515D1C + voice;
    int values[3];
    float scaled;

    if (cutoff < 1.0f) {
        if (item->Unknown58 == 0) {
            item->Unknown58 = SNDMEMI_allocz__Fi(0x28);
            item->Unknown58->Unknown04 = 0;
            item->Unknown58->Unknown18 = 0x28;
            item->Unknown58->Unknown1A = 0;
            SFILTER_createLPFRC(item->Unknown58);
            SFILTER_add(item->Unknown40, item->Unknown58);
        }
        values[1] = sndgs.Unknown2A << 8;
        scaled = cutoff * (float)sndgs.Unknown2A;
        values[0] = (int)(scaled + (scaled < 0.0f ? -0.5f : 0.5f)) << 7;
        values[2] = 0x100;
        SFILTER_modifyLPFRC(item->Unknown58, values);
    } else if (item->Unknown58 != 0) {
        SFILTER_remove(item->Unknown40, item->Unknown58);
        SNDMEMI_free__FPv(item->Unknown58);
        item->Unknown58 = 0;
    }
}
#endif
