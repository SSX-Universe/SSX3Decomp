#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D1038", PATH_pause);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x30];
    unsigned int Unknown30;
    int Unknown34;
    char Unknown38[0x8F0];
} tUnknown00517610;

typedef struct {
    char Unknown00[3];
    unsigned char Unknown03; // paused
    char Unknown04[0x50];
    int Unknown54; // the voice's sound
} tUnknownPathVoice;

typedef struct {
    char Unknown00[0x58];
    tUnknownPathVoice* Unknown58[24]; // the voices
} tUnknown0044F420;

extern tUnknown00517610 D_00517610[];
extern unsigned char D_0044F42C[];
extern unsigned char D_0044F42D[];
extern int D_0044F430[];
extern tUnknown0044F420* D_0044F420[];

int PATHI_switchproject(int value);
void func_002AF7A0(int sound, int paused);

static inline unsigned int has(unsigned int a, unsigned int b)
{
    return a & b;
}

// Pauses or resumes the voices of the path players a mask selects (PATH_setPaused in DevvyDont's decomp; name kept
// func_). Does nothing unless the path system is up and idle. A mask of -1 also stores the value as the global paused
// state. For each player in use whose class and group bits overlap the mask, every voice whose bit is set in the low
// 24 bits of the mask is paused or resumed. Clears the selection at the end.
void PATH_pause(unsigned int mask, unsigned char val)
{
    int i, j;
    if (D_0044F42C[0] == 0)
        return;
    if (D_0044F430[0] != 0)
        return;
    if (PATHI_switchproject(-1) == 0)
        return;
    if (mask == 0xFFFFFFFF)
        D_0044F42D[0] = val;
    for (i = 0; i < 4; i++) {
        unsigned int playerMask;
        if (D_00517610[i].Unknown34 == 0)
            continue;
        playerMask = D_00517610[i].Unknown30;
        if (has(playerMask & 0xF0000000, mask) == 0)
            continue;
        if (has(playerMask & 0x0F000000, mask) == 0)
            continue;
        if (PATHI_switchproject(i & 0xFF) == 0)
            continue;
        for (j = 0; j < 24; j++) {
            tUnknownPathVoice* pathVoice = D_0044F420[0]->Unknown58[j];
            if (pathVoice != 0 && (((mask >> j) ^ 1) & 1) == 0) {
                func_002AF7A0(pathVoice->Unknown54, val);
                pathVoice->Unknown03 = val;
            }
        }
    }
    D_0044F430[0] = 0;
    D_0044F420[0] = 0;
}
#endif
