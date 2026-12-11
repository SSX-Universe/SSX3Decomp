#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D1470", PATH_stop);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x30];
    unsigned int Unknown30;
    int Unknown34;
    char Unknown38[0x8F0];
} tUnknown00517610;

typedef struct {
    char Unknown00[0x36];
    short Unknown36;
    char Unknown38[0x1C];
    int Unknown54; // the voice's sound
} tUnknownPathVoice;

typedef struct {
    char Unknown00[0x58];
    tUnknownPathVoice* Unknown58[24]; // the voices
} tUnknown0044F420;

extern tUnknown00517610 D_00517610[];
extern unsigned char D_0044F42C[];
extern int D_0044F430[];
extern tUnknown0044F420* D_0044F420[];

int PATHI_switchproject(int value);

static inline unsigned int has(unsigned int a, unsigned int b)
{
    return a & b;
}
void func_002AF838(int sound);

// Stops every voice of the path players a mask selects (PATH_stopVoices in DevvyDont's decomp; name kept func_):
// stops each voice's sound and marks the voice's node -1. Does nothing unless the path system is up and idle. Players
// are matched by class and group bits only; clears the selection at the end.
void PATH_stop(unsigned int mask)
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
            tUnknownPathVoice* pathVoice = D_0044F420[0]->Unknown58[j];
            if (pathVoice != 0) {
                func_002AF838(pathVoice->Unknown54);
                pathVoice->Unknown36 = -1;
            }
        }
    }
    D_0044F420[0] = 0;
    D_0044F430[0] = 0;
}
#endif
