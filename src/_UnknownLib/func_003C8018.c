#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8018", MIX_destroy);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names); see MIX_create for the same object.
typedef struct {
    char Unknown000[5];
    unsigned char Unknown005; // the number of buses
    char Unknown006[0xA8 - 6];
    unsigned int UnknownA8[2];
    unsigned int UnknownB0[2];
    unsigned int UnknownB8[6];
    char UnknownD0[0x1DC - 0xD0];
    void* Unknown1DC;
} tUnknown00515B40;

extern tUnknown00515B40 sndmix;

void SNDSYS_entercritical(void);
void SNDSYS_leavecritical(void);
void SNDMEMI_free__FPv(void* memory);
void SNDMIX_setmasterlowpass(float frequency);

// Frees the buffers of the mixer (a handle with all of 0x70000000 set is not owned, so it is only cleared)
// and starts it over.
void MIX_destroy(void)
{
    int i;
    unsigned int buffer;
    SNDSYS_entercritical();
    if (sndmix.Unknown1DC != 0) {
        SNDMEMI_free__FPv(sndmix.Unknown1DC);
        sndmix.Unknown1DC = 0;
    }
    for (i = 0; i < 2; i++) {
        buffer = sndmix.UnknownA8[i];
        if ((buffer & 0x70000000) == 0x70000000) {
            sndmix.UnknownA8[i] = 0;
        } else if (buffer != 0) {
            SNDMEMI_free__FPv((void*)buffer);
            sndmix.UnknownA8[i] = 0;
        }
    }
    for (i = 0; i < sndmix.Unknown005; i++) {
        buffer = sndmix.UnknownB8[i];
        if ((buffer & 0x70000000) == 0x70000000) {
            sndmix.UnknownB8[i] = 0;
        } else if (buffer != 0) {
            SNDMEMI_free__FPv((void*)buffer);
            sndmix.UnknownB8[i] = 0;
        }
    }
    SNDMIX_setmasterlowpass(2.0f);
    SNDSYS_leavecritical();
}
#endif
