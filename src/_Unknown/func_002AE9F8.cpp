#include "common.h"

INCLUDE_ASM("_Unknown/func_002AE9F8", pathxSND_releasehold);
#ifdef SKIP_ASM
#include "snd.h"

// A playing sound a stream slot may hold (unnamed): its voice is at 0x4.
struct tUnknownStreamSound {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Handle;
};

// One music stream slot (unnamed, see gMusicStreamSlots and pathxSND_stop).
struct tUnknownStreamSlot {
    char Unknown00[0x64];
    /* 0x64 */ char IsSound; // set when the slot plays a bank sound rather than a stream
    char Unknown65[7];
    /* 0x6C */ tUnknownStreamSound* Sound;
};
extern tUnknownStreamSlot* gMusicStreamSlots[];

// Sets the hold of the music slot with the index through SNDSTRM_modifyhold, unless it plays a bank sound
// (unnamed). C: part of the sound server's C code.
extern "C" void pathxSND_releasehold(int index, int hold)
{
    tUnknownStreamSlot* slot = gMusicStreamSlots[index];
    if (!slot->IsSound) {
        SNDSTRM_modifyhold(slot->Sound->Handle, hold);
    }
}
#endif
