#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D5508", PATH_volume);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x58];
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
extern signed char D_0044F42E;   // the global level
extern unsigned int D_0044F430;  // the selected id
extern tUnknownPathPlayer* D_0044F420;
extern tUnknownPathSlot D_00517610[];
int PATHI_switchproject(int index); // selects a player
void PATHI_volume(void* voice, int level);
static inline unsigned int hasBits(unsigned int a, unsigned int b)
{
    return a & b;
}

// Sets a level (0..100) on the voices a path id mask selects (PATH_setLevel in DevvyDont's decomp; name kept func_).
// Does nothing unless the path system is up and idle; a mask of -1 also stores the level as the global one.
void PATH_volume(unsigned int mask, signed char level)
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
    if (PATHI_switchproject(-1) == 0) {
        return;
    }
    if (level > 100) {
        level = 100;
    }
    if (level < 0) {
        level = 0;
    }
    if (mask == 0xFFFFFFFF) {
        D_0044F42E = level;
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
        if (PATHI_switchproject(i) == 0) {
            continue;
        }
        for (j = 0; j < 24; j++) {
            void* voice = D_0044F420->Voices[j];
            if (voice != 0 && (((mask >> j) ^ 1) & 1) == 0) {
                PATHI_volume(voice, level);
            }
        }
    }
    D_0044F430 = 0;
    D_0044F420 = 0;
}
#endif
