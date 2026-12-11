#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/func_002AE188", pathxSND_clearentry);
#ifdef SKIP_ASM
// Clears the gMusicStreamSlots slots that hold the given entry.
extern "C" void pathxSND_clearentry(int* entry)
{
    for (int i = 0; i < 24; i++) {
        if (gMusicStreamSlots[i] == entry)
            gMusicStreamSlots[i] = 0;
    }
}
#endif
