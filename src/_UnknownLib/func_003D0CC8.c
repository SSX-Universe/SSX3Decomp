#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D0CC8", PATHI_trackstatus);
#ifdef SKIP_ASM
extern int D_0044F438[];   // the path tick (first word)
extern char* D_0044F420[]; // the selected player (first word)
int PATHI_beatinfo(char* voice, int* timing); // fills in the voice's current segment timing, negative when none

// Works out and stores a path voice's play state (+0x100): 2 idle, 3 waiting, 4 due, 7 playing, 5 near the end
// (PATHI_computeVoiceState in DevvyDont's decomp; name kept func_). Returns it, or 1 for a null voice.
int PATHI_trackstatus(char* pathVoice)
{
    int buf[8];
    unsigned int startTick;
    int state;
    if (pathVoice == 0) {
        return 1;
    }
    {
        startTick = *(unsigned int*)(pathVoice + 0x4C);
        *(int*)(pathVoice + 0x100) = 2;
        if (startTick != 0) {
            if ((unsigned int)D_0044F438[0] >= startTick) {
                *(int*)(pathVoice + 0x100) = 4;
            } else {
                *(int*)(pathVoice + 0x100) = 3;
            }
            goto done;
        }
        if (*(short*)(pathVoice + 0x36) >= 0) {
            *(int*)(pathVoice + 0x100) = 7;
            if (PATHI_beatinfo(pathVoice, buf) >= 0 &&
                (unsigned int)(*(int*)(pathVoice + 0x24) + *(int*)(D_0044F420[0] + 0xC)) >= (unsigned int)buf[6]) {
                *(int*)(pathVoice + 0x100) = 5;
            }
        }
    done:
        state = *(int*)(pathVoice + 0x100);
    }
    return state;
}
#endif
