#include "common.h"
#include "snd.h"

INCLUDE_ASM("_Unknown/func_002AF4E0", func_002AF4E0);
#ifdef SKIP_ASM
// One music stream slot (unnamed, see D_004D3E98 and func_002AF838).
struct tUnknownStreamSlot {
    /* 0x00 */ int Handle;
    char Unknown04[0xC];
    /* 0x10 */ int FxLevel;
    char Unknown14[0x50];
    /* 0x64 */ char IsSound;
};
extern tUnknownStreamSlot* D_004D3E98[];

// Sets an effect level on the music slot with the index, through SNDfxlevel for a bank sound or SNDSTRM_fxlevel
// for a stream, and keeps the level in the slot (unnamed). Returns the result, or -8 for an empty slot.
extern "C" int func_002AF4E0(int index, int fx, int level)
{
    tUnknownStreamSlot* slot = D_004D3E98[index];
    int result = -8;
    if (slot) {
        SNDSYS_entercritical();
        if (slot->IsSound) {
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
