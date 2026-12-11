#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D5800", PATH_sfxfade);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x30];
    unsigned int Unknown30;
    int Unknown34;
    char Unknown38[0x8F0];
} tUnknown00517610;

typedef struct {
    char Unknown00[0x18];
    int Unknown18; // the send level; negative when not set
    char Unknown1C[0x3C];
    void* Unknown58[24]; // the voices
} tUnknown0044F420;

extern tUnknown00517610 D_00517610[];
extern unsigned char D_0044F42C[];
extern int D_0044F430[];
extern tUnknown0044F420* D_0044F420[];

int PATHI_switchproject(int value);
void PATHI_setsfxfade(void* voice, int sendTarget, int unused, int level);

static inline unsigned int has(unsigned int a, unsigned int b)
{
    return a & b;
}

// Sets the effect-send target of the voices a path id mask selects (PATH_setSendTarget in DevvyDont's decomp; name
// kept func_). Does nothing unless the path system is up and idle; each selected voice gets the send target, with the
// player's send level. Clears the selection at the end.
void PATH_sfxfade(unsigned int mask, int sendTarget, int b)
{
    int i, j;
    if (D_0044F42C[0] == 0)
        return;
    if (D_0044F430[0] != 0)
        return;
    if (PATHI_switchproject(-1) == 0)
        return;
    for (i = 0; i < 4; i++) {
        unsigned int playerMask;
        if (D_00517610[i].Unknown34 == 0)
            continue;
        playerMask = D_00517610[i].Unknown30;
        if (has(playerMask & 0xF0000000, mask) == 0)
            continue;
        if (has(playerMask & 0x0F000000, mask) == 0)
            continue;
        if (PATHI_switchproject(i) == 0)
            continue;
        for (j = 0; j < 24; j++) {
            void* pathVoice = D_0044F420[0]->Unknown58[j];
            if (pathVoice != 0 && (((mask >> j) ^ 1) & 1) == 0) {
                PATHI_setsfxfade(pathVoice, sendTarget, b, D_0044F420[0]->Unknown18);
            }
        }
    }
    D_0044F430[0] = 0;
    D_0044F420[0] = 0;
}
#endif
