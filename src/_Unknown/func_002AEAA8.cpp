#include "common.h"
#include "_Unknown/pathxsnd.h"

INCLUDE_ASM("_Unknown/func_002AEAA8", func_002AEAA8);
#ifdef SKIP_ASM
extern tPathPlayer* gMusicStreamSlots[];
void PATHI_serviceplayers(int arg);

// The value of the music slot with the index (sound -1) or of one of its sounds (unnamed); -8 for a sound out of
// range or not playing.
extern "C" int func_002AEAA8(int index, int sound)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    if (slot && slot->Stopped) {
        PATHI_serviceplayers(0);
    }
    if (sound < 0) {
        return slot->Buffered;
    }
    if (sound < slot->NumRequests) {
        if (slot->Requests[sound].Handle < 0) {
            return -8;
        }
        return slot->Requests[sound].Position;
    }
    return -8;
}
#endif
