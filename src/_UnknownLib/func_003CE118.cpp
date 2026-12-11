#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003CE118", SNDDRV_getsamplechan__Fi);
#ifdef SKIP_ASM
// Which sample channel (1 to 5) of its master a voice is; 0 when it has no master (the master's own slot 0 also gives
// 0). Devvy: SNDDRV_getsamplechan.
int SNDDRV_getsamplechan(int voice)
{
    SNDGLOBALSTATE* state = &sndgs;
    int index = voice + state->sso.set.voicesspu + state->sso.set.voicesiopcpu;
    CHANPUB* channel;
    int master;
    short* member;
    int slot;

    channel = &state->chan[index];
    master = channel->masterchan;
    if (master == -1) {
        return 0;
    }
    member = &state->chan[master].voices[1];
    for (slot = 1; slot < 6; slot++, member++) {
        if (*member == index) {
            return slot;
        }
    }
    return 0;
}
#endif
