#include "common.h"

INCLUDE_ASM("_Unknown/func_002AEAA8", func_002AEAA8);
#ifdef SKIP_ASM
// A sound of a music stream slot (unnamed). Size 0xC.
struct tUnknownStreamSound {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Handle;
    /* 0x8 */ int Value;
};

// One music stream slot (unnamed, see gMusicStreamSlots and pathxSND_stop).
struct tUnknownStreamSlot {
    char Unknown00[0x54];
    /* 0x54 */ int Value;
    char Unknown58[0xD];
    /* 0x65 */ char Stopped;
    /* 0x66 */ char NumSounds;
    char Unknown67[5];
    /* 0x6C */ tUnknownStreamSound* Sounds;
};
extern tUnknownStreamSlot* gMusicStreamSlots[];
void PATHI_serviceplayers(int arg);

// The value of the music slot with the index (sound -1) or of one of its sounds (unnamed); -8 for a sound out of
// range or not playing.
extern "C" int func_002AEAA8(int index, int sound)
{
    tUnknownStreamSlot* slot = gMusicStreamSlots[index];
    if (slot && slot->Stopped) {
        PATHI_serviceplayers(0);
    }
    if (sound < 0) {
        return slot->Value;
    }
    if (sound < slot->NumSounds) {
        if (slot->Sounds[sound].Handle < 0) {
            return -8;
        }
        return slot->Sounds[sound].Value;
    }
    return -8;
}
#endif
