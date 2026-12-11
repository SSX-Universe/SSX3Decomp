#include "common.h"
#include "snd.h"

INCLUDE_ASM("_Unknown/func_002AF7A0", pathxSND_pause);
#ifdef SKIP_ASM
// A sound of a music stream slot (unnamed). Size 0xC.
struct tUnknownStreamSound {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Handle;
    /* 0x8 */ int Value;
};

// One music stream slot (unnamed, see gMusicStreamSlots and pathxSND_stop).
struct tUnknownStreamSlot {
    /* 0x00 */ int StreamHandle;
    char Unknown04[0x14];
    /* 0x18 */ int SavedPitch;
    char Unknown1C[0x20];
    /* 0x3C */ unsigned short Pitch;
    char Unknown3E[0x26];
    /* 0x64 */ char IsSound;
    /* 0x65 */ char Stopped;
    char Unknown66[6];
    /* 0x6C */ tUnknownStreamSound* Sound;
};
extern tUnknownStreamSlot* gMusicStreamSlots[];

// Pauses (pitch 0, keeping the pitch) or resumes the music slot with the index, then marks it stopped (unnamed).
extern "C" int pathxSND_pause(int index, int pause)
{
    tUnknownStreamSlot* slot = gMusicStreamSlots[index];
    unsigned short pitch;
    if (pause) {
        slot->SavedPitch = slot->Pitch;
        pitch = 0;
    } else {
        pitch = slot->SavedPitch;
    }
    SNDSYS_entercritical();
    if (slot->IsSound) {
        SNDpitchmult(slot->Sound->Handle, pitch);
    } else {
        SNDSTRM_pitchmult(slot->StreamHandle, pitch);
    }
    SNDSYS_leavecritical();
    slot->Stopped = 1;
    return 0;
}
#endif
