#include "common.h"
#include "_Unknown/pathxsnd.h"

INCLUDE_ASM("_Unknown/func_002AF2F0", pathxSND_status);
#ifdef SKIP_ASM
extern tPathPlayer* gMusicStreamSlots[];
void PATHI_serviceplayers(int arg);

// Reads two fields of the music slot with the index (running PATHI_serviceplayers(0) first when it is stopped) and
// returns the field at 0x60, or the one at 0x5C when that is 0; -8 for an empty slot (unnamed).
extern "C" int pathxSND_status(int index, int* out48, int* out4C)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    if (!slot) {
        return -8;
    }
    if (slot->Stopped) {
        PATHI_serviceplayers(0);
    }
    *out48 = slot->Elapsed;
    *out4C = slot->Remaining;
    return slot->Status ? slot->Status : slot->CurrentRequest;
}
#endif
