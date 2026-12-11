#include "common.h"
#include "_Unknown/pathxsnd.h"

INCLUDE_ASM("_Unknown/func_002AE768", pathxSND_setstreammem);
#ifdef SKIP_ASM
extern tPathPlayer* gMusicStreamSlots[];

// Sets two values of the music slot with the index (24 slots) when it holds a stream (unnamed). C: part of the
// sound server's C code.
extern "C" void pathxSND_setstreammem(unsigned int index, int first, int second)
{
    if (index < 24) {
        tPathPlayer* slot = gMusicStreamSlots[index];
        if (slot && !slot->IsBankPlayer) {
            slot->PreloadData = reinterpret_cast<const char*>(first);
            slot->PreloadSize = second;
        }
    }
}
#endif
