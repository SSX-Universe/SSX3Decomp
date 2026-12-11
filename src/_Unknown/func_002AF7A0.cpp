#include "common.h"
#include "_Unknown/pathxsnd.h"
#include "snd.h"

INCLUDE_ASM("_Unknown/func_002AF7A0", pathxSND_pause);
#ifdef SKIP_ASM
extern tPathPlayer* gMusicStreamSlots[];

// Pauses (pitch 0, keeping the pitch) or resumes the music slot with the index, then marks it stopped (unnamed).
extern "C" int pathxSND_pause(int index, int pause)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    unsigned short pitch;
    if (pause) {
        slot->SavedPitch = slot->Options.pitchmult;
        pitch = 0;
    } else {
        pitch = slot->SavedPitch;
    }
    SNDSYS_entercritical();
    if (slot->IsBankPlayer) {
        SNDpitchmult(slot->Requests->Handle, pitch);
    } else {
        SNDSTRM_pitchmult(slot->Handle, pitch);
    }
    SNDSYS_leavecritical();
    slot->Stopped = 1;
    return 0;
}
#endif
