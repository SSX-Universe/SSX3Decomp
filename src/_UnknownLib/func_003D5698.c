#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D5698", func_003D5698);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x18];
    int Unknown18;
    char Unknown1C[0x58 - 0x1C];
    void* Voices[24];
} tUnknownPathPlayer;

// One entry of the path player table (0x928 bytes); only its id and data are named.
typedef struct {
    char Unknown00[0x30];
    unsigned int Id; // class bits 0xF0000000, group bits 0x0F000000
    int Data;        // 0 when the slot is unused
    char Unknown38[0x8F0];
} tUnknownPathSlot;

extern unsigned char D_0044F42C; // the path system is up
extern unsigned int D_0044F430;  // the selected id
extern tUnknownPathPlayer* D_0044F420;
extern tUnknownPathSlot D_00517610[];
int func_003D5450(int index); // selects a player
void func_003D6318(void* voice, int volume, int milliseconds, int unused);
static inline unsigned int hasBits(unsigned int a, unsigned int b)
{
    return a & b;
}

// Fades the voices a path id mask selects to a volume over a time (PATH_fadeVolume in DevvyDont's decomp; name kept
// func_). Does nothing unless the path system is up and idle.
void func_003D5698(unsigned int mask, int volume, int milliseconds)
{
    int i;
    int j;
    unsigned int id;
    if (D_0044F42C == 0) {
        return;
    }
    if (D_0044F430 != 0) {
        return;
    }
    if (func_003D5450(-1) == 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if (D_00517610[i].Data == 0) {
            continue;
        }
        id = D_00517610[i].Id;
        if (hasBits(id & 0xF0000000, mask) == 0) {
            continue;
        }
        if (hasBits(id & 0x0F000000, mask) == 0) {
            continue;
        }
        if (func_003D5450(i) == 0) {
            continue;
        }
        for (j = 0; j < 24; j++) {
            void* voice = D_0044F420->Voices[j];
            if (voice != 0 && (((mask >> j) ^ 1) & 1) == 0) {
                func_003D6318(voice, volume, milliseconds, D_0044F420->Unknown18);
            }
        }
    }
    D_0044F430 = 0;
    D_0044F420 = 0;
}
#endif
