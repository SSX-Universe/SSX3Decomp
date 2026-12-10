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
    int Unknown00[6]; // word members keep the alignment retail addresses by
    short Unknown18;
    char Unknown1A;
    char Unknown1B;
} tUnknownBus;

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

extern tUnknown00515B40 sndmix;
extern tUnknown0050A8E8 sndgs;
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

// Sets up the mixing buffers and
// buses from the configuration, taking memory from the caller's block while it lasts.
void func_003C7D00(const tUnknownConfig* config)
{
    int i;
    char* memory;

    func_003CC918(func_003C7CC0);
    func_003CC928(func_003C7CE0);
    for (i = 0; i < 1; i++) {
        sndmix.Unknown00F[i] = 0;
    }
    sndmix.Config = *config;
    SNDSYS_entercritical();
    memory = sndgs.Unknown64;
    D_00515D24[0] = sndgs.Unknown68;
    for (i = 0; i < 2; i++) {
        if (D_00515D24[0] >= 0x2058) {
            D_00515D24[0] -= 0x2058;
            sndmix.UnknownA8[i] = memory;
            sndmix.UnknownB0[i] = memory;
            memory += 0x2058;
        } else {
            sndmix.UnknownB0[i] = sndmix.UnknownA8[i] = SNDMEMI_allocz__Fi(0x2058);
        }
        while ((unsigned int)sndmix.UnknownB0[i] & 0x3F) {
            sndmix.UnknownB0[i] += 4;
        }
    }
    for (i = 0; i < sndmix.Config.Unknown5; i++) {
        if (D_00515D24[0] >= 0x840) {
            D_00515D24[0] -= 0x840;
            sndmix.UnknownB8[i] = memory;
            sndmix.UnknownD0[i] = memory;
            memory += 0x840;
        } else {
            sndmix.UnknownD0[i] = sndmix.UnknownB8[i] = SNDMEMI_allocz__Fi(0x840);
        }
        while ((unsigned int)sndmix.UnknownD0[i] & 0x3F) {
            sndmix.UnknownD0[i] += 4;
        }
    }
    if (sndmix.Config.Unknown4) {
        sndmix.Unknown1DC = SNDMEMI_allocz__Fi(sndmix.Config.Unknown4 * 0x60);
        memset(sndmix.Unknown1DC, 0, sndmix.Config.Unknown4 * 0x60);
    }
    SNDSYS_leavecritical();
    func_003C9268();
    func_003C92B0();
    func_003C92F8();
    func_003C8128();
    for (i = 0; i < sndmix.Config.Unknown5; i++) {
        sndmix.Unknown104[i] = 0;
        func_003CA7A0(&sndmix.Unknown134[i]);
        sndmix.Unknown134[i].Unknown18 = 0;
        sndmix.Unknown134[i].Unknown1A = 0;
        func_003C8F48(&sndmix.Unknown104[i], &sndmix.Unknown134[i]);
        memset(sndmix.UnknownD0[i], 0, 0x800);
    }
}
#endif
