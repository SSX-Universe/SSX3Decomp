#include "common.h"

INCLUDE_ASM("_Unknown/func_002AEB40", func_002AEB40);
#ifdef SKIP_ASM
// A sound of a music stream slot (unnamed). Size 0xC.
struct tUnknownStreamSound {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Handle;
    /* 0x8 */ int Value;
};

// One music stream slot (unnamed, see gMusicStreamSlots and pathxSND_stop).
struct tUnknownStreamSlot {
    char Unknown00[0x65];
    /* 0x65 */ char Stopped;
    /* 0x66 */ char NumSounds;
    char Unknown67[5];
    /* 0x6C */ tUnknownStreamSound* Sounds;
};
extern tUnknownStreamSlot* gMusicStreamSlots[];
void PATHI_serviceplayers(int arg);

// The value of the sound with the handle in the music slot with the index (unnamed); -8 when it has none.
extern "C" int func_002AEB40(int index, int handle)
{
    tUnknownStreamSlot* slot = gMusicStreamSlots[index];
    if (slot && slot->Stopped) {
        PATHI_serviceplayers(0);
    }
    for (int i = 0; i < slot->NumSounds; i++) {
        if (slot->Sounds[i].Handle == handle) {
            return slot->Sounds[i].Value;
        }
    }
    return -8;
}
#endif
