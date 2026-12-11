#include "common.h"
#include "_Unknown/pathxsnd.h"
#include "snd.h"

INCLUDE_ASM("_Unknown/func_002AF4E0", pathxSND_setfxlevel);
#ifdef SKIP_ASM
extern tPathPlayer* gMusicStreamSlots[];

// Sets an effect level on the music slot with the index, through SNDfxlevel for a bank sound or SNDSTRM_fxlevel
// for a stream, and keeps the level in the slot (unnamed). Returns the result, or -8 for an empty slot.
extern "C" int pathxSND_setfxlevel(int index, int fx, int level)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    int result = -8;
    if (slot) {
        SNDSYS_entercritical();
        if (slot->IsBankPlayer) {
            result = SNDfxlevel(slot->Handle, fx, level);
        } else {
            result = SNDSTRM_fxlevel(slot->Handle, fx, level);
        }
        SNDSYS_leavecritical();
        slot->FxLevel = level;
    }
    return result;
}
#endif
