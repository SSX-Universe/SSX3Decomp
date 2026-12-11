#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D0D70", PATH_control);
#ifdef SKIP_ASM
// A path voice: only the two volume bytes are named.
typedef struct {
    char Unknown00;
    unsigned char Volume;
    unsigned char PreviousVolume;
} tUnknownPathVoice;

typedef struct {
    char Unknown00[0x58];
    tUnknownPathVoice* Voices[24];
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
int PATHI_switchproject(int index); // selects a player
static inline unsigned int hasBits(unsigned int a, unsigned int b)
{
    return a & b;
}

// Sets the volume of every voice of the path players a mask selects, keeping the previous one (PATH_setVolume in
// DevvyDont's decomp; name kept func_). Returns -18 unless the path system is up and idle; only values below 0x80 are
// applied.
int PATH_control(unsigned int mask, unsigned int value)
{
    int i;
    int j;
    unsigned int id;
    if (D_0044F42C == 0 || D_0044F430 != 0 || PATHI_switchproject(-1) == 0) {
        return -18;
    }
    if (value < 0x80) {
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
            if (PATHI_switchproject(i & 0xFF) == 0) {
                continue;
            }
            for (j = 0; j < 24; j++) {
                tUnknownPathVoice* voice = D_0044F420->Voices[j];
                if (voice != 0) {
                    unsigned char old = voice->Volume;
                    voice->Volume = value;
                    voice->PreviousVolume = old;
                }
            }
        }
    }
    D_0044F430 = 0;
    D_0044F420 = 0;
    return 0;
}
#endif
