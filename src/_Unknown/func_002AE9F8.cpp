#include "common.h"

INCLUDE_ASM("_Unknown/func_002AE9F8", func_002AE9F8);
#ifdef SKIP_ASM
#include "snd.h"

// A playing sound a stream slot may hold (unnamed): its voice is at 0x4.
struct tUnknownStreamSound {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Handle;
};

// One music stream slot (unnamed, see D_004D3E98 and func_002AF838).
struct tUnknownStreamSlot {
    char Unknown00[0x64];
    /* 0x64 */ char IsSound; // set when the slot plays a bank sound rather than a stream
    char Unknown65[7];
    /* 0x6C */ tUnknownStreamSound* Sound;
};
extern tUnknownStreamSlot* D_004D3E98[];

// Sets the hold of the music slot with the index through SNDSTRM_modifyhold, unless it plays a bank sound
// (unnamed). C: part of the sound server's C code.
extern "C" void func_002AE9F8(int index, int hold)
{
    tUnknownStreamSlot* slot = D_004D3E98[index];
    if (!slot->IsSound) {
        SNDSTRM_modifyhold(slot->Sound->Handle, hold);
    }
}
#endif
