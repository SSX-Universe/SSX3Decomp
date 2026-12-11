#include "common.h"
#include "_Unknown/pathxsnd.h"

INCLUDE_ASM("_Unknown/func_002AE9F8", pathxSND_releasehold);
#ifdef SKIP_ASM
#include "snd.h"

extern tPathPlayer* gMusicStreamSlots[];

// Sets the hold of the music slot with the index through SNDSTRM_modifyhold, unless it plays a bank sound
// (unnamed). C: part of the sound server's C code.
extern "C" void pathxSND_releasehold(int index, int hold)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    if (!slot->IsBankPlayer) {
        SNDSTRM_modifyhold(slot->Requests->Handle, hold);
    }
}
#endif
