#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CE118", SNDDRV_getsamplechan);
#ifdef SKIP_ASM
// Only what this function uses is declared (see include/snd.h for the PSP names).
typedef struct {
    int Unknown00;
    short Unknown04[6]; // CHANPUB::voices
    char Unknown10[0x18];
    short Unknown28; // CHANPUB::masterchan
    char Unknown2A[0x62];
} tUnknownSndChan; // 0x8C

typedef struct {
    char Unknown00[0x2F];
    unsigned char Unknown2F; // voicesiopcpu
    unsigned char Unknown30; // voicesspu
    char Unknown31[0x1BF];
    tUnknownSndChan* Unknown1F0;
} tUnknownSndGlobals;

extern tUnknownSndGlobals sndgs;

// Which sample channel (1 to 5) of its master a voice is; 0 when it has no master (the master's own slot 0 also gives
// 0). Devvy: SNDDRV_getsamplechan.
int SNDDRV_getsamplechan(int voice)
{
    tUnknownSndGlobals* state = &sndgs;
    int index = voice + state->Unknown30 + state->Unknown2F;
    tUnknownSndChan* channel;
    int master;
    short* member;
    int slot;

    channel = &state->Unknown1F0[index];
    master = channel->Unknown28;
    if (master == -1) {
        return 0;
    }
    member = &state->Unknown1F0[master].Unknown04[1];
    for (slot = 1; slot < 6; slot++, member++) {
        if (*member == index) {
            return slot;
        }
    }
    return 0;
}
#endif
