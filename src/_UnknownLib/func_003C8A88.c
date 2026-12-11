#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8A88", MIX_setpitch);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    char Unknown00[0x4];
    int Unknown04;
    char Unknown08[0x10];
    short Unknown18;
    char Unknown1A;
    char Unknown1B[0x1D];
} tUnknownVoiceBus; // 0x38

typedef struct {
    char Unknown00[0x40];
    char Unknown40[0x10];
    tUnknownVoiceBus* Unknown50; // allocated on first use
    char Unknown54[0xC];
} tUnknownVoice; // 0x60

typedef struct {
    char Unknown00[0xE];
    unsigned char UnknownE;
    char Unknown0F[0x1CD];
    tUnknownVoice* Unknown1DC; // the mixer's voices
} tUnknown00515B40;

extern tUnknown00515B40 sndmix;
extern unsigned char D_0050AA62; // in sndgs
void* SNDMEMI_allocz__Fi(int size);
void SFILTER_rsfinit(tUnknownVoiceBus* bus, int unknown1, int unknown2);
void SFILTER_add(char* list, tUnknownVoiceBus* bus);
void SFILTER_rsfsetpitch(tUnknownVoiceBus* bus, int pitch);

// Sets a mixer voice's pitch (capped at 0x20000), creating its bus on first use.
void MIX_setpitch(int voice, int pitch)
{
    tUnknownVoice* item;
    if (pitch > 0x20000) {
        pitch = 0x20000;
    }
    item = sndmix.Unknown1DC + voice;
    if (item->Unknown50 == 0) {
        int flag;
        item->Unknown50 = SNDMEMI_allocz__Fi(0x38);
        flag = sndmix.UnknownE >= 0x32;
        item->Unknown50->Unknown04 = 0;
        item->Unknown50->Unknown18 = 0xA0;
        item->Unknown50->Unknown1A = 0;
        SFILTER_rsfinit(item->Unknown50, D_0050AA62, flag);
        SFILTER_add(item->Unknown40, item->Unknown50);
    }
    SFILTER_rsfsetpitch(item->Unknown50, pitch);
}
#endif
