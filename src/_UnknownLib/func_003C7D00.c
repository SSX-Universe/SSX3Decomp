#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C7D00", func_003C7D00);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    int Unknown0;
    unsigned char Unknown4; // the number of voices
    unsigned char Unknown5; // the number of buses
    char Unknown6[6];
} tUnknownConfig;

typedef struct {
    char Unknown00[0x18];
    short Unknown18;
    char Unknown1A;
    char Unknown1B;
} tUnknownBus;

typedef struct {
    short Unknown0;
    char Unknown2;
    char Unknown3[0x19];
} tUnknownBusState;

typedef struct {
    tUnknownConfig Config;
    char Unknown00C[3];
    char Unknown00F[1];
    char Unknown010[0xA8 - 0x10];
    char* UnknownA8[2];
    char* UnknownB0[2];
    char* UnknownB8[6];
    char* UnknownD0[6];
    char Unknown0E8[0x104 - 0xE8];
    int Unknown104[12];
    tUnknownBus Unknown134[6];
    void* Unknown1DC;
} tUnknown00515B40;

typedef struct {
    char Unknown00[0x64];
    char* Unknown64; // memory the caller gave the library
    unsigned int Unknown68; // and its size
} tUnknown0050A8E8;

extern tUnknown00515B40 D_00515B40;
// The same bytes as Unknown134[i].Unknown18 and 1A; retail addresses them separately from the bus pointer.
#define BUS_STATE ((tUnknownBusState*)((char*)&D_00515B40 + 0x14C))
extern tUnknown0050A8E8 D_0050A8E8;
extern unsigned int D_00515D24[]; // what is left of the given memory

void func_003C7CC0(void);
void func_003C7CE0(void);
void func_003CC918(void (*callback)(void));
void func_003CC928(void (*callback)(void));
void SNDSYS_entercritical(void);
void SNDSYS_leavecritical(void);
void* SNDMEMI_allocz__Fi(int size);
void* memset(void* dest, int value, int size);
void func_003C9268(void);
void func_003C92B0(void);
void func_003C92F8(void);
void func_003C8128(void);
void func_003CA7A0(tUnknownBus* bus);
void func_003C8F48(int* list, tUnknownBus* bus);

// Not matching: one base address differs (see docs/problematic_functions.md). Sets up the mixing buffers and
// buses from the configuration, taking memory from the caller's block while it lasts.
void func_003C7D00(const tUnknownConfig* config)
{
    int i;
    char* memory;

    func_003CC918(func_003C7CC0);
    func_003CC928(func_003C7CE0);
    for (i = 0; i < 1; i++) {
        D_00515B40.Unknown00F[i] = 0;
    }
    D_00515B40.Config = *config;
    SNDSYS_entercritical();
    memory = D_0050A8E8.Unknown64;
    D_00515D24[0] = D_0050A8E8.Unknown68;
    for (i = 0; i < 2; i++) {
        if (D_00515D24[0] >= 0x2058) {
            D_00515D24[0] -= 0x2058;
            D_00515B40.UnknownA8[i] = memory;
            D_00515B40.UnknownB0[i] = memory;
            memory += 0x2058;
        } else {
            D_00515B40.UnknownB0[i] = D_00515B40.UnknownA8[i] = SNDMEMI_allocz__Fi(0x2058);
        }
        while ((unsigned int)D_00515B40.UnknownB0[i] & 0x3F) {
            D_00515B40.UnknownB0[i] += 4;
        }
    }
    for (i = 0; i < D_00515B40.Config.Unknown5; i++) {
        if (D_00515D24[0] >= 0x840) {
            D_00515D24[0] -= 0x840;
            D_00515B40.UnknownB8[i] = memory;
            D_00515B40.UnknownD0[i] = memory;
            memory += 0x840;
        } else {
            D_00515B40.UnknownD0[i] = D_00515B40.UnknownB8[i] = SNDMEMI_allocz__Fi(0x840);
        }
        while ((unsigned int)D_00515B40.UnknownD0[i] & 0x3F) {
            D_00515B40.UnknownD0[i] += 4;
        }
    }
    if (D_00515B40.Config.Unknown4) {
        D_00515B40.Unknown1DC = SNDMEMI_allocz__Fi(D_00515B40.Config.Unknown4 * 0x60);
        memset(D_00515B40.Unknown1DC, 0, D_00515B40.Config.Unknown4 * 0x60);
    }
    SNDSYS_leavecritical();
    func_003C9268();
    func_003C92B0();
    func_003C92F8();
    func_003C8128();
    for (i = 0; i < D_00515B40.Config.Unknown5; i++) {
        D_00515B40.Unknown104[i] = 0;
        func_003CA7A0(&D_00515B40.Unknown134[i]);
        BUS_STATE[i].Unknown0 = 0;
        BUS_STATE[i].Unknown2 = 0;
        func_003C8F48(&D_00515B40.Unknown104[i], &D_00515B40.Unknown134[i]);
        memset(D_00515B40.UnknownD0[i], 0, 0x800);
    }
}
#endif
