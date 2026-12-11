#include "common.h"
#include "_Unknown/pathxsnd.h"

INCLUDE_ASM("_Unknown/func_002AEA38", func_002AEA38);
#ifdef SKIP_ASM
extern tPathPlayer* gMusicStreamSlots[];
void PATHI_serviceplayers(int arg);

// Reads field 0x50 of the music slot with the index, first running PATHI_serviceplayers when the slot is stopped (unnamed).
extern "C" int func_002AEA38(int index)
{
    if (gMusicStreamSlots[index] && gMusicStreamSlots[index]->Stopped) {
        PATHI_serviceplayers(0);
    }
    return gMusicStreamSlots[index]->PositionTotal;
}
#endif
