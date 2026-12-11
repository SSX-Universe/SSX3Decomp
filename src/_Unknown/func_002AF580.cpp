#include "common.h"
#include "snd.h"

INCLUDE_ASM("_Unknown/func_002AF580", pathxSND_setdrylevel);
#ifdef SKIP_ASM
// One music stream slot (unnamed, see gMusicStreamSlots and pathxSND_stop).
struct tUnknownStreamSlot {
    /* 0x00 */ int Handle;
    char Unknown04[0x10];
    /* 0x14 */ int Value;
    char Unknown18[0x4C];
    /* 0x64 */ char IsSound;
};
extern tUnknownStreamSlot* gMusicStreamSlots[];

// Sets a value on the music slot with the index, through SNDCTRL_drylevel for a bank sound or SNDSTRM_drylevel for a
// stream, and keeps it in the slot (unnamed). Returns the result, or -8 for an empty slot.
extern "C" int pathxSND_setdrylevel(int index, int value)
{
    tUnknownStreamSlot* slot = gMusicStreamSlots[index];
    int result = -8;
    if (slot) {
        SNDSYS_entercritical();
        if (slot->IsSound) {
            result = SNDCTRL_drylevel(slot->Handle, value);
        } else {
            result = SNDSTRM_drylevel(slot->Handle, value);
        }
        SNDSYS_leavecritical();
        slot->Value = value;
    }
    return result;
}
#endif
