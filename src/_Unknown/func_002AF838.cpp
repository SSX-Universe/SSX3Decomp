#include "common.h"
#include "_Unknown/pathxsnd.h"
#include "snd.h"

INCLUDE_ASM("_Unknown/func_002AF838", pathxSND_stop);
#ifdef SKIP_ASM
extern tPathPlayer* gMusicStreamSlots[];

// Stops the music slot with the index and marks it stopped (unnamed). Returns 0.
extern "C" int pathxSND_stop(int index)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    SNDSYS_entercritical();
    if (slot->IsBankPlayer) {
        SNDstop(slot->Requests->Handle);
    } else {
        SNDSTRM_purge(slot->Handle);
    }
    SNDSYS_leavecritical();
    slot->Stopped = 1;
    return 0;
}
#endif
