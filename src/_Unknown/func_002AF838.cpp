#include "common.h"
#include "snd.h"

INCLUDE_ASM("_Unknown/func_002AF838", pathxSND_stop);
#ifdef SKIP_ASM
// A playing sound a stream slot may hold (unnamed): its voice is at 0x4.
struct tUnknownStreamSound {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Handle;
};

// One music stream slot (unnamed, see gMusicStreamSlots).
struct tUnknownStreamSlot {
    /* 0x00 */ int StreamHandle;
    char Unknown04[0x60];
    /* 0x64 */ char IsSound; // set when the slot plays a bank sound rather than a stream
    /* 0x65 */ char Stopped;
    char Unknown66[6];
    /* 0x6C */ tUnknownStreamSound* Sound;
};
extern tUnknownStreamSlot* gMusicStreamSlots[];

// Stops the music slot with the index and marks it stopped (unnamed). Returns 0.
extern "C" int pathxSND_stop(int index)
{
    tUnknownStreamSlot* slot = gMusicStreamSlots[index];
    SNDSYS_entercritical();
    if (slot->IsSound) {
        SNDstop(slot->Sound->Handle);
    } else {
        SNDSTRM_purge(slot->StreamHandle);
    }
    SNDSYS_leavecritical();
    slot->Stopped = 1;
    return 0;
}
#endif
