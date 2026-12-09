#include "common.h"

INCLUDE_ASM("_Unknown/func_002AEA38", func_002AEA38);
#ifdef SKIP_ASM
// One music stream slot (unnamed, see D_004D3E98 and func_002AF838).
struct tUnknownStreamSlot {
    char Unknown00[0x50];
    /* 0x50 */ int Unknown50;
    char Unknown54[0x11];
    /* 0x65 */ char Stopped;
};
extern tUnknownStreamSlot* D_004D3E98[];
extern "C" void func_002AEFA8(int arg);

// Reads field 0x50 of the music slot with the index, first running func_002AEFA8 when the slot is stopped (unnamed).
extern "C" int func_002AEA38(int index)
{
    if (D_004D3E98[index] && D_004D3E98[index]->Stopped) {
        func_002AEFA8(0);
    }
    return D_004D3E98[index]->Unknown50;
}
#endif
