#include "common.h"
#include "_Unknown/pathxsnd.h"
#include "snd.h"

INCLUDE_ASM("_Unknown/func_002AF580", pathxSND_setdrylevel);
#ifdef SKIP_ASM
extern tPathPlayer* gMusicStreamSlots[];

// Sets a value on the music slot with the index, through SNDCTRL_drylevel for a bank sound or SNDSTRM_drylevel for a
// stream, and keeps it in the slot (unnamed). Returns the result, or -8 for an empty slot.
extern "C" int pathxSND_setdrylevel(int index, int value)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    int result = -8;
    if (slot) {
        SNDSYS_entercritical();
        if (slot->IsBankPlayer) {
            result = SNDCTRL_drylevel(slot->Handle, value);
        } else {
            result = SNDSTRM_drylevel(slot->Handle, value);
        }
        SNDSYS_leavecritical();
        slot->DryLevel = value;
    }
    return result;
}
#endif
