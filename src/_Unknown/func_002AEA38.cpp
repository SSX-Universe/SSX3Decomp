#include "common.h"

INCLUDE_ASM("_Unknown/func_002AEA38", func_002AEA38);
#ifdef SKIP_ASM
// One music stream slot (unnamed, see gMusicStreamSlots and pathxSND_stop).
struct tUnknownStreamSlot {
    char Unknown00[0x50];
    /* 0x50 */ int Unknown50;
    char Unknown54[0x11];
    /* 0x65 */ char Stopped;
};
extern tUnknownStreamSlot* gMusicStreamSlots[];
void PATHI_serviceplayers(int arg);

// Reads field 0x50 of the music slot with the index, first running PATHI_serviceplayers when the slot is stopped (unnamed).
extern "C" int func_002AEA38(int index)
{
    if (gMusicStreamSlots[index] && gMusicStreamSlots[index]->Stopped) {
        PATHI_serviceplayers(0);
    }
    return gMusicStreamSlots[index]->Unknown50;
}
#endif
