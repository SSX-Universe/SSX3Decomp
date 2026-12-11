#include "common.h"
#include "_Unknown/pathxsnd.h"

INCLUDE_ASM("_Unknown/func_002AEB40", func_002AEB40);
#ifdef SKIP_ASM
extern tPathPlayer* gMusicStreamSlots[];
void PATHI_serviceplayers(int arg);

// The value of the sound with the handle in the music slot with the index (unnamed); -8 when it has none.
extern "C" int func_002AEB40(int index, int handle)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    if (slot && slot->Stopped) {
        PATHI_serviceplayers(0);
    }
    for (int i = 0; i < slot->NumRequests; i++) {
        if (slot->Requests[i].Handle == handle) {
            return slot->Requests[i].Position;
        }
    }
    return -8;
}
#endif
