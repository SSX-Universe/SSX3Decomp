#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C3450", SNDDRV_setupiopfx);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    char Unknown00[0xF];
    char Unknown0F; // the IOP effect is active
    void* Unknown10; // the effect callback
} tUnknown00515B40;
extern tUnknown00515B40 sndmix;

typedef struct {
    char Unknown00[0x42];
    unsigned char Unknown42;
    char Unknown43[0x1C9];
    char* Unknown20C; // the effect bus record (its +0x4 is the effect data)
} tUnknown0050A8E8;
extern tUnknown0050A8E8 sndgs;

extern char D_0044DD70[]; // "FX": effect off
void SNDDRV_iopcall(int number, void* source, int size);
void SNDMIXI_sendfxtoiop(int n);
int SNDI_getb__FPvi(void* cursor, int bytes); // C++ function of the sound library

// Sets up the IOP effect for the bus type (SNDDRV_setupIopEffect in DevvyDont's decomp; name kept func_): with the
// IOP flag set it installs SNDMIXI_sendfxtoiop as the effect callback; type 1 sends the effect data of the bus record over
// RPC 2, any other type sends the 4-byte "FX" (effect off) and clears the active flag.
void SNDDRV_setupiopfx(int busType)
{
    char* busRecord = (char*)&sndgs.Unknown20C;
    char* driverState = busRecord - 0x20C;
    char* effectData;
    if (*(unsigned char*)(driverState + 0x42) != 0) {
        sndmix.Unknown10 = (void*)SNDMIXI_sendfxtoiop;
        sndmix.Unknown0F = 1;
    }
    if (busType != 1) {
        SNDDRV_iopcall(2, D_0044DD70, 4);
        if (*(unsigned char*)(driverState + 0x42) != 0) {
            sndmix.Unknown0F = 0;
        }
    } else {
        effectData = *(char**)(busRecord + 4);
        if (*(unsigned char*)(driverState + 0x42) != 0) {
            sndmix.Unknown0F = busType;
        }
        SNDDRV_iopcall(2, effectData, SNDI_getb__FPvi(effectData + 4, 4));
    }
}
#endif
