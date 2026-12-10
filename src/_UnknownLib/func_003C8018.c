#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8018", func_003C8018);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names); see func_003C7D00 for the same object.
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

extern tUnknown00515B40 D_00515B40;

void SNDSYS_entercritical(void);
void SNDSYS_leavecritical(void);
void SNDMEMI_free__FPv(void* memory);
void func_003C7AA8__Fv(float value);

// Frees the buffers of the mixer (a handle with all of 0x70000000 set is not owned, so it is only cleared)
// and starts it over.
void func_003C8018(void)
{
    int i;
    unsigned int buffer;
    SNDSYS_entercritical();
    if (D_00515B40.Unknown1DC != 0) {
        SNDMEMI_free__FPv(D_00515B40.Unknown1DC);
        D_00515B40.Unknown1DC = 0;
    }
    for (i = 0; i < 2; i++) {
        buffer = D_00515B40.UnknownA8[i];
        if ((buffer & 0x70000000) == 0x70000000) {
            D_00515B40.UnknownA8[i] = 0;
        } else if (buffer != 0) {
            SNDMEMI_free__FPv((void*)buffer);
            D_00515B40.UnknownA8[i] = 0;
        }
    }
    for (i = 0; i < D_00515B40.Unknown005; i++) {
        buffer = D_00515B40.UnknownB8[i];
        if ((buffer & 0x70000000) == 0x70000000) {
            D_00515B40.UnknownB8[i] = 0;
        } else if (buffer != 0) {
            SNDMEMI_free__FPv((void*)buffer);
            D_00515B40.UnknownB8[i] = 0;
        }
    }
    func_003C7AA8__Fv(2.0f);
    SNDSYS_leavecritical();
}
#endif
