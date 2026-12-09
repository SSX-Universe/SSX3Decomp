#include "common.h"

INCLUDE_ASM("_Unknown/func_002AE768", func_002AE768);
#ifdef SKIP_ASM
// One music stream slot (unnamed, see D_004D3E98 and func_002AF838).
struct tUnknownStreamSlot {
    char Unknown00[0x28];
    /* 0x28 */ int Unknown28;
    /* 0x2C */ int Unknown2C;
    char Unknown30[0x34];
    /* 0x64 */ char IsSound; // set when the slot plays a bank sound rather than a stream
};
extern tUnknownStreamSlot* D_004D3E98[];

// Sets two values of the music slot with the index (24 slots) when it holds a stream (unnamed). C: part of the
// sound server's C code.
extern "C" void func_002AE768(unsigned int index, int first, int second)
{
    if (index < 24) {
        tUnknownStreamSlot* slot = D_004D3E98[index];
        if (slot && !slot->IsSound) {
            slot->Unknown28 = first;
            slot->Unknown2C = second;
        }
    }
}
#endif
