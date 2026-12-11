#include "common.h"

INCLUDE_ASM("_Unknown/func_002AF2F0", pathxSND_status);
#ifdef SKIP_ASM
// One music stream slot (unnamed, see gMusicStreamSlots and pathxSND_stop).
struct tUnknownStreamSlot {
    char Unknown00[0x48];
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Unknown4C;
    char Unknown50[0xC];
    /* 0x5C */ int Unknown5C;
    /* 0x60 */ int Unknown60;
    char Unknown64[1];
    /* 0x65 */ char Stopped;
};
extern tUnknownStreamSlot* gMusicStreamSlots[];
void PATHI_serviceplayers(int arg);

// Reads two fields of the music slot with the index (running PATHI_serviceplayers(0) first when it is stopped) and
// returns the field at 0x60, or the one at 0x5C when that is 0; -8 for an empty slot (unnamed).
extern "C" int pathxSND_status(int index, int* out48, int* out4C)
{
    tUnknownStreamSlot* slot = gMusicStreamSlots[index];
    if (!slot) {
        return -8;
    }
    if (slot->Stopped) {
        PATHI_serviceplayers(0);
    }
    *out48 = slot->Unknown48;
    *out4C = slot->Unknown4C;
    return slot->Unknown60 ? slot->Unknown60 : slot->Unknown5C;
}
#endif
